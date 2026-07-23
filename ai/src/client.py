##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## TCP client — connection, handshake, select loop, command queue
##

import os
import sys
import socket
import select
import subprocess

from protocol import LineBuffer, parse_line, MessageType
from player import Player
from brain import Brain

MAX_PENDING_COMMANDS = 10
RECV_SIZE = 4096
INCANTATION_TIMEOUT_TICKS = 360


class Client:
    def __init__(self, port, team, host="localhost"):
        self.port = port
        self.team = team
        self.host = host
        self.sock = None
        self.player = None
        self.brain = None
        self._buf = LineBuffer()
        self._pending = 0
        self._alive = True
        self._incanting = False
        self._incantation_ticks = 0
        self._line_queue = []
        self._cmd_queue = []

    def connect(self):
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.sock.connect((self.host, self.port))

    def _recv_handshake_line(self):
        if self._line_queue:
            return self._line_queue.pop(0)
        while True:
            data = self.sock.recv(RECV_SIZE).decode()
            lines = self._buf.feed(data)
            if lines:
                self._line_queue.extend(lines[1:])
                return lines[0]

    def handshake(self):
        welcome = self._recv_handshake_line()
        if welcome != "WELCOME":
            sys.exit(1)
        self._send_raw(self.team + "\n")
        slot_line = self._recv_handshake_line()
        world_line = self._recv_handshake_line()
        slot = int(slot_line.strip())
        width, height = map(int, world_line.strip().split())
        self.player = Player(self.team, width, height, slot)
        self.brain = Brain(self.player)
        self.sock.setblocking(False)

    def _send_raw(self, data):
        try:
            self.sock.sendall(data.encode())
            return True
        except (BrokenPipeError, ConnectionResetError, OSError):
            self._alive = False
            return False

    def send_command(self, command):
        if self._pending >= MAX_PENDING_COMMANDS:
            return False
        if not self._send_raw(command + "\n"):
            return False
        self._pending += 1
        self._cmd_queue.append(command)
        return True

    def _handle_message(self, msg):
        if msg.type == MessageType.DEAD:
            self._alive = False
            return
        if msg.type == MessageType.EJECT:
            self.brain.on_eject(msg.data["direction"])
            return
        if msg.type == MessageType.BROADCAST:
            self.brain.on_broadcast(msg.data["direction"], msg.data["text"])
            return
        if msg.type == MessageType.ELEVATION_UNDERWAY:
            self._incanting = True
            self._incantation_ticks = 0
            return

        self._pending = max(0, self._pending - 1)
        cmd = self._cmd_queue.pop(0) if self._cmd_queue else ""

        if cmd == "Fork" and msg.type == MessageType.OK:
            self._spawn_child()
            return
        if cmd == "Incantation" and msg.type == MessageType.KO:
            self._incanting = False
            self._incantation_ticks = 0
            self.brain.on_incantation_failed()
            return
        if msg.type == MessageType.CURRENT_LEVEL:
            self._incanting = False
            self._incantation_ticks = 0
            self.player.level = msg.data["level"]
            self.brain.on_incantation_success()
        elif msg.type == MessageType.LOOK:
            self.player.update_look(msg.data["tiles"])
            self.brain.on_look()
        elif msg.type == MessageType.INVENTORY:
            self.player.update_inventory(msg.data["tiles"])

    def _flush_handshake_buffer(self):
        for line in self._line_queue:
            self._handle_message(parse_line(line))
        self._line_queue.clear()

    def run(self):
        self.connect()
        self.handshake()
        while self._alive:
            self._flush_handshake_buffer()
            readable, _, _ = select.select([self.sock], [], [], 0.05)
            if readable:
                try:
                    data = self.sock.recv(RECV_SIZE).decode()
                except ConnectionResetError:
                    break
                if not data:
                    break
                for line in self._buf.feed(data):
                    self._handle_message(parse_line(line))
            self._think()
        self.sock.close()

    def _spawn_child(self):
        env = dict(os.environ)
        env["ZAPPY_GEN"] = str(int(os.environ.get("ZAPPY_GEN", "0")) + 1)
        subprocess.Popen(sys.argv, env=env)

    def _think(self):
        if self._cmd_queue and self._cmd_queue[0] == "Incantation":
            self._incantation_ticks += 1
            if self._incantation_ticks >= INCANTATION_TIMEOUT_TICKS:
                self._incantation_ticks = 0
                self._cmd_queue.pop(0)
                self._pending = max(0, self._pending - 1)
                self._incanting = False
                self.brain.on_incantation_failed()
        else:
            self._incantation_ticks = 0
        self.brain.tick(self.send_command, self._pending)
