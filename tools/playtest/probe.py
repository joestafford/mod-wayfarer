"""Verify dedicated local logins and realm registration using WotLK SRP."""

import hashlib
import os
from pathlib import Path
import secrets
import socket
import struct

HOST = os.environ.get("WAYFARER_LISTEN_IP", "127.0.0.1")
ACCOUNT_NAMES = {"WAYFARERDEVADMIN", "WAYFARERDEVUSER"}
MODULUS = int("894B645E89E1535BBDAD5B8B290650530801B18EBFBF5E8FAB3C82872A3E9BB7", 16)


def sha(*parts):
    return hashlib.sha1(b"".join(parts)).digest()


def integer(value):
    return int.from_bytes(value, "little")


def read(connection, size):
    data = bytearray()
    while len(data) < size:
        chunk = connection.recv(size - len(data))
        if not chunk:
            raise RuntimeError("Local server closed the connection early")
        data.extend(chunk)
    return bytes(data)


def check(condition, message):
    if not condition:
        raise RuntimeError(message)


def realm_list(user, password):
    identity = user.encode("ascii")
    login = struct.pack("<4sBBBH4s4s4sIIB", b"WoW\0", 3, 3, 5, 12340,
                        b"68x\0", b"niW\0", b"SUne", 0, 0, len(identity)) + identity
    with socket.create_connection((HOST, 3724), timeout=5) as auth:
        auth.sendall(struct.pack("<BBH", 0, 8, len(login)) + login)
        check(read(auth, 3) == b"\0\0\0", "Local account challenge failed")
        server_key = read(auth, 32)
        generator = read(auth, read(auth, 1)[0])
        prime = read(auth, read(auth, 1)[0])
        salt = read(auth, 32)
        read(auth, 16)
        check(read(auth, 1) == b"\0", "Unexpected local account security flags")
        check(generator == b"\x07" and integer(prime) == MODULUS, "Unexpected SRP parameters")
        secret = secrets.randbits(256)
        client_key = pow(7, secret, MODULUS).to_bytes(32, "little")
        private = integer(sha(salt, sha(identity, b":", password.encode("ascii"))))
        scramble = integer(sha(client_key, server_key))
        shared = pow((integer(server_key) - 3 * pow(7, private, MODULUS)) % MODULUS,
                     secret + scramble * private, MODULUS).to_bytes(32, "little")
        offset = (len(shared) - len(shared.lstrip(b"\0")) + 1) // 2
        left, right = sha(shared[2 * offset::2]), sha(shared[2 * offset + 1::2])
        key = bytes(byte for pair in zip(left, right) for byte in pair)
        group = bytes(a ^ b for a, b in zip(sha(prime), sha(generator)))
        proof = sha(group, sha(identity), salt, client_key, server_key, key)
        auth.sendall(b"\x01" + client_key + proof + bytes(22))
        check(read(auth, 2) == b"\x01\0", "Local account proof failed")
        check(read(auth, 20) == sha(client_key, proof, key), "Local server proof failed")
        read(auth, 10)
        auth.sendall(b"\x10" + bytes(4))
        opcode, size = struct.unpack("<BH", read(auth, 3))
        check(opcode == 0x10, "Expected a realm-list response")
        packet = read(auth, size)
        check(struct.unpack_from("<H", packet, 4)[0] == 1, "Expected exactly one local realm")
        check(packet[7] == 0 and not packet[8] & 2, "Local realm is locked or offline")
        name, address, _ = packet[9:].split(b"\0", 2)
        check(name == b"Wayfarer Development" and address == f"{HOST}:8085".encode("ascii"),
              "Realm registration does not match the local endpoint")


def main():
    path = Path(os.environ["WAYFARER_STATE"]) / "secrets/client-accounts.txt"
    credentials = dict(line.split() for line in path.read_text().splitlines())
    check(set(credentials) == ACCOUNT_NAMES, "Expected only the dedicated playtest accounts")
    for user, password in credentials.items():
        realm_list(user, password)
    with socket.create_connection((HOST, 8085), timeout=5) as world:
        header = read(world, 4)
        check(integer(header[2:]) == 0x1EC, "Local world listener did not send its authentication challenge")
        read(world, int.from_bytes(header[:2], "big") - 2)
    print(f"Both local accounts authenticated. Wayfarer Development is online at {HOST}:8085.")


if __name__ == "__main__":
    main()
