##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Navigation helpers — tile path computation and resource lookup
##

def navigate_to_tile(tile_index: int) -> list[str]:
    if tile_index == 0:
        return []

    idx = tile_index
    row = 0
    col = 0
    while idx > 0:
        row += 1
        row_width = 2 * row + 1
        if idx <= row_width:
            col = idx - 1
            break
        idx -= row_width

    offset = col - row

    moves = ["Forward"] * row
    if offset < 0:
        moves.append("Left")
        moves.extend(["Forward"] * abs(offset))
    elif offset > 0:
        moves.append("Right")
        moves.extend(["Forward"] * offset)
    return moves


def find_resource(tiles: list[str], resource: str) -> int:
    for i, tile in enumerate(tiles):
        if resource in tile.split():
            return i
    return -1
