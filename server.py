#!/usr/bin/env python3
"""
=============================================================
  Activity Selection — Local Server
  Compiles activity_selection.c on first run,
  then serves the HTML frontend and handles API calls.
=============================================================
  Usage:
    python server.py
  Then open: http://localhost:8000
=============================================================
"""

import http.server
import json
import os
import subprocess
import sys

PORT      = 8000
C_SOURCE  = "activity_selection.c"
C_BINARY  = "./scheduler"          # compiled output


# ─── Step 1: Compile the C program ───────────────────────────
def compile_c():
    if not os.path.exists(C_SOURCE):
        print(f"[ERROR] {C_SOURCE} not found. Make sure it is in the same folder.")
        sys.exit(1)

    print(f"[*] Compiling {C_SOURCE} ...")
    result = subprocess.run(
        ["gcc", C_SOURCE, "-o", "scheduler"],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        print("[ERROR] Compilation failed:\n", result.stderr)
        sys.exit(1)
    print("[✔] Compiled successfully → ./scheduler")


# ─── Step 2: HTTP Request Handler ────────────────────────────
class GreedyHandler(http.server.SimpleHTTPRequestHandler):

    # Silence default request logs (optional — comment out to see logs)
    def log_message(self, format, *args):
        pass

    def do_GET(self):
        # Serve the main HTML page
        if self.path == "/" or self.path == "/index.html":
            self.serve_file("index.html")
        else:
            super().do_GET()

    def do_POST(self):
        # API endpoint: POST /run  →  body: JSON array of activities
        if self.path == "/run":
            length = int(self.headers.get("Content-Length", 0))
            body   = self.rfile.read(length).decode("utf-8")

            # Validate JSON input
            try:
                data = json.loads(body)
                if not isinstance(data, list):
                    raise ValueError("Expected a JSON array.")
            except Exception as e:
                self.send_json({"error": f"Invalid JSON input: {e}"}, 400)
                return

            # Run the compiled C binary, pass JSON via stdin
            try:
                result = subprocess.run(
                    [C_BINARY],
                    input=body,
                    capture_output=True,
                    text=True,
                    timeout=5
                )
                if result.returncode != 0:
                    self.send_json({"error": f"C program error: {result.stderr}"}, 500)
                    return

                # Return whatever the C program printed to stdout
                output = result.stdout.strip()
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Access-Control-Allow-Origin", "*")
                self.end_headers()
                self.wfile.write(output.encode("utf-8"))

            except subprocess.TimeoutExpired:
                self.send_json({"error": "C program timed out."}, 500)
            except FileNotFoundError:
                self.send_json({"error": "Compiled binary not found. Run server.py again."}, 500)

        else:
            self.send_json({"error": "Unknown endpoint."}, 404)

    def do_OPTIONS(self):
        # Handle CORS preflight
        self.send_response(200)
        self.send_header("Access-Control-Allow-Origin",  "*")
        self.send_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.end_headers()

    def serve_file(self, filename):
        try:
            with open(filename, "rb") as f:
                content = f.read()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.end_headers()
            self.wfile.write(content)
        except FileNotFoundError:
            self.send_json({"error": f"{filename} not found."}, 404)

    def send_json(self, data, status=200):
        body = json.dumps(data).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(body)


# ─── Step 3: Start server ─────────────────────────────────────
if __name__ == "__main__":
    compile_c()

    print(f"\n{'='*52}")
    print(f"  Activity Selection Server — Running!")
    print(f"  Open in browser: http://localhost:{PORT}")
    print(f"  Press Ctrl+C to stop.")
    print(f"{'='*52}\n")

    server = http.server.HTTPServer(("", PORT), GreedyHandler)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\n[*] Server stopped.")
