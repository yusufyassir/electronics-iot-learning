# B03: MQTT and Mosquitto in Docker
Date: 22 Dec 2026
Time spent: ___
Verification level: [LAPTOP]

## Goal
Run a local MQTT broker and test pub/sub, retain, wildcards, LWT and QoS.

## Setup
Mosquitto 2.1.4 in Docker (WSL 2), port 1883, MQTT Explorer.
Files: mosquitto/docker-compose.yml, mosquitto/config/mosquitto.conf
Start: `docker compose up -d` from the mosquitto folder.
Anonymous access is enabled for lab use only.

## Prediction vs result
- Publish before subscribing (no retain): predicted not received. Correct.
- Wildcards: predicted relay only reaches `farm/#`. Correct.
- QoS 0/1/2 broker replies: predicted 1 / maybe more / 1. Actual 0 / 1 / 2.

## Break-it experiment
Restarted the broker: the retained message survived (persistence on).

## What broke and how I fixed it
- WSL 2 would not start until Windows was rebooted.
- Retain test returned `fourth` instead of `third`, probably because retain was still ticked. Repeated and got `third`.

## One thing I can now explain without notes
___