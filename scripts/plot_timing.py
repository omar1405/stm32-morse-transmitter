#!/usr/bin/env python3
"""Draw docs/img/timing_omar.png: the LED waveform for the message "OMAR".

The waveform string is the one that tests/test_morse.c checks against the
encoder output ('=' = LED on for one unit, '_' = LED off for one unit).
"""
import pathlib

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[1]
WAVE = "===_===_===___===_===___=_===___=_===_="      # asserted in tests/test_morse.c
LETTERS = [("O", "---"), ("M", "--"), ("A", ".-"), ("R", ".-.")]
UNIT_MS = 500                                         # MORSE_UNIT_MS in main.c
GREEN, RED, INK, INK2, GRID = "#008a17", "#ec4647", "#191919", "#666666", "#e6e6e6"

fig, ax = plt.subplots(figsize=(12, 3.2))
xs, ys = [0], [0]
for i, ch in enumerate(WAVE):
    v = 1 if ch == "=" else 0
    xs += [i, i + 1]
    ys += [v, v]
xs.append(len(WAVE))
ys.append(0)
ax.fill_between(xs, ys, step=None, color=GREEN, alpha=0.18, linewidth=0)
ax.plot(xs, ys, color=GREEN, linewidth=2)

# letter labels centred over each letter's span
pos = 0
for k, (letter, pattern) in enumerate(LETTERS):
    length = sum(1 if s == "." else 3 for s in pattern) + (len(pattern) - 1)
    ax.text(pos + length / 2, 1.28, f"{letter}  {pattern}", ha="center", fontsize=11, color=INK)
    ax.plot([pos, pos + length], [1.15, 1.15], color=INK2, linewidth=1)
    if k < len(LETTERS) - 1:
        ax.text(pos + length + 1.5, -0.32, "3-unit gap", ha="center", fontsize=8, color=INK2)
    pos += length + 3

ax.text(1.5, 0.5, "dash\n3 units", ha="center", va="center", fontsize=8, color=INK2)
ax.text(24.5, 0.5, "dot", ha="center", va="center", fontsize=8, color=INK2)
end = len(WAVE)
ax.annotate("then the red LED (PD14)\nstays on for 3 s", xy=(end, 0), xytext=(end + 1.5, 0.55),
            fontsize=9, color=RED, va="center")
ax.set_xlim(-0.5, end + 9)
ax.set_ylim(-0.5, 1.55)
ax.set_yticks([0, 1])
ax.set_yticklabels(["off", "on"], color=INK2)
ax.set_xticks(range(0, end + 1, 5))
ax.set_xlabel(f"time (units; 1 unit = {UNIT_MS} ms)", color=INK2, fontsize=10)
ax.tick_params(colors=INK2, labelsize=9, length=0)
for s in ("top", "right", "left"):
    ax.spines[s].set_visible(False)
ax.spines["bottom"].set_color(GRID)
ax.set_title('Green LED (PD12) for the message "OMAR"', loc="left", fontsize=11, color=INK)
fig.tight_layout()
out = ROOT / "docs" / "img" / "timing_omar.png"
fig.savefig(out, dpi=150)
print(f"wrote {out}")
