# Genius Title - Make changes to this file as we go, same template as last project
---

## Description (FROM PREVIOUS PROJECT)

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
- Ability to run `.cpp` files
- Armadillo library

## Installation (FROM PREVIOUS PROJECT)

1. Clone the repository:
   ```bash
   git clone https://github.uio.no/willism/Simulating-Particles-in-a-Penning-Trap.git
   cd Simulating-Particles-in-a-Penning-Trap
   ```

2. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```

3. Run the project (see [workflow](#workflow)):
   
   Running `.py` files:
   ```bash
   python file_name.py
   ```

   Running `.cpp` files:
   Compiling:
   ```bash
   g++ Classes/Particle.cpp Classes/PenningTrap.cpp Main_Functions/CHOSEN_MAIN_FILE.cpp -o main.bin -O2 -larmadillo -framework Accelerate
   ```
   Running:
   ```bash
   ./main.bin
   ```


## Folder Structure (FROM PREVIOUS PROJECT)

### `Main_Files/`
- **Purpose:** Contains folders /include, /plotting and /source, in addition to a main.cpp file which is used to run all experiments.
- **You can add:** 
- **Avoid:** Removing the main.cpp from this folder and the three folders, as they are necessary for generating results.

---

### `Main_Files/include`
- **Purpose:** Contains header files (`Ising.h` and `functions.h`) used by the simulation 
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

### `README.md`
- **Purpose:** This file provides project context and documentation.
- **You can add:** Setup instructions, usage examples, or contribution guidelines.
- **Avoid:** Leaving it outdated when major changes are made.
---

### `Simulating Ion Movements in a Penning Trap Using 4th Order Runge Kutta.pdf`
- **Purpose:** The written report based on this repository
- **You can:** Read it for a detailed explanation of the implementation and findings
- **Avoid:** Using the contents of this file without citing it properly
---

## Description of Crucial Files (FROM PREVIOUS PROJECT)
### Files in `Classes/`
- `Classes.h`- Header file containing the classes `Particle` and `PenningTrap` and their method declarations.
- `Particle.cpp`- Implementation of the `Particle`-class.
- `PenningTrap.cpp`- Implementation of the `PenningTrap` class, including methods for initialising the trap, adding particles, calculating fields, and evolving in time.

### Files in `Main Functions/`
- `Frequency_analysis.cpp` - File for running experiments with varying frequency and amplitude for a time-dependent potential. Optional: Coulomb interactions can be toggled on/off when calling the function `frequency_experiment`.
- `Verification.cpp` - File for verifying code with motions in the xy-plane, z-direction and phase space. Optional: Coulomb interactions can be toggled on/off when calling the function...
- `Comparison.cpp` - File for comparing numerical and analytical solutions, using the relative error. To run this file, use: `./main.bin time_steps output_filename method`, where `method` is either `euler` og `rk4`.
  
### Files in `Plotting/`
- `frequency_analysis_plot.py` - File for plotting results generated by `Frequency_analysis.cpp`. Generates a plot of the fraction of particles inside the frap as a function of the applied $\omega_V$ to the potential.
- `verification_plot.py` - File for plotting results generated by `Verification.cpp`. Generates three different plots for motion, in the xy-plane, z-direction and phase-space.



## Workflow (FROM PREVIOUS PROJECT)
1. Run files in `Plotting/` to generate plots from pre-computed results.
2. (Optional) Modify initial conditions in `Main_Functions/`.
3. Recompile and run the chosen `.cpp` file to generate new results.
4. Use plotting scripts in `Plotting.cpp` to visualise the updated data.

## Authors
Yang Liu, Lars-Martin Brubæk Gihle & William Schjerve Moe
