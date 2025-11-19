#include "Ising.h"
#include "functions.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <utility>   // for std::pair
#include "omp.h"
#include <chrono>

int main(int argc, char* argv[]) {
    int L = 20;
    double T = 1.0;
    int cycles = 1e5;
    int threads = 8;
    int seed = 42;

    // Add command line argument parsing
    if (argc < 2){
        std::cout << "Usage: './main.bin x opt:Nc opt:T opt:thr opt:L' where x is the task, Nc is number of cycles, T is temperature, thr is the number of threads, and the lattice is LxL dimensions";
        return 1;
    }   
    int prob = std::stoi(argv[1]);

    if (argc > 2){
        cycles = std::stoi(argv[2]);
        std::cout << "Number of cycles set to " << cycles << "\n";
    }
    if (argc > 3) {
        T = std::stod(argv[3]);
        std::cout << "Temperature set to " << T << "\n";
    }
    if (argc > 4){
        int threads = std::stoi(argv[4]);
        std::cout << "Number of threads set to " << threads << "\n";
    }

    if (argc > 5) {
        L = std::stoi(argv[5]);
        std::cout << "Lattice size set to " << L << "x" << L << "\n";
    }

    std::mt19937 rng(seed);

    if (prob == 4){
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

        std::cout << "\nRunning Python script analytical_convergence.py...\n";
        int ret = system("python plotting/analytical_convergence.py");
        if (ret != 0) {
            std::cerr << "Python script failed to run.\n";
        } else {
            std::cout << "Python script finished.\n";
        }
    }
    if (prob == 5)
    {
        //Lattice size and temperature
        int L = 20;
        double T1 = 1.0;
        double T2 = 2.4;
        int cycles = 100000;
        
        //Run MCMC simulations for each temperature and initialisation choice
        std::pair<std::vector<double>, std::vector<double>> t1rand = create_data(L,T1, cycles,false);
        std::pair<std::vector<double>, std::vector<double>> t1ord = create_data(L,T1, cycles,true);
        std::pair<std::vector<double>, std::vector<double>> t2rand = create_data(L,T2, cycles,false);
        std::pair<std::vector<double>, std::vector<double>> t2ord = create_data(L,T2, cycles,true);
    
        //Write out results to file
        std::ofstream outfile("../Results/cycles_vs_energy.txt");
        outfile << "# cycles  eps_T10_u  mean_eps_T10_u  eps_T10_o  mean_eps_T10_o  eps_T24_u  mean_eps_T24_u  eps_T24_o   mean_eps_T24_o\n";
        size_t N = t1rand.first.size(); 
        for (size_t i = 0; i < N; ++i) {
            outfile << i << " "
            << t1rand.first[i] << " " << t1rand.second[i] << " "
            << t1ord.first[i]  << " " << t1ord.second[i]  << " "
            << t2rand.first[i] << " " << t2rand.second[i] << " "
            << t2ord.first[i]  << " " << t2ord.second[i]  << "\n";
        }
        outfile.close();

        //Run pythong file for plotting
        std::cout << "\nRunning Python script burnin.py...\n";
        int ret = system("python ./plotting/burnin.py");
        if (ret != 0) {
            std::cerr << "Python script failed to run.\n";
        } else {
            std::cout << "Python script finished.\n";
        }
        //Delete temp file
        int ret2 = system("rm ../Results/cycles_vs_energy.txt");
        if (ret2 != 0) {
            std::cerr << "Failed to delete temporary file.\n";
        } else {
            std::cout << "Temporary file deleted.\n";
        }
    }
    if (prob == 6){
        for (double T : {1.0, 2.4}) {
            Ising model(L, T);
            model.initialize(false); // true: ordered initial state
            model.run_MCMC(cycles, rng);

            // Run the Python script to plot the results
            std::vector<double> epsilon_per_cycle = model.energy_per_cycle;

            
            // Save energy_per_cycle to a CSV file for Python plotting
            std::ostringstream ss;
            ss << std::fixed << std::setprecision(2) << T;
            std::string temp_str = ss.str();

            arma::vec energy_vec(epsilon_per_cycle);
            energy_vec.save("../Results/epsilon_vals_" + temp_str + ".csv", arma::csv_ascii);

            std::cout << "\nRunning Python script histogram.py...\n";
            int ret = system(("python ./plotting/histogram.py " + temp_str + " " + std::to_string(cycles)).c_str());
            if (ret != 0) {
                std::cerr << "Python script failed to run.\n";
            } else {
                std::cout << "Python script finished.\n";
            }

            int ret2 = system(("rm ../Results/epsilon_vals_" + temp_str + ".csv").c_str());
            if (ret2 != 0) {
                std::cerr << "Failed to delete temporary CSV file.\n";
            } else {
                std::cout << "Temporary CSV file deleted.\n";
            }
        }
        
    }
    
    if (prob == 7){
        //plan: loop over different T values and do task 4 (without printing).
        //then simply test time by running with different thread counts

        std::vector<double> temps = {1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0};
        std::vector<int> nums_threads = {1, 2, 4, 8};
        for (int num_threads : nums_threads){
            auto start = std::chrono::high_resolution_clock::now();
            omp_set_num_threads(num_threads);
            #pragma omp parallel
            {
                std::mt19937 local_rng(seed + omp_get_thread_num());
                #pragma omp for
                for(int i = 0; i < static_cast<int>(temps.size()); i++)
                {
                    double temp = temps[i];
                    Ising model(L, temp);
                    model.initialize(false); // true: ordered initial state
                    model.run_MCMC(cycles, local_rng);
                }
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(end-start);
            num_threads = std::min(num_threads, static_cast<int>(temps.size()));
            std::cout << "Elapsed duration for " << num_threads << " threads: " << elapsed.count() << "s\n";
        }
    }
    if (prob == 8){
        //for lattice size L=40,60,80,100,
        //perform evolutions for 24 temperatures (parallelized over 8 threads by default)
        //calculate parameters and plot
        std::vector<int> Ls = {40, 60, 80, 100};
        int temps = 24; //number of temperatures to test
        double bottom = 2.2; //bottom temperature
        double top = 2.35; //top temperature
        double dt = (top-bottom)/(temps-1);
        std::vector<double> mean_eps(temps);
        std::vector<double> mean_abs_m(temps);
        std::vector<double> C_v(temps);
        std::vector<double> chi(temps);
        std::string ss = ""; //for running python file later
        for(int L : Ls)
        {
            
            omp_set_num_threads(threads);
            #pragma omp parallel
            {
                std::mt19937 local_rng(seed + omp_get_thread_num());
                #pragma omp for
                for(int i = 0; i < temps; i++)
                {
                    double T = bottom + i*dt;
                    Ising model(L, T);
                    model.initialize(false);
                    model.run_MCMC(cycles, local_rng, true);

                    double temp_mean_eps = model.mean_eps;
                    mean_eps[i] = (temp_mean_eps);
                    double temp_mean_abs = model.mean_abs_m;
                    mean_abs_m[i] = (temp_mean_abs);
                    C_v[i] = (model.specific_heat(model.mean_eps_sq, model.mean_eps));
                    chi[i] = (model.susceptibility(model.mean_m_sq, model.mean_abs_m));
                }
            }
            std::ofstream file("../Results/" + std::to_string(L) + ".csv");
            file << "T,mean_eps,mean_abs_m,C_v,chi\n";
            for (int i = 0; i < temps; i++){
                file << bottom + i*dt << ',';
                file << mean_eps[i] << ',';
                file << mean_abs_m[i] << ',';
                file << C_v[i] << ',';
                file << chi[i] << "\n";
            }
            file.close();

            ss += std::to_string(L) + " ";
        }
        ss.pop_back();
        std::cout << "\nRunning Python script phase.py...\n";
        int ret = system(("python ./plotting/phase.py " + ss).c_str());
        if (ret != 0) {
            std::cerr << "Python script failed to run.\n";
        } else {
            std::cout << "Python script finished.\n";
        }
        /*
        for (int L : Ls){
            int ret2 = system(("../Results/" + std::to_string(L) + ".csv").c_str());
            if (ret2 != 0) {
                std::cerr << "Failed to delete temporary CSV file.\n";
            } else {
                std::cout << "Temporary CSV file deleted.\n";
            }
        }
        */
    }
}





// on mac, install GNU compiler and armadillo using brew. 
    //compile with with: g++-12 source/*.cpp -o main.bin -Iinclude main.cpp -I/opt/homebrew/include -L/opt/homebrew/lib -std=c++20 -larmadillo -fopenmp
// run with:   ./main.bin x thr opt:T opt:Nc opt:L' where x is the problem, thr is the number of threads, T is temperature, Nc is number of cycles, and the lattice is LxL dimensions



// Note WILLIAM (delete before submission): g++-12 -std=c++20 -I/opt/homebrew/include -L/opt/homebrew/lib source/*.cpp -o main.bin -Iinclude main.cpp -I/opt/homebrew/include -L/opt/homebrew/lib -std=c++20 -larmadillo -fopenmp