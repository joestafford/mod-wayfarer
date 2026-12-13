"""Run the isolated worldserver's read-only acceptance diagnostics."""

import os
import pty
import selectors
import subprocess
import time

commands = (
    "wayfarer status",
    "wayfarer merchants",
    "wayfarer economy",
    "wayfarer scaling",
    "wayfarer xp",
    "wayfarer price 900001 910751",
    "wayfarer scaling-item 910700 80",
    "wayfarer xp-item 910000",
)
markers = (
    "Wayfarer |", "Keeper of Legacies", "Wayfarer economy", "Wayfarer scaling", "Wayfarer XP",
    "Merchant 900001 item 910751 |", "Theoretical shield 910700", "XP item 910000 |",
)
terminal, child = pty.openpty()
process = subprocess.Popen(
    ["docker", "attach", "--sig-proxy=false", "wayfarer-development-world-1"],
    stdin=child, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
)
os.close(child)
try:
    with selectors.DefaultSelector() as selector:
        selector.register(process.stdout, selectors.EVENT_READ)
        time.sleep(0.5)
        os.write(terminal, ("\n".join(commands) + "\n").encode())
        deadline = time.monotonic() + 15
        output = b""
        while not all(marker.encode() in output for marker in markers):
            timeout = max(0, deadline - time.monotonic())
            if not selector.select(timeout):
                break
            chunk = os.read(process.stdout.fileno(), 8192)
            if not chunk:
                break
            output += chunk
        for line in output.decode(errors="replace").splitlines():
            for marker in markers:
                start = line.find(marker)
                if start >= 0:
                    print(line[start:])
                    break
        if not all(marker.encode() in output for marker in markers):
            raise SystemExit("Expected Wayfarer diagnostics did not all return.")
finally:
    os.close(terminal)
    if process.poll() is None:
        process.kill()
    process.wait(timeout=5)
