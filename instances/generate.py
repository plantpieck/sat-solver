"""Generate pigeonhole and graph-coloring instances in DIMACS CNF."""

import argparse
from itertools import combinations


def generate(items, choices, conflicts, conflict_count):
    """Variable (u-1)*choices+c selects choice c for item u, both 1-based."""
    variables = items * choices
    pairs = choices * (choices - 1) // 2
    clauses = items * (1 + pairs) + conflict_count * choices
    if max(variables, clauses) > 2**31 - 1:
        raise ValueError("DIMACS dimensions exceed the solver's integer range")
    print("p cnf", variables, clauses)
    for u in range(items):
        row = range(u * choices + 1, (u + 1) * choices + 1)
        print(*row, 0)
        for a, b in combinations(row, 2):
            print(-a, -b, 0)
    if not choices:
        return
    for u, v in conflicts:
        for c in range(1, choices + 1):
            print(-((u - 1) * choices + c), -((v - 1) * choices + c), 0)


def edge(text):
    try:
        u, v = map(int, text.split(","))
    except ValueError:
        raise argparse.ArgumentTypeError("expected an edge as u,v") from None
    return min(u, v), max(u, v)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_subparsers(dest="mode", required=True)
    ph = modes.add_parser("pigeonhole", help="place pigeons into distinct holes")
    ph.add_argument("pigeons", type=int)
    ph.add_argument("holes", type=int)
    graph = modes.add_parser("coloring", help="color an undirected graph")
    graph.add_argument("vertices", type=int)
    graph.add_argument("colors", type=int)
    graph.add_argument("edges", nargs="*", type=edge, metavar="u,v",
                       help="edges between vertices numbered 1 through vertices")
    args = parser.parse_args()
    if args.mode == "pigeonhole":
        items, choices = args.pigeons, args.holes
        count = items * (items - 1) // 2
    else:
        items, choices = args.vertices, args.colors
        conflicts = sorted(set(args.edges))
        if any(u < 1 or v > items for u, v in conflicts):
            parser.error("edge endpoint outside the declared vertices")
        count = len(conflicts)
    if min(items, choices) < 0:
        parser.error("dimensions must be nonnegative")
    if args.mode == "pigeonhole":
        # Generate pairs lazily, after DIMACS size validation.
        conflicts = ((u, v) for u in range(1, items + 1) for v in range(u + 1, items + 1))
    try:
        generate(items, choices, conflicts, count)
    except ValueError as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
