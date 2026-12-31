# Netsentra

[English version](README.md)

Une petite bibliothèque ESP32 avec son serveur et son tableau de bord web. Quelques lignes dans votre programme suffisent pour voir sur votre PC si la carte répond. Projet débutant de sécurité IoT : forkez-le et essayez.

**Mon ESP32 fonctionne-t-il toujours ?** Netsentra répond à cette question dans votre navigateur, sans compte cloud : vos données restent sur votre PC.

- **Quelques lignes de code** pour connecter une carte
- **Serveur et tableau de bord fournis**, avec un script de démarrage
- **Messages authentifiés** et alerte de force brute

Version actuelle : **v1.0** (une carte).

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
- Petite bibliothèque ESP32 réutilisable (`lib/Netsentra`), avec LED d'état optionnelle

## Architecture

```text
ESP32  --POST /heartbeat (Wi-Fi, HTTP, clé API)-->  Serveur Flask  <--GET /status, /events--  Tableau de bord
```

## La bibliothèque

```cpp
#include <Arduino.h>
#include <Netsentra.h>
#include "secrets.h"

Netsentra device("esp32-01", SERVER_URL, API_KEY, 25); // retirer 25 s'il n'y a pas de LED

void setup()
{
    Serial.begin(115200);
    device.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop()
{
    device.update(); // envoie un message puis attend 10 s
}
```

| Méthode                                    | Rôle                                              |
| ------------------------------------------ | ------------------------------------------------- |
| `Netsentra(id, serverUrl, apiKey, ledPin)` | Enregistre les réglages. `ledPin` est optionnel   |
| `begin(ssid, password)`                    | Se connecte au Wi-Fi. Bloque jusqu'à la connexion |
| `update()`                                 | Envoie un message authentifié puis attend 10 s    |

**Dans votre propre projet :** copiez le dossier `lib/Netsentra` dans le dossier `lib/` de votre projet, et gardez le serveur de ce dépôt lancé.

## Démarrage rapide

**Il faut :** Windows, Linux ou macOS, Python 3, VS Code avec l'extension PlatformIO et une carte ESP32 (testé sur une Freenove ESP32-WROVER). L'ESP32 et le PC doivent être sur le même réseau.

### 1. Forker et cloner ce dépôt

### 2. Lancer le serveur

Lisez le script de votre système, puis lancez-le depuis le dossier du projet :

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File .\start.ps1
```

```bash
# Linux / macOS (lisez start.sh avant)
bash start.sh
```

Sur Debian ou Ubuntu, il faut parfois `sudo apt install python3-venv`. Sur macOS, le port 5000 peut être pris par le récepteur AirPlay : désactivez-le dans les Réglages Système.

Au premier lancement, il installe Flask, crée votre propre clé API et l'affiche. Gardez cette fenêtre ouverte.

### 3. Configurer l'ESP32

Copiez `include/secrets.example.h` en `include/secrets.h`, puis indiquez votre Wi-Fi, l'adresse IP du PC (`ipconfig` sous Windows, `ip addr` sous Linux, `ipconfig getifaddr en0` sous macOS) et la clé API (aussi enregistrée dans `server/config.py`).

### 4. Téléverser

Cliquez sur **Upload** dans PlatformIO, puis ouvrez <http://127.0.0.1:5000>.

Si le moniteur série affiche `-1`, vérifiez l'adresse IP et autorisez le port TCP 5000 dans votre pare-feu, pour votre réseau local uniquement. `401` signifie que la clé est fausse.

## Limites connues

- HTTP n'est pas chiffré : la clé API peut être interceptée par quelqu'un capable d'écouter le trafic du réseau local. À utiliser sur un réseau de confiance uniquement.
- Le tableau de bord, `/status` et `/events` n'ont pas d'authentification.
- La détection de force brute déclenche une alerte mais ne bloque pas l'émetteur.
- Les événements sont gardés en mémoire et perdus au redémarrage du serveur.
- Le serveur suit un seul appareil.
- `update()` bloque le programme pendant l'attente.
- Le serveur de développement de Flask est utilisé.

## Feuille de route

| Version  | Objectif                             | État      |
| -------- | ------------------------------------ | --------- |
| **v1.0** | Surveiller une carte                 | Publiée   |
| **v1.1** | Voir toutes ses cartes               | Prochaine |
| **v1.2** | Une bibliothèque qui se fait oublier | Prévue    |
| **v1.3** | Ne plus perdre l'historique          | Prévue    |
| **v2.0** | Sécurisé par défaut                  | Prévue    |

### v1.1 : voir toutes ses cartes

- [ ] Une case par carte sur le tableau de bord
- [ ] Nom de la carte dans chaque événement
- [ ] Nombre de cartes en ligne / hors ligne en un coup d'œil

### v1.2

- [ ] `update()` non bloquant
- [ ] Reconnexion Wi-Fi automatique
- [ ] Événements personnalisés : `device.sendEvent("Porte ouverte")`
- [ ] Exemples et installation avec `lib_deps`

### v1.3 : ne plus perdre l'historique

- [ ] Cartes et événements enregistrés dans SQLite
- [ ] Santé de la carte : signal Wi-Fi, mémoire libre, cause du redémarrage
- [ ] Graphique de disponibilité

### v2.0 : sécurisé par défaut

- [ ] HTTPS
- [ ] Une clé API par carte
- [ ] Connexion au tableau de bord
- [ ] Blocage temporaire après plusieurs clés fausses

### Idées à explorer

- Notification quand une carte passe hors ligne
- Commandes à distance, par exemple faire clignoter une LED pour retrouver une carte
- Mise à jour du programme par Wi-Fi (OTA)

## À propos

Projet d'apprentissage
