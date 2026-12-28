from flask import Flask, request
from config import API_KEY
import hmac

app = Flask(__name__)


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

    print("Heartbeat:", data)
    return {"status": "received"}

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)