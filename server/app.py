import hmac
import time

from flask import Flask, request
from config import API_KEY

app = Flask(__name__)

last_seen = None
last_uptime = None
events = []
failed_attempts = {}   


# Add un event en haut de la liste
def add_event(message):
    heure = time.strftime("%H:%M:%S")
    events.insert(0, heure + " - " + message)

    if len(events) > 50: # on garde les 50 plus récents
        events.pop()


# Add un échec et déclenche l'alerte au 5e en une minute
def record_failure(ip):
    now = time.time()

    # On garde seulement les échecs de moins de 60 secondes
    recent = []
    for t in failed_attempts.get(ip, []):
        if now - t <= 60:
            recent.append(t)

    recent.append(now)
    failed_attempts[ip] = recent

    if len(recent) == 5:
        add_event(" ALERTE : intrusion possible (" + ip + ")")


@app.get("/")
def dashboard():
    return app.send_static_file("index.html")


@app.get("/health")
def health():
    return {"status": "ok"}


@app.post("/heartbeat")
def heartbeat():
    global last_seen, last_uptime

    # 1 Vérifier la clé
    key = request.headers.get("X-API-Key", "")
    if not hmac.compare_digest(key.encode(), API_KEY.encode()):
        add_event("Clé refusée (" + request.remote_addr + ")") #event clé refusé
        record_failure(request.remote_addr)
        return {"error": "unauthorized"}, 401

    # 2 Vérifier les données
    data = request.get_json(silent=True)
    if not isinstance(data, dict):
        return {"error": "invalid data"}, 400
    if "device_id" not in data:
        return {"error": "invalid data"}, 400
    if not isinstance(data.get("uptime"), int):
        return {"error": "invalid data"}, 400

    # 3 Détecter un démarrage ou un redémarrage
    if last_uptime is None:
        add_event("Premier message reçu")
    elif data["uptime"] < last_uptime:
        add_event("Redémarrage de la carte")

    # 4. Mémoriser ce message
    last_uptime = data["uptime"]
    last_seen = time.time()
    print("Heartbeat:", data)
    return {"status": "received"}


@app.get("/status")
def status():
    if last_seen is None: #aucun message reçu
        return {"online": False, "seconds_ago": None}

    seconds_ago = int(time.time() - last_seen)
    return {"online": seconds_ago <= 30, "seconds_ago": seconds_ago}


@app.get("/events")
def get_events():
    return {"events": events}


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)