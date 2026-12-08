"""Validate a route from standard input and print its contest score."""

import math
from pathlib import Path
import sys


def score(instance, output):
    tokens = iter(instance.split())
    n, input_length, budget = (int(next(tokens)) for _ in range(3))
    agents = [(float(next(tokens)), *(int(next(tokens)) for _ in range(3)))
              for _ in range(n)]
    gain = [[float(next(tokens)) for _ in range(n)] for _ in range(n)]
    risk = [[float(next(tokens)) for _ in range(n)] for _ in range(n)]
    preceding = [(int(next(tokens)) - 1, int(next(tokens)) - 1)
                 for _ in range(int(next(tokens)))]
    intervals = [(int(next(tokens)), int(next(tokens))) for _ in range(n)]

    ids = output.split()
    if any(not token.isascii() or not token.isdecimal() or len(token) > 10 for token in ids):
        raise ValueError("invalid agent ID")
    order = [int(token) - 1 for token in ids]
    if sorted(order) != list(range(n)):
        raise ValueError("route must be a permutation")
    position = [0] * n
    for i, agent in enumerate(order, 1):
        position[agent] = i
        first, last = intervals[agent]
        if not first <= i <= last:
            raise ValueError(f"agent {agent + 1} is outside its position interval")
    if any(position[u] >= position[v] for u, v in preceding):
        raise ValueError("precedence constraint violated")

    cost = 0
    for agent in order:
        _, length, input_price, output_price = agents[agent]
        cost += input_length * input_price + length * output_price
        input_length += length
    if cost > budget:
        raise ValueError(f"token cost {cost} exceeds budget {budget}")

    quality = sum(agent[0] for agent in agents)
    collaboration = sum(gain[u][v] for u, v in zip(order, order[1:]))
    errors = sum(risk[u][v] for u, v in zip(order, order[1:]))
    upper = quality + 100 * (n - 1)
    quality_factor = (quality + collaboration) / upper if upper else 1
    return 100 * quality_factor * math.exp(-cost / budget - 0.002 * errors)


if __name__ == "__main__":
    try:
        print(f"{score(Path(sys.argv[1]).read_text(), sys.stdin.read()):.10f}")
    except ValueError as error:
        sys.exit(str(error))
