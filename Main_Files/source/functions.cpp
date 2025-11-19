#include "Ising.h"
#include <utility> 
#include <vector>

std::pair<std::vector<double>, std::vector<double>>

//Generating data energy data from MCMC simulation
//Returns  A pair of vectors:
///         - first:  instantaneous energy per cycle
///         - second: cummulative average of the energy per cycle
create_data(int L, double T, int cycles, bool ordered) {

    //Random number generator 
    std::random_device rd;
    std::mt19937 rng(rd());
    Ising model(L, T);

    //Initialise and simulate Ising model
    model.initialize(ordered);
    model.run_MCMC(cycles, rng);

    // Return the data
    return {model.energy_per_cycle, model.energy_avg_per_cycle};
}
