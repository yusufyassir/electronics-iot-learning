# B2 — HTTP and JSON: ESP32 server + Flask
Date: 13 Dec 2026
Time spent: TODO (yours): honest estimate of hands-on hours
Verification level: [HW]

## Goal
Build both directions of HTTP between an ESP32 and a laptop: the ESP32 as a web server that the laptop **polls** (pull), and the ESP32 as a client that **posts** its readings to a Flask server (push). Compare the two, and observe how a failing sensor behaves across the firmware, the JSON and the server.

## Prediction (written BEFORE running)
1. Once the firmware serves `/data`, the browser shows JSON.
2. A path that doesn't exist returns 404.
3. Pull: the laptop must know the ESP32's IP. Push: the ESP32 must know the laptop's IP.
4. Room readings: 25 °C and 30 % RH.
5. A failed DHT11 read shows up as NaN.

## Setup
Network: home router, 2.4 GHz, ESP32 and laptop on the same network.

| Device | IP address | Port | Protocol |
|---|---|---|---|
| ESP32 (web server) | 192.168.1.35 | 80 | HTTP |
| Laptop (Flask server) | 192.168.1.7 | 5000 | HTTP |

| ESP32 pin | DHT11 pin |
|---|---|
| 3V3 | VCC |
| GND | GND |
| GPIO4 | DATA |

Note: IPs come from the router's DHCP, so they can change. The firmware hard-codes the laptop's IP for push, so re-check it with `ipconfig` before each session (or reserve it in the router).

Firmware (PlatformIO, Arduino framework): serves `/` and `/data` (404 for anything else), and pushes a reading to `http://192.168.1.7:5000/reading` every 10 s. `WiFi.setSleep(false)` is set after connecting.

## Result

| Quantity | Predicted | Measured |
|---|---|---|
| Temperature (room) | 25 °C | 20.6-21 °C |
| Humidity (baseline) | 30 % | 68-77 % (drifted down over the session) |
| Humidity (peak after breath) | - | 89 % |
| Recovery time to baseline | - | not timed (took a few minutes) |

The 24.8 °C reading earlier was taken while breathing on the sensor, so it was inflated by warm breath.

### Postman (GET tests)
Environment `Home` (variable `espip` = ESP32 IP), collection `B02 ESP32` with saved requests `get data`, `get banana` and `post reading`.

| Request | Status | Notes |
|---|---|---|
| GET /data | 200 OK | JSON body: 17 B body + 90 B headers = 107 B total |
| GET /banana | 404 Not Found | Matches prediction 2 |

Request headers Postman sent that Chrome did not: `Postman-Token`, `User-Agent: PostmanRuntime/...`, `Accept: */*`.

#### Response time breakdown (before vs after `WiFi.setSleep(false)`)

| Phase | Before | After |
|---|---|---|
| TCP handshake | 392 ms | 7 ms |
| Waiting (TTFB) | 91 ms | 17.28 ms |
| Download | 2 ms | 0.75 ms |
| **Total** | **488 ms** | **26 ms** |

Hypothesis supported by the before/after test: ESP32 modem sleep delayed the reply to the connection request. Trade-off: the radio stays awake, so average current is higher (quantified in B8).

![Postman GET data](notes/postman-get-data.png)
![Response time breakdown](notes/postman-timing.png)

### Pull (poll.py)
`poll.py` reads `/data` every 5 s. Response times were 49-188 ms. With the ESP32 unplugged it printed `ConnectTimeoutError` (nothing answered) and resumed on its own, on the same IP, after replugging.

### Push (ESP32 → Flask)
Every 10 s the ESP32 posts `{"t":..,"h":..}` to `/reading`. Flask's log shows client IP `192.168.1.35` with status 200 on each line. With Flask stopped, `http.POST()` returned `-1` (connection refused), and the pushes resumed on their own after Flask restarted.

## Prediction vs result: why they differ
- Browser shows JSON, 404 for unknown paths, and the IP rule for pull vs push: matched.
- Temperature: predicted 25 °C, measured about 21 °C. My estimate of the room was too high.
- Humidity: predicted 30 %, measured 68-77 %. Assumption, not verified against a reference: the room was cooler and more humid than I guessed (relative humidity rises as air cools).
- Failed read: predicted NaN. In the firmware it is NaN, but JSON cannot represent NaN, so ArduinoJson wrote `null`.

## Break-it experiment
### DHT11 data wire unplugged (before the fix)

| Where | What happened |
|---|---|
| Firmware variables | `t` and `h` become NaN (the DHT library's failure signal) |
| ESP32 push (serial) | `POST {"t":null,"h":null} -> 200` |
| Flask | accepted it with 200 (valid JSON, no validation) |
| GET /data in browser | TODO (yours): paste the exact body you saw |
| poll.py output | TODO (yours): paste what it printed |

Lesson: a failed sensor read produced a silent failure. Every layer returned success while the data was meaningless.

### After the fix

| Where | What happens |
|---|---|
| Firmware `/data` | returns `503` with `{"error":"sensor read failed"}` |
| ESP32 push (serial) | `DHT11 read failed, skipping push` (no POST) |
| poll.py | `request failed: 503 Server Error: Service Unavailable for url: http://192.168.1.35/data` |
| Flask, body `{"t":null,"h":null}` | `400` with `{"error": "t and h must be numbers"}` |
| Flask, body `{"t":21.5,"h":70}` | `200` |

## What broke and how I fixed it
- `ModuleNotFoundError: No module named 'requests'`: the package was not installed in the Python being used. Fixed by activating `.venv` and running `python -m pip install requests`.
- 488 ms response time on a local network: most of it was the TCP handshake. Added `WiFi.setSleep(false)` and it dropped to about 26 ms.
- Failed sensor read passed through as `null` with a 200: added `isnan` checks in the firmware (503 on `/data`, skip the push) and number validation in Flask (400).

## Checkpoint answers
- **Two clients polling at once:** the ESP32's `WebServer` handles one connection at a time, so the second client waits and may time out.
- **Why a battery node dislikes being a server:** to answer requests it must keep its radio awake, which costs power, and if it sleeps it misses requests. (Evidence: fast replies needed `WiFi.setSleep(false)`.)
- **404 vs 500:** 404 means the client asked for a path that doesn't exist (a client error, 4xx). 500 means a valid request failed on the server's side (5xx). My ESP32 returns 503 when the DHT11 read fails.

## Pull vs push

| | Pull (poll.py reads /data) | Push (ESP32 posts to /reading) |
|---|---|---|
| Who must know the other's IP | The laptop must know the ESP32's IP | The ESP32 must know the laptop's IP |
| Must the ESP32's radio stay awake? | Yes, it must be awake to answer. Fast replies needed `WiFi.setSleep(false)` | It can sleep between pushes (not in this firmware yet; deep sleep comes in B8) |
| What I saw when the other side was down | ESP32 unplugged: `ConnectTimeoutError` | Flask stopped: `POST` returned `-1` (connection refused) |
| Data during an outage | Lost: poll.py logged an error and the readings were never collected | Lost: the ESP32 printed `-1` and discarded the reading |
| Better fit for a battery node, and why | Poor: the radio must stay on to answer, which costs power (488 → 26 ms test) | Better: the node decides when to wake, send and sleep |

Choice for a field sensor: push, because the node controls when its radio is on, so it can sleep most of the time.

Push doesn't solve an offline server: the ESP32 detects the failure (`POST` returns `-1`) but, as written, discards the reading, so data during the outage is lost.

TODO (yours): in one sentence, how could the node avoid losing the reading?

## One thing I can now explain without notes
TODO (yours): one sentence with a concrete detail from my own tests.

## Files in this folder
- `src/B02-esp32-server/`: ESP32 firmware (web server, DHT11, push)
- `poll.py`: pull client
- `server.py`: Flask receiver
- `postman/B02-ESP32.postman_collection.json`: exported Postman collection
- `notes/`: screenshots