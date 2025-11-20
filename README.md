# Investigation of Thermodynamic Behaviour in the 2D Ising Model Using Markov Chain Monte Carlo
---

## Description

This project explores the 2D Ising model using Markov Chain Monte Carlo simulations with the Metropolis algorithm. We first validate our implementation on $2 \times 2$ lattice. Then we approximate the probability distribution for a lattice of size L = 20, investigate phase transitions for different lattices and burn-in behaviour.

The simulations produce a variety of plots, including a comparison between computed and analytical values,  energy per spin against Monte Carlo cycles, histograms of energy per spin and different thermodynamical observables against temperatures for different lattice sizes. 

Our results show that the implementation accurately reproduces analytical results for small systems, captures the expected phase transition near the critical temperature, and converges to equilibrium after roughly $10^4$ MCMC cycles. We also find good agreement with the exact critical temperature $T_\text{C} \approx 2.269\text{J}/k_B$, and observe a parallelisation speedup of nearly 5× using 8 OpenMP threads.

Here you will find instructions on how to clone, install and run neccessary files, a structured overview of the folders and files used, as well as in-depth descriptions on some of the specific elements. 


## Table of Contents
- [Project prerequisites](#project-prerequisites)
- [Installation](#installation)
- [Folder Structure](#folder-structure)
- [Description of Crucial Files](#description-of-crucial-files)
- [Workflow](#workflow)

## Project Prerequisites
Before installation, make sure you have:
- Python 3.10 or higher
- pip 22+
- Git
- Armadillo library
- OpenMP-enabled C++ compiler (We used GNU)

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.uio.no/willism/Investigation-of-Thermodynamic-Behaviour-in-the-2D-Ising-Model-Using-Markov-Chain-Monte-Carlo.git
   cd Investigation-of-Thermodynamic-Behaviour-in-the-2D-Ising-Model-Using-Markov-Chain-Monte-Carlo
   ```

2. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```

3. Run the project (see [workflow](#workflow)):
   
   Running `.py` files:
   ```bash
   python plotting/file_name.py
   -run all python files from the main_files directory
   -phase.py should be run like: python plotting/phase.py args  // where args is any combination of the matrix sizes you want to plot for (and have precomputed csv files for in Results)
   ```

   Running `.cpp` files:
   
   Compiling:
   ```bash
   g++-12 source/*.cpp -o main.bin -Iinclude main.cpp -I/opt/homebrew/include -L/opt/homebrew/lib -std=c++20 -larmadillo -fopenmp
   ```
   Running:
   ```bash
   ./main.bin x opt:Nc opt:T opt:thr opt:L
   - where x is the task, Nc is number of cycles, T is temperature, thr is the number of threads, and the lattice is LxL dimensions.
   - The optional parameters don't affect all tasks (some are hardcoded)
   ```


## Folder Structure

### `Main_Files/`
- **Purpose:** Contains folders `/include`, `/plotting` and `/source`, in addition to a `main.cpp` file which is used to run all experiments.
- **You can add:** Another file containing a main function for running other experiments.
- **Avoid:** Removing the main.cpp from this folder and the three folders, as they are necessary for generating results.

---

### `Main_Files/include`
- **Purpose:** Contains the header files `Ising.h` and `functions.h` used in the simulations. 
- **You can add:** New `.h` files for new classes and extended functionality.
- **Avoid:** Removing files from this folder, as they are necessary for running the other files.

---

### `Main_Files/Plotting/`
- **Purpose:** Contains all `.py` files that are used for plotting results in the file `main.cpp`.
- **You can add:** New `.py` with new plotting functions to create other plots.
- **Avoid:** Deleting files without knowing you no longer need the plots they generate.
---
### `Main_Files/Source/`
- **Purpose:** Folder including the main source files, `Ising.cpp`, implementing all  methods for the Ising model and `functions.cpp` containing supporting function imp implementations.
- **You can add:** New methods in `Ising.cpp` or additional helper functions in `functions.cpp`.
- **Avoid:** Deleting any files as they are essential for generating results.
---
### `Results`
- **Purpose:** Folder including output plots and `.csv` results for longer simulations.
- **You can add:** New results from new files you generate.
- **Avoid:** Deleting files without knowing you no longer need the results.
---
### `README.md`
- **Purpose:** This file provides project context and documentation.
- **You can add:** Setup instructions, usage examples, or contribution guidelines.
- **Avoid:** Leaving it outdated when major changes are made.
---

### `Investigation of Thermodynamic Behaviour in the 2D Ising Model Using Markov Chain Monte Carlo.pdf`
- **Purpose:** The written report based on this repository
- **You can:** Read it for a detailed explanation of the implementation and findings
- **Avoid:** Using the contents of this file without citing it properly
---

## Description of Crucial Files
### Files in `source/`
- `Ising.cpp` Includes main Ising class and logic used to run simulations.
- `functions.cpp`Includes function used for the burn-in simulation.

### Files in `Main_files/`
- `main.cpp`- Main file that runs code from other files and generates results. 
  
### Files in `Plotting/`
- `phase.py`- Performs plotting for the phase transition analysis.
- `Onsager.py`- Performs linear regression to estimate the infinite lattice critical temperature. Doesn't directly create plots.
- `histogram.py`- Generates a histogram of $\langle \epsilon \rangle$ values, for a given temperature.
- `analytical_convergence` - Generates a plot of the difference between simulated observables and analytical calculations per MCMC cycle.
- `burnin` - Generates a plot of the energy per spin at a given Monte Carlo cycle and average energy per spin for samples up to and including the current Monte Carlo cycle as functions of cycles.




## Workflow
### List of tasks:
4) Validation Using $L=2$: This will output thermodynamic observables, as well as a plot showing convergence against analytical results
5) Burn-in: Will find the current state energy per spin at a given Monte Carlo cycle and average energy per spin for samples up to and including the current Monte Carlo cycle as functions of cycles. The plot can be used to investigate burn-in behaviour.
6) Probability Distribution Estimation: Approximates the probability distribution by plotting a normalised histogram of $\langle \epsilon \rangle$ values
7) Parallelisability: Performs parallelisation over various temperatures for 1,2,4 and 8 threads, and gives time taken for each.
8) Phase Transitions: Performs MCMC evolutions over 24 different temperatures in the range [2.2,2.35] and computes thermodynamic observables. Note: this can take a long time. Upwards of an hour for an M1 MacBook.

### Suggested workflow:
1. Compile the project, and run the selected task (x is task number). Automatically plots results.
2. You can plot saved results (csv files) by running python files directly.
3. (Optional) Modify initial conditions in `main.cpp/`.

## Authors
Yang Liu, Lars-Martin Brubæk Gihle & William Schjerve Moe
