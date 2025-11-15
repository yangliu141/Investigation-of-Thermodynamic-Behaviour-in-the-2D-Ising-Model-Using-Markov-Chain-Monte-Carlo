#include "Ising.h"
#include <utility>   // for std::pair
#include <vector>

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
