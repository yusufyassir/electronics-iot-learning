# B2 — HTTP and JSON: ESP32 server + Flask
Date: 13 Dec 2026
Time spent:
Verification level: [HW]

## Goal 
    building a push server and pull server to show hopw http/json works in iot
## Prediction (written BEFORE running)
    on http//espip/data esp will return a json data
    if there is a unkown it will return a 404
    for push the laptop ip is needed and for pull the esp ip is needed
## Setup
| Device | IP address | Port | Protocol |
|---|---|---|---|
| ESP32 (web server) | 192.168.1.35 | 80 | HTTP |
| Laptop (Flask server) | 192.168.1.7 | 5000 | HTTP |

|esp|dht11|
|---|---|
|3v3|vcc|
|GND|GND|
|GPIO4|Data|
## Result
| Quantity | Predicted | Measured |
|---|---|---|
| Temperature (room) | 25 °C | 21 °C |
| Humidity (baseline) | 30 % | 77 % |
| Humidity (peak after breath) | - | 89 % |
| Recovery time to baseline | - | not timed (took a few minutes) |
### Postman (GET tests)

Environment `Home` (variable `espip` = ESP32 IP), collection `B02 ESP32` with two saved requests: `get data` and `get banana`.

| Request | Status | Notes |
|---|---|---|
| GET /data | 200 OK | JSON body, 17 B body + 90 B headers = 107 B total |
| GET /banana | 404 Not Found | Matches prediction 2 |

Request headers Postman sent that Chrome did not: `Postman-Token`, `User-Agent: PostmanRuntime/...`, `Accept: */*`.

#### Response time breakdown (before vs after `WiFi.setSleep(false)`)

| Phase | Before | After |
|---|---|---|
| TCP handshake | 392 ms |7|
| Waiting (TTFB) | 91 ms |17.28|
| Download | 2 ms |0.75|
| **Total** | **488 ms** | **26 ms** |

Hypothesis supported by the before/after test: ESP32 modem sleep delayed the reply to the connection request. Trade-off: the radio stays awake, so average current is higher (quantified in B8).

![Postman GET data](notes/postman-get-data.png)
![Response time breakdown](notes/postman-timing.png)
## Prediction vs result: why they differ
## Break-it experiment
### DHT11 data wire unplugged (before the fix)

| Where | What happened |
|---|---|
| Firmware variable | `t` and `h` become NaN (the DHT library's failure signal) |
| ESP32 push (serial) | `POST {"t":null,"h":null} -> 200` |
| Flask | accepted it with 200 (valid JSON, no validation) |
| GET /data in browser | (your exact body) |
| poll.py output | (what it printed) |

Prediction: failed read shows as NaN. Result: NaN inside the firmware, but `null` in the JSON, because JSON cannot represent NaN and ArduinoJson writes null instead.

Lesson: a failed sensor read produced a silent failure. Every layer returned success while the data was meaningless.
## What broke and how I fixed it
## One thing I can now explain without notes
## Files in this folder