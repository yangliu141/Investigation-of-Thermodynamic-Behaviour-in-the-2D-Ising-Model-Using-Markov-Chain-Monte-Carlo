import numpy as np
import matplotlib.pyplot as plt
import os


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

    #Create plot
    plt.rcParams.update({
            "font.family": "serif",    # match LaTeX document
            "font.size": 12,           # document font size
            "axes.labelsize": 12,
            "legend.fontsize": 12,
            "xtick.labelsize": 12,
            "ytick.labelsize": 12,
        })

    COLUMNWIDTH_PT = 246.0           # LaTeX \columnwidth
    INCHES_PER_PT = 1/72.27
    FIG_WIDTH = COLUMNWIDTH_PT * INCHES_PER_PT * 1.75
    FIG_HEIGHT = FIG_WIDTH * 1.0    # adjust aspect ratio
    STANDARD_LINEWIDTH = 1.5

    fig, ax = plt.subplots(figsize=(FIG_WIDTH, FIG_HEIGHT))

    ax.plot(n_MC_cycles, eps_T10_u, '-', color='#377eb8', alpha=0.4, linewidth=1.0)
    ax.plot(n_MC_cycles, eps_T10_o, '-', color='#4daf4a', alpha=0.4, linewidth=1.0)
    ax.plot(n_MC_cycles, eps_T24_u, '-', color='#e41a1c', alpha=0.4, linewidth=1.0)
    ax.plot(n_MC_cycles, eps_T24_o, '-', color='#984ea3', alpha=0.4, linewidth=1.0)
    ax.plot(n_MC_cycles, mean_eps_T10_u, '-', linewidth=2.0, color='#377eb8', label='$T=1.0$ [$J/k_{B}$], unordered')
    ax.plot(n_MC_cycles, mean_eps_T10_o, '-', linewidth=2.0, color='#4daf4a', label='$T=1.0$ [$J/k_{B}$], ordered')
    ax.plot(n_MC_cycles, mean_eps_T24_u, '-', linewidth=2.0, color='#e41a1c', label='$T=2.4$ [$J/k_{B}$], unordered')
    ax.plot(n_MC_cycles, mean_eps_T24_o, '-', linewidth=2.0, color='#984ea3', label='$T=2.4$ [$J/k_{B}$], ordered')

    ax.set_xscale('log')
    ax.set_xlabel("Monte Carlo cycles", fontsize=12)
    ax.set_ylabel(r"Energy per spin $\epsilon$ [$J$]", fontsize=12)
    if title:
        ax.set_title(title)
    ax.legend()
    if save:
        base = os.path.splitext(os.path.basename(file))[0]
        pdf_name = f"../Results/{base}.pdf"
        plt.savefig(f"{pdf_name}")
    plt.show()


plot_energy("../Results/cycles_vs_energy.txt",None,True)