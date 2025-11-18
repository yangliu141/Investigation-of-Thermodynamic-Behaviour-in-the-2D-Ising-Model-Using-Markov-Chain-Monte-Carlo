import matplotlib.pyplot as plt
import matplotlib as mpl
import csv
import sys


mpl.rcParams.update({
    "text.usetex": True,              # use LaTeX for all text
    "font.family": "serif",           # default LaTeX serif font
    "font.size": 12,                  # match Overleaf article font
    "axes.labelsize": 12,
    "legend.fontsize": 11,
    "xtick.labelsize": 10,
    "ytick.labelsize": 10,
})


for L in sys.argv[1:]:
    Ts = []
    mean_eps = []
    mean_abs_m = []
    C_v = []
    chi = []
    with open("../Results/" + str(L) + ".csv") as file:
        reader = csv.reader(file)
        header = next(reader)
        for row in reader:
            Ts.append(float(row[0]))
            mean_eps.append(float(row[1]))
            mean_abs_m.append(float(row[2]))
            C_v.append(float(row[3]))
            chi.append(float(row[4]))

    fig, ax1 = plt.subplots()
    ax1.plot(Ts, mean_eps, color='#377eb8', label=r"$\langle \epsilon \rangle$")
    ax1.plot(Ts, mean_abs_m, color='#4daf4a', label=r"$\langle |m| \rangle$")
    ax1.plot(Ts, C_v, color='#e41a1c', label=r"$C_V/N$")
    ax1.set_xlabel("Temperature in $J/K_B$")
    ax1.set_ylabel("Other parameter values")

    ax2 = ax1.twinx()
    ax2.set_ylabel(r"$\chi/N$ value")
    ax2.plot(Ts, chi, color='#984ea3', label=r"$\chi/N$")
    
    lines1, labels1 = ax1.get_legend_handles_labels()
    lines2, labels2 = ax2.get_legend_handles_labels()
    ax1.legend(lines1 + lines2, labels1 + labels2, loc="best")

    plt.title(f"Parameters for different temperatures in an {L}" + r"$\times$" + f"{L} ising matrix")
    plt.savefig(f"../Results/TCL{L}.pdf")
    plt.show()
    plt.close()