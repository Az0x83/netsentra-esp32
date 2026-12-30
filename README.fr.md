# Netsentra

[English version](README.md)

Projet débutant de sécurité IoT : un ESP32 envoie en Wi-Fi des messages de présence (heartbeats) authentifiés à un serveur python, et un tableau de bord web montre si l'appareil répond et ce qui s'est passé

## Aperçu

![Tableau de bord](docs/dashboard.png)

![Journal d'événements avec alerte d'intrusion](docs/events.png)

![Montage](docs/montage.png)

## Fonctionnalités

- État en ligne / hors ligne (hors ligne après 30 s sans message)
- Authentification par clé API entre l'ESP32 et le serveur
- Validation côté serveur des données reçues
- Journal d'événements : premier message, redémarrage de la carte, clé refusée
- Alerte de force brute : 5 clés refusées depuis la même adresse IP en 60 s
- LED d'état : clignote pendant la connexion au Wi-Fi, scintille à chaque message accepté

## Architecture

```text
ESP32  --POST /heartbeat (Wi-Fi, HTTP, clé API)-->  Serveur Flask  <--GET /status, /events--  Tableau de bord
```

## Matériel

- Carte Freenove ESP32-WROVER
- 1 LED et 1 résistance sur GPIO25 (LED vers GND)

## Installation

### 1. Secrets (jamais envoyés sur GitHub)

Créer `include/secrets.h` :

```cpp
#pragma once

const char* WIFI_SSID = "nom_du_reseau";
const char* WIFI_PASSWORD = "mot_de_passe";
const char* SERVER_URL = "http://IP_DU_PC:5000/heartbeat";
const char* API_KEY = "ta_cle";
```

Créer `server/config.py` avec la même clé :

```python
API_KEY = "ta_cle"
```

Générer une clé avec `python -c "import secrets; print(secrets.token_hex(16))"`.

### 2. Serveur (Windows)

```powershell
py -m venv .venv
.\.venv\Scripts\python -m pip install flask
.\.venv\Scripts\python server\app.py
```

Tableau de bord : <http://127.0.0.1:5000>

### 3. Firmware

Ouvrir le dossier dans VS Code avec l'extension PlatformIO, puis cliquer sur **Upload**.

## Limites connues

- HTTP n'est pas chiffré : la clé API peut être interceptée par quelqu'un capable d'écouter le trafic du réseau local
- Le tableau de bord, `/status` et `/events` n'ont pas d'authentification
- Les événements sont gardés en mémoire et perdus au redémarrage du serveur
- Le serveur suit un seul appareil

## Améliorations possibles

- HTTPS
- Journal d'événements persistant (SQLite)
- Santé de la carte (signal Wi-Fi, mémoire libre)

## À propos

Projet d'apprentissage
