##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Server response parser
##

from enum import Enum, auto


class MessageType(Enum):
    OK = auto()
    KO = auto()
    DEAD = auto()
    LOOK = auto()
    INVENTORY = auto()
    BROADCAST = auto()
    EJECT = auto()
    ELEVATION_UNDERWAY = auto()
    CURRENT_LEVEL = auto()
    CONNECT_NBR = auto()
    WELCOME = auto()
    UNKNOWN = auto()


class ServerMessage:
    def __init__(self, msg_type, raw, data=None):
        self.type = msg_type
        self.raw = raw
        self.data = data


def _make(msg_type, line, data=None):
    return ServerMessage(msg_type, line, data)


def _parse_bracket(line):
    tiles = [t.strip() for t in line[1:-1].split(",")]
    first = tiles[0] if tiles else ""
    parts = first.split()
    if len(parts) == 2 and parts[1].isdigit():
        return _make(MessageType.INVENTORY, line, {"tiles": tiles})
    return _make(MessageType.LOOK, line, {"tiles": tiles})


def _parse_broadcast(line):
    rest = line[len("message "):]
    comma = rest.index(",")
    return _make(MessageType.BROADCAST, line, {
        "direction": int(rest[:comma].strip()),
        "text": rest[comma + 1:].strip(),
    })


def _parse_eject(line):
    return _make(MessageType.EJECT, line, {
        "direction": int(line.split(":")[1].strip()),
    })


def _parse_current_level(line):
    return _make(MessageType.CURRENT_LEVEL, line, {
        "level": int(line.split(":")[1].strip()),
    })


def parse_line(line):
    line = line.strip()
    if line == "WELCOME":
        return _make(MessageType.WELCOME, line)
    if line == "ok":
        return _make(MessageType.OK, line)
    if line == "ko":
        return _make(MessageType.KO, line)
    if line == "dead":
        return _make(MessageType.DEAD, line)
    if line == "Elevation underway":
        return _make(MessageType.ELEVATION_UNDERWAY, line)
    if line.startswith("Current level:"):
        return _parse_current_level(line)
    if line.startswith("message "):
        return _parse_broadcast(line)
    if line.startswith("eject:"):
        return _parse_eject(line)
    if line.startswith("[") and line.endswith("]"):
        return _parse_bracket(line)

    if line.lstrip("-").isdigit():
        return _make(MessageType.CONNECT_NBR, line, {"value": int(line)})
    return _make(MessageType.UNKNOWN, line)


class LineBuffer:
    def __init__(self):
        self._buf = ""

    def feed(self, data):
        self._buf += data
        lines = []
        while "\n" in self._buf:
            line, self._buf = self._buf.split("\n", 1)
            lines.append(line)
        return lines
