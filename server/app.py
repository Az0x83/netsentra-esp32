from flask import Flask, request
from config import API_KEY
import hmac
import time
app = Flask(__name__)

last_seen = None


@app.get("/health")
def health():
    return {"status": "ok"}


@app.post("/heartbeat")
def heartbeat():

    key = request.headers.get("X-API-Key", "") #1 lire la clé envoyée
    if not hmac.compare_digest(key.encode(), API_KEY.encode()): #2 est-ce la bonne ?
        print("Rejected: bad key from", request.remote_addr)
        return {"error": "unauthorized"}, 401

    data = request.get_json(silent=True)  # None si JSON non valide

    if not isinstance(data, dict) or "device_id" not in data:
        return {"error": "invalid data"}, 400

    global last_seen          
    last_seen = time.time()   # heure de ce message

    print("Heartbeat:", data)
    return {"status": "received"}


@app.get("/status")
def status():
    online = last_seen is not None and time.time() - last_seen <= 30 # online si un message a été reçu dans les 30 dernières s
    seconds_ago = None if last_seen is None else int(time.time() - last_seen)
    return {"online": online, "seconds_ago": seconds_ago}

@app.get("/")
def dashboard():
    return app.send_static_file("index.html")


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)