# classifier_server.py
from http.server import BaseHTTPRequestHandler, HTTPServer
import subprocess
import sys
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
TESTER_PATH = BASE_DIR / "Tester.py"


class Handler(BaseHTTPRequestHandler):
    def _send_plain(self, code: int, body: str):
        body_bytes = (body + "\n").encode()
        self.send_response(code)
        self.send_header("Content-Type", "text/plain")
        self.send_header("Content-Length", str(len(body_bytes)))
        self.send_header("Connection", "close")
        self.end_headers()
        self.wfile.write(body_bytes)

    def do_GET(self):
        if self.path != "/classify":
            self.send_error(404)
            return

        # Run Tester.py in the project directory so it finds models and assets.
        try:
            proc = subprocess.run(
                [sys.executable, str(TESTER_PATH)],
                cwd=str(BASE_DIR),
                capture_output=True,
                text=True,
                timeout=120,  # generous timeout for model load + capture
            )
        except subprocess.TimeoutExpired:
            print("[server] ERROR: Tester.py timed out")
            self._send_plain(500, "timeout")
            return
        except Exception as exc:
            print(f"[server] ERROR: exec failed: {exc}")
            self._send_plain(500, f"exec_error:{exc}")
            return

        stdout = (proc.stdout or "").strip()
        stderr = (proc.stderr or "").strip()

        # Look for an explicit 0/1 result bit anywhere in stdout (prefer last occurrence)
        lines = [ln.strip() for ln in stdout.splitlines() if ln.strip()]
        bit_lines = [ln for ln in lines if ln in ("0", "1")]
        if bit_lines:
            payload = bit_lines[-1]
        elif lines:
            payload = lines[-1]
        else:
            payload = str(proc.returncode)

        # Accept only 0/1, otherwise report error text
        if payload not in ("0", "1"):
            payload = f"error:{proc.returncode}" + (f" stderr:{stderr}" if stderr else "")

        # Log for debugging
        print("[server] ---- Tester run ----")
        print(f"[server] return code: {proc.returncode}")
        if stdout:
            print("[server] stdout:\n" + stdout)
        if stderr:
            print("[server] stderr:\n" + stderr)
        print(f"[server] payload sent: {payload}")
        print("[server] --------------------")

        self._send_plain(200, payload)


if __name__ == "__main__":
    try:
        print("Serving /classify on 0.0.0.0:8000 (Ctrl+C or ESC in terminal to stop)...")
        HTTPServer(("0.0.0.0", 8000), Handler).serve_forever()
    except KeyboardInterrupt:
        print("\nServer stopped.")