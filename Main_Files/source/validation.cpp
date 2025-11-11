#include "Classes.h"
#include <armadillo>

int main(){
    double L = 2.0;
    double T = 1.0;
    arma::mat state =  2 * arma::randi<arma::mat>(L, L, arma::distr_param(0, 1)) - 1;

    IsingModel model(T,L,state);

    arma::vec values = model.MCMC(10000);
    std::cout << "⟨ε⟩ = " << values(0) << std::endl;
    std::cout << "⟨|m|⟩ = " << values(1) << std::endl;
    std::cout << "Cv/N = " << values(2) << std::endl;
    std::cout << "x/N = " << values(3) << std::endl;
    /*
    std::ofstream outfile("energy_vs_cycles.txt");
    for (size_t i = 0; i < model.energy_per_cycle.size(); ++i) {
        outfile << i << " " << model.energy_per_cycle[i]
                << " " << model.energy_avg_per_cycle[i] << "\n";
    }
    outfile.close();*/
}

/*
g++ -std=c++17 MCMC.cpp validation.cpp -o validation \
    -I/usr/local/armadillo/include \
    -L/usr/local/armadillo/lib \
    -larmadillo \
    -Wl,-rpath,/usr/local/armadillo/lib
*/
/*
⟨ε⟩ = 1.23228
⟨|m|⟩ = 0.0177621
Cv/N = 1.39044
x/N = 0.0311044
*/