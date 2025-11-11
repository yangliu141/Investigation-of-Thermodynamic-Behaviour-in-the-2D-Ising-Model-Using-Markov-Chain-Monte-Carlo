#include "Ising.h"
#include <armadillo>
#include <utility>   // for std::pair

std::pair<std::vector<double>, std::vector<double>>
create_data(int L, double T, int cycles, bool ordered) {


    std::random_device rd;
    std::mt19937 rng(rd());
    Ising model(L, T);
    model.initialize(ordered);
    model.run_MCMC(cycles, rng);

    // Return both vectors: (instantaneous energy, average energy)
    return {model.energy_per_cycle, model.energy_avg_per_cycle};
}

int main(){
    int L = 20;
    double T1 = 1.0;
    double T2 = 2.4;
    int cycles = 100000;
    arma::mat ord_state = arma::ones<arma::mat>(L, L);
    arma::mat rand_state =  2 * arma::randi<arma::mat>(L, L, arma::distr_param(0, 1)) - 1;
    std::pair<std::vector<double>, std::vector<double>> t1rand = create_data(L,T1, cycles,false);
    std::pair<std::vector<double>, std::vector<double>> t1ord = create_data(L,T1, cycles,true);
    std::pair<std::vector<double>, std::vector<double>> t2rand = create_data(L,T2, cycles,false);
    std::pair<std::vector<double>, std::vector<double>> t2ord = create_data(L,T2, cycles,true);
   
    
    std::ofstream outfile("cycles_vs_energy.txt");
    outfile << "# cycles  eps_T10_u  mean_eps_T10_u  eps_T10_o  mean_eps_T10_o  eps_T24_u  mean_eps_T24_u  eps_T24_o   mean_eps_T24_o\n";
    for (size_t i = 0; i < cycles; ++i) {
        outfile << i << " "
                << t1rand.first[i] << " " << t1rand.second[i] << " "
                << t1ord.first[i]  << " " << t1ord.second[i]  << " "
                << t2rand.first[i] << " " << t2rand.second[i] << " "
                << t2ord.first[i]  << " " << t2ord.second[i]  << "\n";
    }
    outfile.close();
}


/*
g++ -std=c++17 Main_Files/source/.cpp -o main \
    -IMain_Files/include \
    -I/usr/local/armadillo/include \
    -L/usr/local/armadillo/lib \
    -larmadillo \
    -Wl,-rpath,/usr/local/armadillo/lib
*/
