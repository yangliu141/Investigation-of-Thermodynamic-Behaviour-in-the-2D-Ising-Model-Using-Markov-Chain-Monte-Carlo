import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Read the CSV
df = pd.read_csv("../Results/analytical_convergence.csv")

# Analytical constants
A_EPS = -1.99598
A_ABSM = 0.99866
A_HEAT = 0.032084
A_SUCEPT = 0.002005

# Compute differences
df["diff_eps"] = np.abs(df["eps"] - A_EPS)
df["diff_abs_m"] = np.abs(df["abs_m"] - A_ABSM)
df["diff_heat"] = np.abs(df["heat"] - A_HEAT)
df["diff_sucept"] = np.abs(df["sucept"] - A_SUCEPT)

# Plot formatting
plt.rcParams.update({
    "font.family": "serif",
    "font.size": 14,
    "axes.labelsize": 14,
    "legend.fontsize": 14,
    "xtick.labelsize": 14,
    "ytick.labelsize": 14,
})

# Figure size
COLUMNWIDTH_PT = 246.0  # LaTeX \columnwidth
INCHES_PER_PT = 1 / 72.27
FIG_WIDTH = COLUMNWIDTH_PT * INCHES_PER_PT * 1.75
FIG_HEIGHT = FIG_WIDTH * 0.7  # adjust aspect ratio

fig, ax = plt.subplots(figsize=(FIG_WIDTH, FIG_HEIGHT))

# Plot differences
ax.plot(df["cycle"], df["diff_eps"], label=r"$ \Delta \langle \epsilon \rangle$ [$J$]", linewidth=1.5)
ax.plot(df["cycle"], df["diff_abs_m"], label=r"$ \Delta \langle |m| \rangle$ [1]", linewidth=1.5)
ax.plot(df["cycle"], df["diff_heat"], label=r" $\Delta C_V/N$ [$k_B$]", linewidth=1.5)
ax.plot(df["cycle"], df["diff_sucept"], label=r"$\Delta \chi/N$ [$J^{-1}$]", linewidth=1.5)

# Zero line
ax.axhline(0, color="black", linewidth=0.8, linestyle="--")

# Labels, scales
ax.set_xlabel("Cycle")
ax.set_ylabel("Difference from analytical")
ax.set_yscale("log")
ax.set_ylim(1e-8, 1e2)
ax.legend()
plt.tight_layout()

# Save plot
outfile = "../Results/analytical_convergence.pdf"
plt.savefig(outfile)
plt.show()
