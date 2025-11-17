import numpy as np
import matplotlib.pyplot as plt
import os
import matplotlib as mpl

mpl.rcParams.update({
    "text.usetex": True,              # use LaTeX for all text
    "font.family": "serif",           # default LaTeX serif font
    "font.size": 12,                  # match Overleaf article font
    "axes.labelsize": 12,
    "legend.fontsize": 11,
    "xtick.labelsize": 10,
    "ytick.labelsize": 10,
})

def plot_energy(file, title, save = False):
    """
    Parameters:
    file: str, filename containing simulation data with columns # cycle  eps_T10_u  mean_eps_T10_u  eps_T10_o  mean_eps_T10_o  eps_T24_u  mean_eps_T24_u  eps_T24_o   mean_eps_T24_o
    title: str, title of the plot
    save: bool, if true the plot is saved as "<filename>.pdf"

    Returns:
    A plot of 
    """
    data = np.loadtxt(file, comments = "#")
    n_MC_cycles = data[:,0]
    eps_T10_u,mean_eps_T10_u = data[:,1], data[:,2]
    eps_T10_o,mean_eps_T10_o = data[:,3], data[:,4]
    eps_T24_u,mean_eps_T24_u = data[:,5], data[:,6]
    eps_T24_o,mean_eps_T24_o = data[:,7], data[:,8]

    plt.plot(n_MC_cycles, eps_T10_u, '-', color='#377eb8', alpha=0.4, linewidth=1.0)
    plt.plot(n_MC_cycles, eps_T10_o, '-', color='#4daf4a', alpha=0.4, linewidth=1.0)
    plt.plot(n_MC_cycles, eps_T24_u, '-', color='#e41a1c', alpha=0.4, linewidth=1.0)
    plt.plot(n_MC_cycles, eps_T24_o, '-', color='#984ea3', alpha=0.4, linewidth=1.0)
    plt.plot(n_MC_cycles, mean_eps_T10_u, '-', linewidth=2.0, color='#377eb8', label='$T=1.0$ $J/k_{B}$, unordered')
    plt.plot(n_MC_cycles, mean_eps_T10_o, '-', linewidth=2.0, color='#4daf4a', label='$T=1.0$ $J/k_{B}$, ordered')
    plt.plot(n_MC_cycles, mean_eps_T24_u, '-', linewidth=2.0, color='#e41a1c', label='$T=2.4$ $J/k_{B}$, unordered')
    plt.plot(n_MC_cycles, mean_eps_T24_o, '-', linewidth=2.0, color='#984ea3', label='$T=2.4$ $J/k_{B}$, ordered')

    plt.xscale('log')
    plt.xlabel("Monte Carlo cycles", fontsize=12)
    plt.ylabel("Energy per spin", fontsize=12)
    if title:
        plt.title(title)
    plt.legend()
    if save:
        base = os.path.splitext(os.path.basename(file))[0]
        pdf_name = f"{base}.pdf"
        plt.savefig(f"{pdf_name}")
    plt.show()


plot_energy("../cycles_vs_energy.txt","Test",True)