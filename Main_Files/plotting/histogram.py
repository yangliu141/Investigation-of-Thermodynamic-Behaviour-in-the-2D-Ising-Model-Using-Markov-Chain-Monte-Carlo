import matplotlib.pyplot as plt
import sys

# Get temperature argument if provided
temperature = None
try:
    temperature = sys.argv[1]
except:
    raise ValueError("Temperature argument missing. Please provide temperature as a command line argument.")

try:
    cycles = int(sys.argv[2])
except:
    raise ValueError("Cycles argument missing. Please provide number of cycles as a command line argument.")

filename = f"../Results/epsilon_vals_{temperature}.csv"

with open(filename, "r") as file:
    data = [float(line.strip()) for line in file]

plt.hist(data, bins='auto', density=True, alpha=0.7, color='blue')
plt.title("Histogram of Energy per Spin")
plt.xlabel("Energy per Spin")
plt.ylabel("Probability Density")
plt.grid()

text = f"T = {temperature}\nCycles = {cycles}"

plt.text(
    0.02, 0.98, text,
    transform=plt.gca().transAxes,
    va="top", ha="left",
    bbox=dict(facecolor="white", edgecolor="black", alpha=0.7)
)

plt.savefig(f"../Results/epsilon_histogram_{temperature}.pdf")
plt.show()

# Also print the variance of the energy per spin
import numpy as np
variance = np.var(data)
print(f"Variance of energy per spin: {variance}")