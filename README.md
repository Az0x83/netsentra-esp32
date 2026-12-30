# Netsentra

[Version française](README.fr.md)

A beginner IoT security project: an ESP32 sends authenticated heartbeats over Wi-Fi to a Python server, and a web dashboard shows whether the device is alive and what happened.

## Preview

![Dashboard](docs/dashboard.png)

![Event log with intrusion alert](docs/events.png)

![Hardware setup](docs/montage.png)

## Features

- Online / offline status (offline after 30 s without a message)
- API key authentication between the ESP32 and the server
- Server-side validation of incoming data
- Event log: first message, device reboot, rejected key
- Brute-force alert: 5 rejected keys from the same IP within 60 s
- Status LED: blinks while connecting to Wi-Fi, flickers on each accepted heartbeat

## Architecture

```text
ESP32  --POST /heartbeat (Wi-Fi, HTTP, API key)-->  Flask server  <--GET /status, /events--  Web dashboard
```

## Hardware

- Freenove ESP32-WROVER board
- 1 LED and 1 resistor on GPIO25 (LED to GND)

## Setup

### 1. Secrets (never committed)

Create `include/secrets.h`:

```cpp
#pragma once

const char* WIFI_SSID = "your_network_name";
const char* WIFI_PASSWORD = "your_password";
const char* SERVER_URL = "http://YOUR_PC_IP:5000/heartbeat";
const char* API_KEY = "your_key";
```

Create `server/config.py` with the same key:

```python
API_KEY = "your_key"
```

Generate a key with `python -c "import secrets; print(secrets.token_hex(16))"`.

### 2. Server (Windows)

```powershell
py -m venv .venv
.\.venv\Scripts\python -m pip install flask
.\.venv\Scripts\python server\app.py
```

Dashboard: <http://127.0.0.1:5000>

### 3. Firmware

Open the folder in VS Code with the PlatformIO extension, then click **Upload**.

## Known limitations

- HTTP is not encrypted: the API key can be captured by someone able to intercept traffic on the local network.
- The dashboard, `/status` and `/events` have no authentication.
- The brute-force detection raises an alert but does not block the sender.
- Events are kept in memory and lost when the server restarts.
- The server tracks a single device.
- Flask's development server is used: for a trusted local network only.

## Possible improvements

- HTTPS
- Persistent event log (SQLite)
- Device health data (Wi-Fi signal, free memory)

## About

Built as a learning project
