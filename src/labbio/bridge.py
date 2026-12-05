"""Cliente mínimo del Bridge del UNO Q, sin App Lab ni Docker.

Habla MessagePack-RPC directamente con `arduino-router` por su socket Unix:

    petición:  [0, msgid, método, [args]]
    respuesta: [1, msgid, error, resultado]

Uso desde la terminal del UNO Q:
    python3 -m labbio.bridge set_led true
"""

import itertools
import socket
import sys

SOCKET_PATH = "/var/run/arduino-router.sock"
_ids = itertools.count(1)


def encode_request(msgid: int, method: str, args) -> bytes:
    """Serializa una petición MsgPack-RPC."""
    import msgpack
    return msgpack.packb([0, msgid, method, list(args)])


def call(method: str, *args, timeout: float = 2.0, path: str = SOCKET_PATH):
    """Llama `method(*args)` en quien lo haya registrado (p. ej. el MCU)."""
    import msgpack
    msgid = next(_ids)
    with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as s:
        s.settimeout(timeout)
        s.connect(path)
        s.sendall(encode_request(msgid, method, args))
        unpacker = msgpack.Unpacker(raw=False)
        while True:
            chunk = s.recv(4096)
            if not chunk:
                raise ConnectionError("el router cerró la conexión sin responder")
            unpacker.feed(chunk)
            for msg in unpacker:
                if msg[0] == 1 and msg[1] == msgid:
                    if msg[2]:
                        raise RuntimeError(f"error RPC: {msg[2]}")
                    return msg[3]


def _parse(arg: str):
    low = arg.lower()
    if low in ("true", "false"):
        return low == "true"
    for cast in (int, float):
        try:
            return cast(arg)
        except ValueError:
            pass
    return arg


def main(argv=None) -> int:
    argv = sys.argv[1:] if argv is None else argv
    if not argv:
        print("uso: python3 -m labbio.bridge METODO [ARGS...]", file=sys.stderr)
        return 2
    print(call(argv[0], *map(_parse, argv[1:])))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
