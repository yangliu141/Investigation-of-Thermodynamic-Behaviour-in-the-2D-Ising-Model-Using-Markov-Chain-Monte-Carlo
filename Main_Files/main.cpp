#include "Ising.h"
#include <iostream>

int main() {
    int L = 20;
    double T = 2.4;
    int cycles = 1e5;

    std::random_device rd;
    std::mt19937 rng(rd());

    Ising model(L, T);
    model.initialize(false); // true: ordered initial state

    double mean_eps, mean_abs_m, mean_eps_sq, mean_m_sq;

    // Returns per-spin values
    arma::vec results = model.run_MCMC(cycles, rng, mean_eps, mean_eps_sq, mean_abs_m, mean_m_sq);

    // Calculate heat capacity and susceptibility
    double C_v = model.specific_heat(mean_eps_sq, mean_eps);
    double chi = model.susceptibility(mean_m_sq, mean_abs_m);

    std::cout << "\nResults after " << cycles << " cycles at T = " << T << " for L = " << L << ":\n";
    std::cout << "⟨ε⟩ = " << results(0) << "\n";
    std::cout << "⟨|m|⟩ = " << results(2) << "\n";
    std::cout << "C_v/N = " << C_v << "\n";
    std::cout << "χ/N = " << chi << "\n";

    // Run the Python script to plot the results
    std::cout << "Running Python script histogram.py...\n";
    int ret = system("python ./plotting/histogram.py");
    if (ret != 0) {
        std::cerr << "Python script failed to run.\n";
    } else {
        std::cout << "Python script finished.\n";
    }
}

// Compile with:  g++ source/ising.cpp -Iinclude main.cpp -o main.bin -larmadillo
    //when the project is complete, hopefully: g++ source/*.cpp -Iinclude main.cpp -o main.bin -larmadillo