#include <armadillo>
#include <random>
#include <numeric>
#include "Classes.h"

// Define the shared random number generator
std::mt19937 IsingModel::gen(std::random_device{}());


IsingModel::IsingModel(double T_init, double L_init, const arma::mat& state_init){
    
    T = T_init;
    L = L_init;
    spin_state = state_init;
    beta = 1.0/(k_B*T);

    distU = std::uniform_real_distribution<double>(0.0, 1.0);
    distL = std::uniform_int_distribution<int>(0, L_init - 1);

    compute_exp_vals();
}

void IsingModel::compute_exp_vals(){
    std::vector<int> dE_list = {-8,-4,0,4,8};
    for (int dE: dE_list){
        exp_dE[dE] = std::exp(-beta* dE);
    }
}
double IsingModel::Energy(const arma::mat& state){
    double E = 0.0;
    for (int i =0; i<L; i++){
        for (int j = 0; j<L; j++){
            int right = (j+1)%L;
            int down = (i+1)%L;
            E += J * state(i,j)*(state(down,j) + state(i, right));
        }
    }
    return E;
}

double IsingModel::deltaE(int i, int j){
    int north = (i - 1 + L) % L;
    int south = (i + 1)%L;
    int west = (j - 1 + L) % L;
    int east = (j + 1) % L;

    double s = spin_state(i,j);
    double neighbour_sum = spin_state(north,j) + spin_state(south, j) + spin_state(i, west) + spin_state(i, east);

    return -2.0 * J * s * neighbour_sum;
}
double IsingModel::Magnetisation(const arma::mat& state){
    double M = 0;
    for (int i = 0; i<L; i++){
        for (int j = 0; j<L; j++){
            M += state(i,j);
        }
    }
    return M;
}


arma::vec IsingModel::MCMC(int cycles){
    double N = L*L;

    std::vector<double> eps_vals;
    std::vector<double> m_abs_vals;
    std::vector<double> m_signed_vals;
    std::vector<double> eps2_vals;
    std::vector<double> m2_vals;

    for (int cycle = 0; cycle <cycles; cycle++){
        for (int n = 0; n < N; n++){
            int i = distL(gen);
            int j = distL(gen);

            double dE = deltaE(i,j);

            double r = distU(gen);
            if (r< exp_dE[dE]){
                spin_state(i,j) *= -1;
            }   
        }

        double E = Energy(spin_state);
        double M = Magnetisation(spin_state);

        energy_per_cycle.push_back(E / N); // energy per spin

        // compute running average
        double running_avg = std::accumulate(energy_per_cycle.begin(),
                                     energy_per_cycle.end(), 0.0)
                     / energy_per_cycle.size();

        energy_avg_per_cycle.push_back(running_avg);



        eps_vals.push_back(E/N);
        m_signed_vals.push_back(M / N); 
        m_abs_vals.push_back(std::abs(M) / N);  
        eps2_vals.push_back(E*E/(N*N));
        m2_vals.push_back(M*M/(N*N));
    }

    
    double eps_expect = std::accumulate(eps_vals.begin(), eps_vals.end(),0.0)/cycles;
    double eps2_expect = std::accumulate(eps2_vals.begin(), eps2_vals.end(),0.0)/cycles;
    double m_expect = std::accumulate(m_abs_vals.begin(), m_abs_vals.end(),0.0)/cycles;
    double mags_signed  = std::accumulate(m_signed_vals.begin(), m_signed_vals.end(), 0.0) / cycles;
    double m2_expect = std::accumulate(m2_vals.begin(), m2_vals.end(),0.0)/cycles;

    double heat_cap = N/(k_B*T*T)*(eps2_expect - eps_expect*eps_expect);
    double suscep= N/(k_B*T)*(m2_expect - mags_signed*mags_signed);

    return arma::vec {eps_expect, m_expect, heat_cap, suscep};
}

