import numpy as np
import matplotlib.pyplot as plt
import sys
import os

# Get command line arguments
try:
    temperature = sys.argv[1]
except IndexError:
    raise ValueError("Temperature argument missing. Please provide temperature as a command line argument.")

try:
    cycles = int(sys.argv[2])
except IndexError:
    raise ValueError("Cycles argument missing. Please provide number of cycles as a command line argument.")

temperature = float(sys.argv[1])
filename = f"../Results/epsilon_vals_{temperature:.2f}.csv"

# Load data
with open(filename, "r") as file:
    data = np.array([float(line.strip()) for line in file])

# Plot settings
plt.rcParams.update({
    "font.family": "serif",
    "font.size": 14,
    "axes.labelsize": 14,
    "legend.fontsize": 14,
    "xtick.labelsize": 14,
    "ytick.labelsize": 14,
})

COLUMNWIDTH_PT = 246.0           # LaTeX \columnwidth
INCHES_PER_PT = 1/72.27
FIG_WIDTH = COLUMNWIDTH_PT * INCHES_PER_PT * 1.75
FIG_HEIGHT = FIG_WIDTH * 1.0      # adjust aspect ratio

fig, ax = plt.subplots(figsize=(FIG_WIDTH, FIG_HEIGHT))

# Histogram
ax.hist(data, bins='auto', density=True, alpha=0.7, color='#377eb8', edgecolor='black')

# Labels and title
ax.set_xlabel("Energy per Spin ε")
ax.set_ylabel("Probability Density")
ax.set_title(f"Histogram of Energy per Spin at T={temperature}")

# Grid


# Text box with temperature and cycles
text = f"T = {temperature}\nCycles = {cycles}"
ax.text(
    0.02, 0.98, text,
    transform=ax.transAxes,
    va="top", ha="left",
    bbox=dict(facecolor="white", edgecolor="black", alpha=0.7)
)

# Save figure
outname = f"../Results/epsilon_histogram_{temperature}.pdf"
plt.savefig(outname)
plt.show()

# Variance
variance = np.var(data)
print(f"Variance of energy per spin: {variance}")
