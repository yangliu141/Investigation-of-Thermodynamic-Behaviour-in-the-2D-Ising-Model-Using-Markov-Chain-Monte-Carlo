#ifndef ISING_H
#define ISING_H

#include <armadillo>

class Ising {
public:
    // Constants
    static constexpr double J = 1.0; // Coupling Constant
    static constexpr double k_b = 1.0; // Boltzmann Constant

    // Variables
    int L; // Lattice length (number of sites per side)
    int N; // Number of spins (L*L)
    double T; // Temperature
    double beta; // Inverse Temperature
    arma::Mat<int> S; // Spin matrix (values -1 or +1)
    double w[5]; // stores exp(-beta * ΔE) for ΔE = {-8J, -4J, 0, 4J, 8J}

    double mean_eps;
    double mean_eps_sq;
    double mean_abs_m;
    double mean_m_sq;

    std::vector<double> energy_per_cycle;
    std::vector<double> energy_avg_per_cycle;

    // Constructor
    Ising(int L_in, double T_in);

    // Initialize the spin matrix (ordered = all +1, unordered = random +/-1)
    void initialize(bool ordered=true);

    // Markov Chain Monte Carlo step
    double Metropolis_step(std::mt19937 &rng);

    // Sum of neighbouring spins
    int sum_neighbours(int i, int j) const;

    // Calculate total energy
    double total_energy() const;

    // Precompute Boltzmann weights
    void precompute_boltzmann();

    // Compute the total magnetization
    double total_magnetization() const;

    // Compute the energy and magnetization per spin
    double energy_per_spin() const;
    double magnetization_per_spin() const;

    // Compute the specific heat and susceptibility per spin
    double specific_heat(double energy_sq_avg, double energy_avg) const;
    double susceptibility(double mag_sq_avg, double mag_avg) const;

    // Run MCMC simulation for n_cycles, returning mean energy and mean abs magnetization
    //arma::vec run_MCMC(int n_cycles, std::mt19937 &rng, double &mean_eps, double &mean_eps_sq, double &mean_abs_m, double &mean_m_sq);
    arma::vec run_MCMC(int n_cycles, std::mt19937 &rng);
};


#endif // ISING_H
