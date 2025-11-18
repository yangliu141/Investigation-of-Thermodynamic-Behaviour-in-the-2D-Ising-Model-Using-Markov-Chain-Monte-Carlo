import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
# read the CSV
df = pd.read_csv("../Results/analytical_convergence.csv")

# analytical constants
A_EPS = -1.99598
A_ABSM = 0.99866
A_HEAT = 0.032084
A_SUCEPT = 0.002005

# compute differences
df["diff_eps"] = np.abs(df["eps"] - A_EPS)
df["diff_abs_m"] = np.abs(df["abs_m"] - A_ABSM)
df["diff_heat"] = np.abs(df["heat"] - A_HEAT)
df["diff_sucept"] = np.abs(df["sucept"] - A_SUCEPT)

# plot them all
plt.figure(figsize=(10,6))
plt.plot(df["cycle"], df["diff_eps"], label="ε difference")
plt.plot(df["cycle"], df["diff_abs_m"], label="|m| difference")
plt.plot(df["cycle"], df["diff_heat"], label="Heat capacity difference")
plt.plot(df["cycle"], df["diff_sucept"], label="Susceptibility difference")

plt.axhline(0, color="black", linewidth=0.8)
plt.xlabel("Cycle")
plt.ylabel("Difference from analytical")
plt.yscale("log")
plt.legend()
plt.tight_layout()
plt.savefig("../Results/analytical_convergence.pdf")
plt.show()
