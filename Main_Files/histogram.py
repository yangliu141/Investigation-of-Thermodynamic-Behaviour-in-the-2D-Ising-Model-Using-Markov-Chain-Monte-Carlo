import matplotlib.pyplot as plt

with open("../Results/epsilon_vals.csv", "r") as file:
    data = [float(line.strip()) for line in file]

plt.hist(data, bins='auto', density=True, alpha=0.7, color='blue')
plt.title("Histogram of Energy per Spin")
plt.xlabel("Energy per Spin")
plt.ylabel("Probability Density")
plt.grid()
plt.savefig("../Results/epsilon_histogram.pdf")
plt.show()