import argparse
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

from .benchmark import SCENARIOS


def plot_report(source, output):
    with Path(source).open(newline="", encoding="utf-8") as stream:
        rows = list(csv.DictReader(stream))
    labels = {
        "bubble": "Bubble",
        "selection": "Selection",
        "insertion": "Insertion",
        "merge": "Merge",
        "quick": "Quick (3-way)",
        "heap": "Heap",
        "python_sort": "Python list.sort",
    }
    colors = ["#b04439", "#d18430", "#8f6bbe", "#237c80", "#3f78ad", "#58a05c", "#6c727a"]
    fig, axes = plt.subplots(2, 2, figsize=(11, 7.5), sharex=True, sharey=True)
    titles = {"random": "Random", "sorted": "Already sorted",
              "reverse": "Reverse order", "few_unique": "Few unique values"}
    for ax, scenario in zip(axes.flat, SCENARIOS):
        for (name, label), color in zip(labels.items(), colors):
            data = sorted(
                (int(row["size"]), float(row["median_ms"]))
                for row in rows if row["scenario"] == scenario and row["algorithm"] == name
            )
            if data:
                x, y = zip(*data)
                ax.plot(x, y, label=label, color=color, marker="o",
                        linestyle="--" if name == "python_sort" else "-", linewidth=1.8)
        ax.set_title(titles[scenario], loc="left", fontweight="bold")
        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.grid(True, which="major", alpha=.22)
        ax.spines[["top", "right"]].set_visible(False)
    fig.suptitle("Sorting algorithms | median runtime", fontsize=17, fontweight="bold")
    fig.supxlabel("Number of elements (log scale)", y=0.105)
    fig.supylabel("Time (ms, log scale)")
    handles, legend_labels = axes[0, 0].get_legend_handles_labels()
    fig.legend(handles, legend_labels, loc="lower center", bbox_to_anchor=(0.5, 0.015), ncol=4, frameon=False)
    fig.tight_layout(rect=(0.03, 0.16, 1, 0.95))
    output = Path(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(output, dpi=130, bbox_inches="tight")
    plt.close(fig)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", default="reports/benchmark.csv")
    parser.add_argument("--output", default="reports/benchmark.png")
    args = parser.parse_args()
    plot_report(args.input, args.output)


if __name__ == "__main__":
    main()
