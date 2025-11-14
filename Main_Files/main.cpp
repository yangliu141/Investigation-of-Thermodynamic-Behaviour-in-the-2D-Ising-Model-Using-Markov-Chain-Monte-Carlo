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


    model.run_MCMC(cycles, rng);

    // Update the results thing
    double mean_eps = model.mean_eps;
    double mean_eps_sq = model.mean_eps_sq;
    double mean_abs_m = model.mean_abs_m;
    double mean_m_sq = model.mean_m_sq;

    // Calculate heat capacity and susceptibility
    double C_v = model.specific_heat(model.mean_eps_sq, model.mean_eps);
    double chi = model.susceptibility(model.mean_m_sq, model.mean_abs_m);

    std::cout << "\nResults after " << cycles << " cycles at T = " << T << " for L = " << L << ":\n";
    std::cout << "⟨ε⟩ = " << mean_eps << "\n";
    std::cout << "⟨|m|⟩ = " << mean_abs_m << "\n";
    std::cout << "C_v/N = " << C_v << "\n";
    std::cout << "χ/N = " << chi << "\n";

    // Run the Python script to plot the results
    std::vector<double> epsilon_per_cycle = model.energy_per_cycle;

    // Save energy_per_cycle to a CSV file for Python plotting
    arma::vec energy_vec(epsilon_per_cycle);
    energy_vec.save("../Results/epsilon_vals.csv", arma::csv_ascii);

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