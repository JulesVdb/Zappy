##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Player state — level, inventory, world dimensions
##

RESOURCES = ["food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"]

ELEVATION_REQUIREMENTS = {
    1: {"players": 1, "linemate": 1, "deraumere": 0, "sibur": 0,
        "mendiane": 0, "phiras": 0, "thystame": 0},
    2: {"players": 2, "linemate": 1, "deraumere": 1, "sibur": 1,
        "mendiane": 0, "phiras": 0, "thystame": 0},
    3: {"players": 2, "linemate": 2, "deraumere": 0, "sibur": 1,
        "mendiane": 0, "phiras": 2, "thystame": 0},
    4: {"players": 4, "linemate": 1, "deraumere": 1, "sibur": 2,
        "mendiane": 0, "phiras": 1, "thystame": 0},
    5: {"players": 4, "linemate": 1, "deraumere": 2, "sibur": 1,
        "mendiane": 3, "phiras": 0, "thystame": 0},
    6: {"players": 6, "linemate": 1, "deraumere": 2, "sibur": 3,
        "mendiane": 0, "phiras": 1, "thystame": 0},
    7: {"players": 6, "linemate": 2, "deraumere": 2, "sibur": 2,
        "mendiane": 2, "phiras": 2, "thystame": 1},
}


class Player:
    def __init__(self, team, world_width, world_height, slot):
        self.team = team
        self.world_width = world_width
        self.world_height = world_height
        self.slot = slot
        self.level = 1
        self.inventory = {r: 0 for r in RESOURCES}
        self.inventory["food"] = 10
        self.last_look = []

    def update_inventory(self, tiles):
        for entry in tiles:
            parts = entry.split()
            if len(parts) == 2:
                resource, count = parts[0], int(parts[1])
                if resource in self.inventory:
                    self.inventory[resource] = count

    def update_look(self, tiles):
        self.last_look = tiles

    def can_elevate(self):
        return self.level in ELEVATION_REQUIREMENTS

    def elevation_requirements(self):
        return ELEVATION_REQUIREMENTS.get(self.level, {})

    def missing_for_elevation(self):
        if self.level not in ELEVATION_REQUIREMENTS:
            return {}
        req = ELEVATION_REQUIREMENTS[self.level]
        missing = {}
        for resource in RESOURCES:
            needed = req.get(resource, 0)
            have = self.inventory.get(resource, 0)
            if needed > have:
                missing[resource] = needed - have
        return missing

    def consume_resources(self, req):
        for resource, count in req.items():
            if resource == "players":
                continue
            if resource in self.inventory:
                self.inventory[resource] = max(0, self.inventory[resource] - count)
