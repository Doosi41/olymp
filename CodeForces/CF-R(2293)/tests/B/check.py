import sys
from functools import reduce
from operator import xor
from pathlib import Path


def check(input_file, output):
    data = iter(map(int, Path(input_file).read_text().split()))
    for _ in range(next(data)):
        n, k = next(data), next(data)
        verdict = next(output).upper()
        if verdict == "NO":
            if k <= n + 1:
                return False
            continue
        if verdict != "YES":
            return False
        length = int(next(output))
        if not k <= length <= 100:
            return False
        chain = [int(next(output)) for _ in range(length)]
        if any(x <= 0 or x >= 1 << 61 for x in chain):
            return False
        if any(y <= x or y % x for x, y in zip(chain, chain[1:])):
            return False
        if reduce(xor, chain) != 1 << n:
            return False
    return next(output, None) is None


if __name__ == "__main__":
    try:
        valid = check(sys.argv[1], iter(sys.stdin.read().split()))
    except (StopIteration, ValueError):
        valid = False
    sys.exit(0 if valid else 1)
