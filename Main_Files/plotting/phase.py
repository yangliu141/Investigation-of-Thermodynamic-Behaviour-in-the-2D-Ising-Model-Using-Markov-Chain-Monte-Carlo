import matplotlib.pyplot as plt
import csv
import sys
import os

# Function to plot parameters for a given lattice size
def plot_TCL(L):
    Ts = []
    mean_eps = []
    mean_abs_m = []
    C_v = []
    chi = []

    # Read CSV
    with open(f"../Results/{L}.csv") as file:
        reader = csv.reader(file)
        header = next(reader)
        for row in reader:
            Ts.append(float(row[0]))
            mean_eps.append(float(row[1]))
            mean_abs_m.append(float(row[2]))
            C_v.append(float(row[3]))
            chi.append(float(row[4]))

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
    COLUMNWIDTH_PT = 246.0 # LaTeX \columnwidth
    INCHES_PER_PT = 1 / 72.27
    FIG_WIDTH = COLUMNWIDTH_PT * INCHES_PER_PT * 1.75 
    FIG_HEIGHT = FIG_WIDTH * 0.8 # adjust aspect ratio

    fig, ax1 = plt.subplots(figsize=(FIG_WIDTH, FIG_HEIGHT))

    # Plot main y-axis
    ax1.plot(Ts, mean_eps, color='#377eb8', linewidth=1.8, label=r"$\langle \epsilon \rangle$")
    ax1.plot(Ts, mean_abs_m, color='#4daf4a', linewidth=1.8, label=r"$\langle |m| \rangle$")
    ax1.plot(Ts, C_v, color='#e41a1c', linewidth=1.8, label=r"$C_V/N$")
    ax1.set_xlabel("Temperature ($J/k_B$)")
    ax1.set_ylabel("Energy ($J$), Magnetization, Heat capacity ($K_B$)")

    # Twin y-axis for susceptibility
    ax2 = ax1.twinx()
    ax2.plot(Ts, chi, color='#984ea3', linewidth=1.8, label=r"$\chi/N$")
    ax2.set_ylabel("Susceptibility ($1/J$)")

    # Combined legend
    lines1, labels1 = ax1.get_legend_handles_labels()
    lines2, labels2 = ax2.get_legend_handles_labels()
    ax1.legend(lines1 + lines2, labels1 + labels2, loc="lower right")

    plt.tight_layout()

    # Save figure
    outfile = f"../Results/TCL{L}.pdf"
    plt.savefig(outfile)
    plt.show()
    plt.close()


# Run for all lattice sizes passed as command line arguments
for L in sys.argv[1:]:
    plot_TCL(L)
