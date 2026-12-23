import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent
CSV = ROOT / "course-experiments-50games.csv"


def load():
    matchups = []
    pruning = []
    summary = {}
    with CSV.open(newline="") as handle:
        for row in csv.reader(handle):
            if not row or row[0].startswith("position,") or row[0].startswith("move_budget_ms,"):
                continue
            if row[0] in {"level_a", "position", "move_budget_ms"}:
                continue
            if len(row) == 8 and row[0] in {"easy", "greedy", "medium", "hard"}:
                matchups.append({
                    "a": row[0], "b": row[1], "games": int(row[2]),
                    "wins_a": int(row[3]), "wins_b": int(row[4]),
                    "draws": int(row[5]), "avg_turns": float(row[6]),
                    "illegal": int(row[7]),
                })
            elif len(row) == 5 and row[0].isdigit():
                pruning.append({
                    "position": int(row[0]), "minimax": int(row[1]),
                    "alphabeta": int(row[2]), "pruning": float(row[3]),
                    "depth": int(row[4]),
                })
            elif len(row) == 4 and row[0].isdigit():
                summary = {
                    "budget": int(row[0]), "positions": int(row[1]),
                    "avg_pruning": float(row[2]), "avg_depth": float(row[3]),
                }
    return matchups, pruning, summary


def win_rate_chart(matchups):
    labels = [f"{m['a']} vs {m['b']}" for m in matchups]
    a_rates = [100.0 * m["wins_a"] / m["games"] for m in matchups]
    b_rates = [100.0 * m["wins_b"] / m["games"] for m in matchups]
    x = list(range(len(matchups)))
    width = 0.36

    fig, ax = plt.subplots(figsize=(10, 4.8))
    ax.bar([i - width / 2 for i in x], a_rates, width, label="first named", color="#006762")
    ax.bar([i + width / 2 for i in x], b_rates, width, label="second named", color="#ab3428")
    for i, m in enumerate(matchups):
        ax.text(i - width / 2, a_rates[i] + 1.5, f"{m['wins_a']}/{m['games']}", ha="center", fontsize=8)
        ax.text(i + width / 2, b_rates[i] + 1.5, f"{m['wins_b']}/{m['games']}", ha="center", fontsize=8)
    ax.axhline(90, color="#6b7280", linestyle="--", linewidth=1, label="90% target (Hard vs Random)")
    ax.axhline(70, color="#d97706", linestyle="--", linewidth=1, label="70% target (Hard vs Greedy)")
    ax.set_xticks(x, labels, rotation=20, ha="right")
    ax.set_ylabel("Win rate (%)")
    ax.set_ylim(0, 112)
    ax.set_title("50-game win rates per pairing (sides alternating, 2000 ms/move)")
    ax.grid(axis="y", alpha=0.25)
    ax.legend(fontsize=8, loc="upper center", bbox_to_anchor=(0.5, -0.30), ncol=2)
    fig.tight_layout()
    fig.savefig(ROOT / "win-rates.png", dpi=150)
    plt.close(fig)


def pruning_chart(pruning, summary):
    positions = [p["position"] for p in pruning]
    minimax = [p["minimax"] for p in pruning]
    alphabeta = [p["alphabeta"] for p in pruning]
    x = list(range(len(positions)))
    width = 0.38

    fig, ax = plt.subplots(figsize=(10, 4.6))
    ax.bar([i - width / 2 for i in x], minimax, width, label="Minimax (no alpha-beta)", color="#ab3428")
    ax.bar([i + width / 2 for i in x], alphabeta, width, label="Alpha-beta", color="#006762")
    ax.set_xticks(x, positions)
    ax.set_xlabel("Position")
    ax.set_ylabel("Nodes searched at depth 3")
    ax.set_title(f"Alpha-beta pruning on 20 positions (average savings {summary['avg_pruning']:.2f}%)")
    ax.grid(axis="y", alpha=0.25)
    ax.legend()
    fig.tight_layout()
    fig.savefig(ROOT / "pruning-nodes.png", dpi=150)
    plt.close(fig)


def depth_chart(summary):
    fig, ax = plt.subplots(figsize=(6, 2.6))
    bars = ax.barh(["Hard"], [summary["avg_depth"]], color="#006762", height=0.45)
    ax.bar_label(bars, fmt="%.2f", padding=6)
    ax.set_xlim(0, max(6.0, summary["avg_depth"] + 1))
    ax.set_xlabel("Completed iterative-deepening depth")
    ax.set_title(f"Average Hard depth within {summary['budget']} ms/move ({summary['positions']} positions)")
    ax.grid(axis="x", alpha=0.25)
    fig.tight_layout()
    fig.savefig(ROOT / "hard-depth.png", dpi=150)
    plt.close(fig)


def main():
    matchups, pruning, summary = load()
    assert len(matchups) == 6 and len(pruning) >= 20 and summary, "incomplete CSV"
    win_rate_chart(matchups)
    pruning_chart(pruning, summary)
    depth_chart(summary)
    for m in matchups:
        print(f"{m['a']:6s} vs {m['b']:6s}: {m['wins_a']:2d}-{m['wins_b']:2d}-{m['draws']} "
              f"avg_turns={m['avg_turns']:.2f} illegal={m['illegal']}")
    print(f"pruning: {summary['avg_pruning']:.4f}% avg_depth: {summary['avg_depth']:.2f}")


if __name__ == "__main__":
    main()
