# Netsentra

[Version française](README.fr.md)

A small ESP32 library with its own server and web dashboard. Add a few lines to your sketch and see on your PC whether your board is alive. A beginner IoT security project: fork it and try it.

**Is my ESP32 still running?** Netsentra answers that from your browser, without a cloud account: your data goes to your own PC.

- **A few lines of code** to connect a board
- **Server and dashboard included**, with a start script
- **Authenticated messages** and a brute-force alert

Current version: **v1.0** (one device).

## Preview

![Dashboard](docs/dashboard.png)

![Event log with intrusion alert](docs/events.png)

![Hardware setup](docs/montage.jpg)

## Features

- Online / offline status (offline after 30 s without a message)
- API key authentication between the ESP32 and the server
- Server-side validation of incoming data
- Event log: first message, device reboot, rejected key
- Brute-force alert: 5 rejected keys from the same IP within 60 s
- Small reusable ESP32 library (`lib/Netsentra`), with an optional status LED

## Architecture

```text
ESP32  --POST /heartbeat (Wi-Fi, HTTP, API key)-->  Flask server  <--GET /status, /events--  Web dashboard
```

## The library

```cpp
#include <Arduino.h>
#include <Netsentra.h>
#include "secrets.h"

Netsentra device("esp32-01", SERVER_URL, API_KEY, 25); // omit 25 if there is no LED

void setup()
{
    Serial.begin(115200);
    device.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop()
{
    device.update(); // sends a heartbeat, then waits 10 s
}
```

| Method                                     | What it does                                       |
| ------------------------------------------ | -------------------------------------------------- |
| `Netsentra(id, serverUrl, apiKey, ledPin)` | Stores the settings. `ledPin` is optional          |
| `begin(ssid, password)`                    | Connects to Wi-Fi. Blocks until connected          |
| `update()`                                 | Sends one authenticated heartbeat, then waits 10 s |

**Use it in your own project:** copy the `lib/Netsentra` folder into your project's `lib/` folder, and keep the server from this repository running.

## Quick start

**You need:** Windows, Linux or macOS, Python 3, VS Code with the PlatformIO extension, and an ESP32 board (tested on a Freenove ESP32-WROVER). The ESP32 and the PC must be on the same network.

### 1. Fork and clone this repository

### 2. Start the server

Read the script for your system, then run it from the project folder:

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File .\start.ps1
```

```bash
# Linux / macOS (read start.sh first)
bash start.sh
```

On Debian or Ubuntu you may need `sudo apt install python3-venv`. On macOS, port 5000 may be taken by AirPlay Receiver: turn it off in System Settings.

On the first run it installs Flask, creates your own API key and prints it. Keep this window open.

### 3. Configure the ESP32

Copy `include/secrets.example.h` to `include/secrets.h` and fill in your Wi-Fi, your PC's IP address (`ipconfig` on Windows, `ip addr` on Linux, `ipconfig getifaddr en0` on macOS) and the API key (also stored in `server/config.py`).

### 4. Upload

Click **Upload** in PlatformIO, then open <http://127.0.0.1:5000>.

If the serial monitor shows `-1`, check the IP address and allow TCP port 5000 in your firewall, for your local network only. `401` means the key is wrong.

## Known limitations

- HTTP is not encrypted: the API key can be captured by someone able to intercept traffic on the local network. Use it on a trusted network only.
- The dashboard, `/status` and `/events` have no authentication.
- The brute-force detection raises an alert but does not block the sender.
- Events are kept in memory and lost when the server restarts.
- The server tracks a single device.
- `update()` blocks the program while waiting.
- Flask's development server is used.

## Roadmap

| Version  | Goal                                 | Status   |
| -------- | ------------------------------------ | -------- |
| **v1.0** | Monitor one device                   | Released |
| **v1.1** | See all your devices                 | Next     |
| **v1.2** | A library that stays out of your way | Planned  |
| **v1.3** | Never lose history                   | Planned  |
| **v2.0** | Secure by default                    | Planned  |

### v1.1: see all your devices

- [ ] One dashboard card per device
- [ ] Device name in every event
- [ ] Online / offline count at a glance

### v1.2

- [ ] Non-blocking `update()`
- [ ] Automatic Wi-Fi reconnection
- [ ] Custom events: `device.sendEvent("Door opened")`
- [ ] Examples and installation with `lib_deps`

### v1.3: never lose history

- [ ] Devices and events saved in SQLite
- [ ] Device health: Wi-Fi signal, free memory, reset reason
- [ ] Uptime chart

### v2.0: secure by default

- [ ] HTTPS
- [ ] One API key per device
- [ ] Dashboard login
- [ ] Temporary block after repeated bad keys

### Ideas to explore

- Notifications when a device goes offline
- Remote commands, such as blinking a LED to find a board
- Over-the-air firmware updates

## About

Built as a learning project
