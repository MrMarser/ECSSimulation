#include "SimulationBenchmark.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    try {
        runBenchmark(argc > 1 ? argv[1] : "results");
    } catch (const std::exception& error) {
        std::cerr << "Benchmark failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
