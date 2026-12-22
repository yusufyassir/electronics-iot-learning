### Session S0 — 22 Nov 2026
**Topic:** Organization and overview (setup, Phase 1 hybrid)
**Covered:**
- Installed Git, created GitHub account and public repo electronics-iot-learning
- Installed VS Code with Python, Docker and Markdown All in One extensions
- Built repo skeleton (track-a-analog A01-A10, track-b-connected B01-B10, docs), .gitignore, progress table in README
- Set up scratch and final notebooks (7-step rhythm, 2 index pages)
- ESP32 USB check: CP2102, fixed with driver, now on COM7
**Exercise:** Repo, notebooks, ESP32 check, hardware audit
**Result:** Completed (about 1 h)
**Notes:** Master progress = repo README table, not the notebooks. A9 needs a 7805 (buying). A10 is sim + paper unless an inductor and Schottky are added. Hardware-first sessions: B1, B2, B4.

### Session B1 — 29–30 Nov 2026
**Topic:** Networking basics + ESP32 on Wi-Fi (Track B, [HW] + [LAPTOP])
**Covered:**
- IP/subnet/gateway/port; ipconfig, ping, netstat (laptop 10.88.195.95, gateway 10.88.195.13, ping to 8.8.8.8 avg 73 ms)
- TCP vs UDP in Python: TCP refused with no listener, UDP gave no error; netstat shows LISTENING for TCP, no state (*:*) for UDP
- PlatformIO setup (CLI project init after wizard stalled); ESP32 joined phone hotspot (IP 10.88.195.231, RSSI -36)
- ESP32 web server on port 80; saw GET / and GET /favicon.ico in serial
- Break-it: RSSI -12 near phone to -54 away; wrong password gave status 6
**Exercise:** TCP echo + UDP send/receive scripts; ESP32 Wi-Fi + web server; wrong-password and distance tests
**Result:** Completed
**Notes:** Predictions missed: IP range (192 vs 10.x), RSSI (-30 vs -36), UDP netstat state, wrong-password status (expected 4, got 6). Ping to ESP32 was ~232 ms due to modem sleep. Status code alone can't diagnose Wi-Fi failures. Checkpoint Q3 and Q5 answers still to confirm.
### Session B2 — 13 Dec 2026
**Topic:** HTTP and JSON: ESP32 server + Flask (Track B, connected embedded)
**Covered:**
- HTTP request/response anatomy (method, path, headers, status codes, body), statelessness, JSON and why NaN cannot be represented
- ESP32 WebServer serving /data with DHT11 readings built with ArduinoJson
- Postman: environments, collections, GET and POST tests, response-time breakdown, exported collection
- Python polling client (requests) and Flask receiver
- ESP32 push with HTTPClient and a non-blocking millis() timer
- Failure handling: isnan -> 503 on /data, skipped push, Flask validation -> 400
**Exercise:** pull and push between the ESP32 (192.168.1.35) and the laptop (192.168.1.7:5000); break-it with the DHT11 data wire unplugged
**Result:** Completed (about 5 h, [HW])
**Notes:** Disabling modem sleep cut response time from 488 ms to about 26 ms (TCP handshake 392 ms -> 7 ms); hypothesis supported by a before/after test, not proven. A failed DHT11 read became null with a 200 (silent failure) until the fix. Failures looked different per cause: ConnectTimeoutError (ESP32 down), -1 refused (Flask down), 503 and 400 (validation). Open items: how a node avoids losing readings while the server is down (buffering, MQTT QoS; B3-B5), and the claim that push saves power is untested (B8).
### Session A3 — 22 Dec 2026
**Topic:** BJT biasing and Q-point (Track A, analog)
**Covered:** Load line, divider vs fixed bias, Thévenin loading, R_E feedback, LTspice .op and .step
**Exercise:** Design, simulate and build a divider-biased 2N2222 at 12 V
**Result:** Completed
**Notes:** Measured close to predictions; Q2 swap moved Vc under 1%. Revisit: divider fixes base voltage (not current); R_E stabilises Ic.
### Session B3 — 22 Dec 2026
**Topic:** MQTT concepts + Mosquitto in Docker (Track B)
**Covered:** WSL 2 and Docker setup, images and containers, Compose, pub/sub, retained messages, wildcards, LWT, QoS 0/1/2, persistence
**Exercise:** Run a local broker and test MQTT behaviour with MQTT Explorer and the Mosquitto clients
**Result:** Completed [LAPTOP]
**Notes:** WSL 2 needed a reboot before it would start. QoS replies: 0/1/2. Review: broker decoupling, retained message behaviour. Open from B2: handling readings when the server is down (continue in B4/B5). A2 hardware half still pending.