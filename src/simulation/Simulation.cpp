#include "runway/simulation/Simulation.hpp"

namespace runway::simulation {

Simulation::Simulation(core::SimulationClock clock)
    : clock_(clock) {}

void Simulation::advance(Duration elapsed) {
    const auto batch = clock_.advance(elapsed);

    for (std::uint32_t index = 0; index < batch.steps; ++index) {
        fixed_update();
    }

    interpolation_alpha_ = batch.interpolation_alpha;
}

std::uint64_t Simulation::tick_count() const noexcept {
    return tick_count_;
}

double Simulation::interpolation_alpha() const noexcept {
    return interpolation_alpha_;
}

void Simulation::fixed_update() {
    ++tick_count_;
}

} // namespace runway::simulation
