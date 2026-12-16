#include "runway/core/SimulationClock.hpp"
#include "runway/simulation/Simulation.hpp"

#include <chrono>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_clock_advances_fixed_steps() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{100});

    require(batch.steps == 5U, "100 ms should produce five 60 Hz steps, capped at five");
    require(batch.interpolation_alpha >= 0.0, "Interpolation alpha must not be negative");
    require(batch.interpolation_alpha < 1.0, "Interpolation alpha must be below one");
}

void test_clock_ignores_negative_elapsed_time() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{-10});

    require(batch.steps == 0U, "Negative elapsed time must not advance simulation");
    require(batch.interpolation_alpha == 0.0, "Negative elapsed time must leave no accumulator");
}

void test_simulation_counts_ticks() {
    runway::simulation::Simulation simulation;
    simulation.advance(std::chrono::milliseconds{50});

    require(simulation.tick_count() == 3U, "50 ms should advance three 60 Hz ticks");
}

} // namespace

int main() {
    try {
        test_clock_advances_fixed_steps();
        test_clock_ignores_negative_elapsed_time();
        test_simulation_counts_ticks();
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All Project Runway unit tests passed.\n";
    return 0;
}
