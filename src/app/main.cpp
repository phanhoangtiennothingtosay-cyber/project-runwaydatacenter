#include "runway/simulation/Simulation.hpp"

#include <chrono>
#include <iostream>

int main() {
    runway::simulation::Simulation simulation;

    simulation.advance(std::chrono::milliseconds{100});

    std::cout
        << "Project Runway: Data Center — architecture scaffold\n"
        << "Simulation ticks: " << simulation.tick_count() << '\n'
        << "Interpolation alpha: " << simulation.interpolation_alpha() << '\n'
        << "Status: core scaffold is running; gameplay systems are not implemented yet.\n";

    return 0;
}
