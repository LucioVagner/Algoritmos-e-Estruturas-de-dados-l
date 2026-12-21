import argparse
import csv
import json
import platform
import random
import statistics
from pathlib import Path
from time import perf_counter_ns

from . import ALGORITHMS

SCENARIOS = ("random", "sorted", "reverse", "few_unique")


def build_cases(size, seed):
    rng = random.Random(seed)
    values = [rng.randrange(-size, size) for _ in range(size)]
    return {
        "random": values,
        "sorted": sorted(values),
        "reverse": sorted(values, reverse=True),
        "few_unique": [rng.randrange(8) for _ in range(size)],
    }


def python_sort(values):
    values.sort()
    return values


def measure(algorithm, values, repeats):
    expected = sorted(values)
    times = []
    for _ in range(repeats):
        data = values.copy()
        start = perf_counter_ns()
        result = algorithm(data)
        elapsed = perf_counter_ns() - start
        if result is not data or data != expected:
            raise RuntimeError("Invalid sorting result")
        times.append(elapsed / 1_000_000)
    return statistics.median(times)


def run_benchmark(sizes, repeats, seed, output):
    algorithms = {**ALGORITHMS, "python_sort": python_sort}
    rows = []
    for size in sizes:
        for scenario, values in build_cases(size, seed + size).items():
            for name, algorithm in algorithms.items():
                rows.append({
                    "algorithm": name,
                    "scenario": scenario,
                    "size": size,
                    "median_ms": round(measure(algorithm, values, repeats), 6),
                })

    output = Path(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0].keys())
        writer.writeheader()
        writer.writerows(rows)

    metadata = {
        "python": platform.python_version(),
        "platform": platform.platform(),
        "seed": seed,
        "sizes": list(sizes),
        "repeats": repeats,
        "statistic": "median",
        "unit": "milliseconds",
        "scenarios": list(SCENARIOS),
    }
    output.with_suffix(".json").write_text(
        json.dumps(metadata, indent=2) + "\n", encoding="utf-8"
    )
    return rows


def positive_int(text):
    value = int(text)
    if value < 1:
        raise argparse.ArgumentTypeError("Expected a positive integer")
    return value


def main():
    parser = argparse.ArgumentParser(description="Compare sorting algorithms.")
    parser.add_argument("--sizes", type=positive_int, nargs="+", default=[100, 500, 1000, 2000])
    parser.add_argument("--repeats", type=positive_int, default=5)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--output", default="reports/benchmark.csv")
    args = parser.parse_args()
    rows = run_benchmark(args.sizes, args.repeats, args.seed, args.output)
    print(f"{len(rows)} measurements saved to {args.output}")


if __name__ == "__main__":
    main()
