#ifndef FUN_H
#define FUN_H

#include<utility>
#include<vector>

class Ising;

std::pair<std::vector<double>, std::vector<double>>
create_data(int L, double T, int cycles, bool ordered);


#endif // ISING_H
