##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Brain — sense / think / act decision loop driving the player
##

import os

from navigation import navigate_to_tile, find_resource

FOOD_CRITICAL = 10
FOOD_LOW = 30
FOOD_TARGET = 50
FOOD_INCANT_MIN = 25

EXPLORE_MOVES = 2
FORK_FOOD_MIN = 25
FORKS_PER_NODE = 2
MAX_GEN = 2
FORK_COOLDOWN = 8
BEACON_BROADCAST = 3
FOLLOW_BUDGET = 15
RALLY_WAIT = 15

TOWARD_DIRECTION = {
    0: [],
    1: ["Forward"],
    2: ["Forward", "Left", "Forward"],
    3: ["Left", "Forward"],
    4: ["Left", "Forward", "Left", "Forward"],
    5: ["Left", "Left", "Forward"],
    6: ["Right", "Right", "Forward"],
    7: ["Right", "Forward"],
    8: ["Forward", "Right", "Forward"],
}


def _parse_zappy(text):
    parts = text.split(":")
    if len(parts) < 3 or parts[0] != "ZAPPY":
        return None, None, None
    level = int(parts[2]) if parts[2].isdigit() else None
    return parts[1], level, parts[0]


class Brain:
    def __init__(self, player):
        self.player = player
        self._queue = []
        self._look_ready = False
        self._incanting = False
        self._incant_ticks = 0
        self._explore_step = 0
        self._explore_decisions = 0
        self._gen = int(os.environ.get("ZAPPY_GEN", "0"))
        self._max_forks = FORKS_PER_NODE if self._gen < MAX_GEN else 0
        self._forks = 0
        self._last_fork_decision = -FORK_COOLDOWN
        self._help_dir = None
        self._follow_left = 0
        self._rally_left = 0
        self._beacon_count = 0

    def on_look(self):
        self._look_ready = True

    def on_incantation_success(self):
        self._incanting = False
        self._incant_ticks = 0
        self._look_ready = False
        self._queue.clear()

    def on_incantation_failed(self):
        self._incanting = False
        self._incant_ticks = 0
        self._look_ready = False
        self._queue.clear()

    def on_eject(self, direction):
        self._queue.clear()
        self._help_dir = None
        self._follow_left = 0
        self._rally_left = 0
        self._look_ready = False

    def on_broadcast(self, direction, text):
        team, level, tag = _parse_zappy(text)
        if tag is None or team != self.player.team or level != self.player.level:
            return
        if direction == 0:
            self._rally_left = RALLY_WAIT
        else:
            self._help_dir = direction
            self._follow_left = FOLLOW_BUDGET

    def tick(self, send_fn, pending):
        if self._queue:
            if pending < 3:
                send_fn(self._queue.pop(0))
            return
        if self._incanting:
            self._incant_ticks += 1
            return
        if pending > 0:
            return
        if not self._look_ready:
            send_fn("Inventory")
            send_fn("Look")
            return
        self._look_ready = False
        self._plan(send_fn)

    def _plan(self, send_fn):
        self._explore_decisions += 1
        look = self.player.last_look
        if not look:
            self._wander()
            return
        food = self.player.inventory.get("food", 0)
        tile0 = look[0].split()

        food_here = tile0.count("food")
        if food_here > 0 and food < FOOD_TARGET:
            want = min(food_here, FOOD_TARGET - food)
            for _ in range(want):
                self._queue.append("Take food")
            self._queue.append("Inventory")
            return

        if food < FOOD_LOW:
            idx = find_resource(look, "food")
            if idx > 0:
                self._goto_and_take(idx, ["food"])
                return
            self._wander()
            return

        if self._try_fork(food):
            return

        if self._help_dir is not None and self._follow_left > 0:
            if self._help_dir == 0:
                self._help_dir = None
            else:
                moves = TOWARD_DIRECTION.get(self._help_dir, ["Forward"])
                self._follow_left -= len(moves)
                self._queue.extend(moves)
                self._help_dir = None
                return

        missing = self.player.missing_for_elevation()
        if not missing and self.player.can_elevate():
            self._plan_elevation(send_fn, look, food)
            return

        if self._rally_left > 0:
            self._rally_left -= 1
            self._queue.extend(["Inventory", "Look"])
            return

        if missing:
            target = self._nearest_useful_tile(look, missing)
            if target >= 0:
                wanted = list(missing.keys())
                if food < FOOD_TARGET:
                    wanted.append("food")
                self._goto_and_take(target, wanted)
                return

        self._wander()

    def _plan_elevation(self, send_fn, look, food):
        if food < FOOD_INCANT_MIN:
            self._wander()
            return
        req = self.player.elevation_requirements()
        need_players = req.get("players", 1)
        players_here = look[0].split().count("player") if look else 1
        if need_players <= 1 or players_here >= need_players:
            if need_players <= 1 and players_here > 1:
                self._queue.append("Eject")
                self._queue.extend(["Inventory", "Look"])
                return
            for resource, count in req.items():
                if resource == "players":
                    continue
                for _ in range(count):
                    self._queue.append(f"Set {resource}")
            self._queue.append("Incantation")
            self._incanting = True
            self._incant_ticks = 0
            self.player.consume_resources(req)
            return
        self._beacon_count += 1
        if self._beacon_count % BEACON_BROADCAST == 0:
            send_fn(f"Broadcast ZAPPY:{self.player.team}:{self.player.level}")
        if self._forks < self._max_forks and food > FORK_FOOD_MIN:
            self._queue.append("Fork")
            self._forks += 1
        self._queue.extend(["Inventory", "Look"])

    def _nearest_useful_tile(self, look, missing):
        for idx, tile in enumerate(look):
            items = tile.split()
            if any(items.count(r) > 0 for r in missing):
                return idx
        return -1

    def _goto_and_take(self, idx, resources):
        tile = self.player.last_look[idx].split()
        food = self.player.inventory.get("food", 0)
        self._queue.extend(navigate_to_tile(idx))
        for resource in resources:
            count = tile.count(resource)
            if resource == "food":
                count = min(count, max(0, FOOD_TARGET - food))
            for _ in range(count):
                self._queue.append(f"Take {resource}")
        self._queue.append("Inventory")

    def _wander(self):
        pattern = ["Forward", "Forward", "Right", "Forward", "Forward", "Left"]
        for _ in range(EXPLORE_MOVES):
            self._queue.append(pattern[self._explore_step % len(pattern)])
            self._explore_step += 1

    def _try_fork(self, food):
        if (self._forks < self._max_forks
                and food >= FORK_FOOD_MIN
                and self._explore_decisions - self._last_fork_decision >= FORK_COOLDOWN):
            self._last_fork_decision = self._explore_decisions
            self._forks += 1
            self._queue.append("Fork")
            return True
        return False
