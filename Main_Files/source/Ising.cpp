#include "Ising.h"
#include <armadillo>
#include <iostream>
#include <cmath>
#include <random>
#include <iomanip>

Ising::Ising(int L_in, double T_in) {

    L = L_in;
    N = L_in * L_in;
    T = T_in;
    beta = 1.0 / (k_b * T_in);

    // Initialize all spins to +1 (ordered state)
    S = arma::ones<arma::Mat<int>>(L, L);

    // Precompute the Boltzmann acceptance probabilities
    precompute_boltzmann();
}

void Ising::initialize(bool ordered) {
    if (ordered) {
        S.fill(1);
    } else {
        // Randomize spins uniformly in {-1, +1}
        arma::Mat<int> r = arma::randi<arma::Mat<int>>(L, L, arma::distr_param(0, 1));
        S = 2 * r - 1;
    }
}

// Metropolis update for a single attempted spin flip
double Ising::Metropolis_step(std::mt19937 &rng) {

    std::uniform_int_distribution<int> site(0, L - 1);
    std::uniform_real_distribution<double> uni(0.0, 1.0);

    int i = site(rng);
    int j = site(rng);
    int s = S(i, j);

    int sum_nb = sum_neighbours(i, j);
    double delta_E = 2.0 * J * s * sum_nb;

    // Boltzmann probability
    int idx = static_cast<int>(delta_E / (4.0 * J)) + 2; // maps {-8,-4,0,4,8}J to {0,...,4}

    // Accept move according to Boltzmann probability
    if (delta_E <= 0.0 || uni(rng) < w[idx]) {
        S(i, j) = -s;  // Flip spin
        return delta_E;
    }

    return 0.0; // No change in energy if rejected
}

// Helper to sum neighbouring spins (periodic boundaries)
int Ising::sum_neighbours(int i, int j) const {
    int up = S((i - 1 + L) % L, j);
    int down = S((i + 1) % L, j);
    int left = S(i, (j - 1 + L) % L);
    int right = S(i, (j + 1) % L);
    return up + down + left + right;
}

// Total energy of the lattice
double Ising::total_energy() const {
    double energy = 0.0;
    for (int i = 0; i < L; ++i) {
        for (int j = 0; j < L; ++j) {
            int ip = (i + 1) % L;
            int jp = (j + 1) % L;
            energy += -J * S(i, j) * (S(ip, j) + S(i, jp));
        }
    }
    return energy;
}

// Precompute Boltzmann weights
void Ising::precompute_boltzmann() {
    int dE_values[5] = {-8, -4, 0, 4, 8};
    for (int i = 0; i < 5; ++i) {
        w[i] = std::exp(-beta * J * dE_values[i]);
    }
}

// Compute the total magnetization
double Ising::total_magnetization() const {
    return arma::accu(S);
}

// Compute the energy and magnetization per spin
double Ising::energy_per_spin() const {
    return total_energy() / static_cast<double>(N);
}
double Ising::magnetization_per_spin() const {
    return total_magnetization() / static_cast<double>(N);
}

// Compute the specific heat and susceptibility per spin  
double Ising::specific_heat(double energy_sq_avg, double energy_avg) const {
    return (energy_sq_avg - energy_avg * energy_avg) * beta / T * static_cast<double>(N); // wrong formula? underestimateas by 1/Kb
}

double Ising::susceptibility(double mag_sq_avg, double abs_mag_avg) const {
    return (mag_sq_avg - abs_mag_avg * abs_mag_avg) * beta * static_cast<double>(N);
}

// Run MCMC simulation for n_cycles, returning mean energy and mean abs magnetization
void Ising::run_MCMC(int n_cycles, std::mt19937 &rng, bool burnin) {
    // Here we update the mean_eps and mean_abs_m directly
    // Returns per-spin values
    int burn_num = std::min(n_cycles/5, 20000);
    double E = total_energy();
    double M = total_magnetization();

    // Initialize member variables to zero before accumulating
    mean_eps = 0.0;
    mean_eps_sq = 0.0;
    mean_abs_m = 0.0;
    mean_m_sq = 0.0;

    // Clear the energy vectors for problems 5 and 6
    energy_per_cycle.clear();
    energy_avg_per_cycle.clear();

    double sum_eps = 0.0;
    double sum_eps_sq = 0.0;
    double sum_abs_m = 0.0;
    double sum_m_sq = 0.0;
    int samples = 0; // counts cycles after burn-in



    std::ofstream csv("../Results/analytical_convergence.csv");
    csv << "cycle,eps,heat,abs_m,sucept\n";



    for (int c = 0; c < n_cycles; ++c) {
        
        /// Progress bar every 1% (or adjust frequency)
        if (c % (n_cycles / 100) == 0) {
            double progress = 100.0 * c / n_cycles;
            int barWidth = 50; // length of the bar in characters
            int pos = static_cast<int>(barWidth * progress / 100.0);

            // Save current formatting state so we don't permanently change cout's precision/flags
            std::ios_base::fmtflags oldFlags = std::cout.flags();
            std::streamsize oldPrec = std::cout.precision();

            std::cout << "\r["; // carriage return overwrites line
            for (int i = 0; i < barWidth; ++i) {
                if (i < pos) std::cout << "=";
                else if (i == pos) std::cout << ">";
                else std::cout << " ";
            }
            std::cout << "] " << std::fixed << std::setprecision(1)
                      << progress << " %" << std::flush;

            // Restore previous formatting state
            std::cout.flags(oldFlags);
            std::cout.precision(oldPrec);
        }

        // One MC cycle: N attempted spin flips
        for (int n = 0; n < N; ++n) {
            double dE = Metropolis_step(rng);
            E += dE; // Update total energy
        }

        M = total_magnetization(); // Update total magnetization
        // Accumulate per-spin averages
        if ((burnin) && (c < burn_num)){
            continue;
        }

        // instantaneous per-spin values
        double eps  = E / N;
        double abs_m = std::abs(M) / N;
        double eps_sq = eps * eps;
        double m_sq = (M * M) / (N * N);

        // update sums
        samples++;
        sum_eps += eps;
        sum_eps_sq += eps_sq;
        sum_abs_m += abs_m;
        sum_m_sq += m_sq;

        // running averages
        double running_mean_eps = sum_eps / samples;
        
        // Store energy per cycle for problems 5 and 6
        energy_per_cycle.push_back(eps);          // instantaneous energy
        energy_avg_per_cycle.push_back(running_mean_eps);  // running average
        double running_mean_eps_sq = sum_eps_sq / samples;
        double running_mean_abs_m = sum_abs_m / samples;
        double running_mean_m_sq = sum_m_sq / samples;

        double cv  = Ising::specific_heat(running_mean_eps_sq, running_mean_eps);
        double chi = Ising::susceptibility(running_mean_m_sq, running_mean_abs_m);

        // Also export the mean values for later analysis (export to csv)
        csv << c << ","
            << running_mean_eps << ","
            << cv << ","
            << running_mean_abs_m << ","
            << chi << "\n";
    }
    csv.close();

    // Assign the final running averages to the member variables
    mean_eps = sum_eps / samples;
    mean_eps_sq = sum_eps_sq / samples;
    mean_abs_m = sum_abs_m / samples;
    mean_m_sq = sum_m_sq / samples;
}