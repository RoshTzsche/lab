"""El formato MsgPack-RPC byte por byte (no necesita la placa)."""

import pytest

pytest.importorskip("msgpack")

from labbio.bridge import _parse, encode_request


def test_set_led_request_is_13_bytes():
    raw = encode_request(1, "set_led", [True])
    assert raw.hex(" ") == "94 00 01 a7 73 65 74 5f 6c 65 64 91 c3"
    assert len(raw) == 13


def test_cli_argument_parsing():
    assert _parse("true") is True
    assert _parse("42") == 42
    assert _parse("1.5") == 1.5
    assert _parse("hola") == "hola"
