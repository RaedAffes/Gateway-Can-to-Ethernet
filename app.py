from flask import Flask, send_file, request, jsonify
import subprocess
import os

app = Flask(__name__)
processes = {}
log_paths = {
    "can": "/tmp/can_log.txt",
    "ethernet": "/tmp/ethernet_log.txt",
    "gateway": "/tmp/gateway_log.txt" 
} 

executables = {
    "can": "./can_app", 
    "ethernet": "./ethernet_app",
    "gateway": "./gateway_app"
}

@app.route("/")
def index():
    return send_file("index.html")

@app.route("/<component>", methods=["POST"])
def control(component):
    if component not in executables:
        return jsonify({"status": "error", "message": "Unknown component"}), 400

    action = request.json.get("action")
    exe = executables[component]
    log_file = log_paths[component]

    if action == "start":
        if component in processes and processes[component].poll() is None:
            return jsonify({"status": "success", "message": f"{component.capitalize()} already running."})
        with open(log_file, "w") as f:
            f.write(f"--- Starting {component} ---\n")
        proc = subprocess.Popen(
            [exe],
            stdout=open(log_file, "a"),
            stderr=subprocess.STDOUT,
            text=True
        )
        processes[component] = proc
        return jsonify({"status": "success", "message": f"{component.capitalize()} started."})

    elif action == "stop":
        if component in processes and processes[component].poll() is None:
            processes[component].terminate()
            processes[component].wait()
            return jsonify({"status": "success", "message": f"{component.capitalize()} stopped."})
        return jsonify({"status": "success", "message": f"{component.capitalize()} was not running."})

    return jsonify({"status": "error", "message": "Unknown action"}), 400

@app.route("/log/<component>")
def get_log(component):
    if component not in log_paths:
        return jsonify({"status": "error", "message": "Invalid component"}), 400
    try:
        with open(log_paths[component], "r") as f:
            return f.read()
    except FileNotFoundError:
        return "--- No log yet ---"

if __name__ == "__main__":
    app.run(debug=True, host="0.0.0.0", port=5000)
