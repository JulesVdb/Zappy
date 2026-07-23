##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Entry point — argument parsing and client startup
##

import sys
import argparse
from client import Client


def parse_args(argv):
    parser = argparse.ArgumentParser(
        prog="zappy_ai",
        usage="./zappy_ai -p port -n name -h machine",
        add_help=False
    )
    parser.add_argument("-p", type=int, required=True, dest="port", help="port number")
    parser.add_argument("-n", type=str, required=True, dest="name", help="name of the team")
    parser.add_argument("-h", type=str, required=False, dest="machine", default="localhost", help="name of the machine")
    parser.add_argument("--help", action="help", help="show this help message and exit")
    return parser.parse_args(argv)

def main():
    args = parse_args(sys.argv[1:])
    client = Client(args.port, args.name, args.machine)
    client.run()


if __name__ == "__main__":
    main()
