from flask import Flask, request, jsonify

app = Flask(__name__)

@app.post("/reading")
def reading():
    data = request.get_json(silent=True)
    if data is None:
        return jsonify(error="body must be JSON"), 400
    t = data.get("t")
    h = data.get("h")
    if not isinstance(t, (int, float)) or not isinstance(h, (int, float)):
        return jsonify(error="t and h must be numbers"), 400
    print("received:", data)
    return jsonify(status="ok"), 200

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)