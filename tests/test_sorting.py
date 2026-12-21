import csv
import random
import tempfile
import unittest
from pathlib import Path

from sorting import ALGORITHMS
from sorting.benchmark import run_benchmark


class Item:
    def __init__(self, value, original_index):
        self.value = value
        self.original_index = original_index

    def __lt__(self, other):
        return self.value < other.value


class SortingTests(unittest.TestCase):
    def test_edge_cases(self):
        cases = [[], [1], [2, 1], [1, 1, 1], [3, -1, 0, -1],
                 list(range(20)), list(range(20, -1, -1))]
        for name, algorithm in ALGORITHMS.items():
            for values in cases:
                with self.subTest(algorithm=name, values=values):
                    data = values.copy()
                    self.assertIs(algorithm(data), data)
                    self.assertEqual(data, sorted(values))

    def test_random_inputs(self):
        rng = random.Random(42)
        for name, algorithm in ALGORITHMS.items():
            for size in (0, 1, 2, 10, 100, 500):
                for _ in range(10):
                    data = [rng.randint(-100, 100) for _ in range(size)]
                    expected = sorted(data)
                    with self.subTest(algorithm=name, size=size):
                        self.assertEqual(algorithm(data), expected)

    def test_stability(self):
        entries = [Item(2, 0), Item(1, 1), Item(2, 2), Item(1, 3)]
        for name in ("bubble", "insertion", "merge"):
            with self.subTest(algorithm=name):
                result = ALGORITHMS[name](entries.copy())
                self.assertEqual([x.original_index for x in result], [1, 3, 0, 2])

    def test_quick_sort_duplicate_values(self):
        data = [4] * 10000
        self.assertIs(ALGORITHMS["quick"](data), data)
        self.assertEqual(data, [4] * 10000)

    def test_benchmark_report(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp) / "benchmark.csv"
            rows = run_benchmark([8, 16], 2, 42, output)
            self.assertEqual(len(rows), 7 * 4 * 2)
            self.assertTrue(output.with_suffix(".json").is_file())
            with output.open() as stream:
                self.assertEqual(len(list(csv.DictReader(stream))), len(rows))


if __name__ == "__main__":
    unittest.main()
