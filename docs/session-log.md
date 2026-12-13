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