"""Create two local-only accounts through a transient worldserver console."""

import os
from pathlib import Path
import secrets
import selectors
import subprocess
import time

ADMIN = "WAYFARERDEVADMIN"
PLAYER = "WAYFARERDEVUSER"
CONTAINER = "wayfarer-development-account-setup"
state = Path(os.environ["WAYFARER_STATE"])
data = os.environ["WAYFARER_CLIENT_DATA"]
image = os.environ.get("WAYFARER_RUNTIME_IMAGE", "wayfarer-phase3-local:smoke")
passwords = {name: secrets.token_hex(7).upper() for name in (ADMIN, PLAYER)}
os.umask(0o077)
with (state / "secrets/client-accounts.txt").open("x") as credentials:
    for name, password in passwords.items():
        credentials.write(f"{name} {password}\n")

arguments = [
    "docker", "run", "--rm", "-i", "--log-driver", "none", "--name", CONTAINER,
    "--network", "wayfarer-development_database",
    "-v", f"{state / 'bin'}:/realm/bin:ro",
    "-v", f"{state / 'config'}:/usr/local/etc:ro",
    "-v", f"{data}:/client-data:ro",
    "--entrypoint", "/realm/bin/worldserver", image, "-c", "/usr/local/etc/worldserver.conf",
]
process = subprocess.Popen(arguments, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
try:
    deadline = time.monotonic() + 150
    recent = b""
    submitted = False
    with selectors.DefaultSelector() as selector:
        selector.register(process.stdout, selectors.EVENT_READ)
        while time.monotonic() < deadline:
            if not selector.select(timeout=max(0, deadline - time.monotonic())):
                break
            chunk = os.read(process.stdout.fileno(), 65536)
            if not chunk:
                break
            recent = recent[-128:] + chunk
            if b"World Initialized" in recent:
                commands = (
                    f"account create {ADMIN} {passwords[ADMIN]}\n"
                    f"account create {PLAYER} {passwords[PLAYER]}\n"
                    f"account set gmlevel {ADMIN} 3 -1\n"
                    "server shutdown 1\n"
                )
                process.stdin.write(commands.encode())
                process.stdin.flush()
                process.communicate(timeout=70)
                if process.returncode != 0:
                    raise SystemExit("The account console exited unsuccessfully. Check local account state.")
                submitted = True
                break
        if not submitted:
            raise SystemExit("The private account console did not initialize.")
    print("Submitted local account creation commands. Verify both accounts and access levels.")
finally:
    if process.poll() is None:
        subprocess.run(["docker", "stop", "-t", "8", CONTAINER], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        process.wait(timeout=15)
