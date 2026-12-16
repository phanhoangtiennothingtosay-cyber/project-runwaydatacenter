#pragma once

#include "runway/core/SimulationClock.hpp"

#include <cstdint>

namespace runway::simulation {

class Simulation final {
public:
    using Duration = core::SimulationClock::Duration;

    explicit Simulation(core::SimulationClock clock = core::SimulationClock{});

    void advance(Duration elapsed);

    [[nodiscard]] std::uint64_t tick_count() const noexcept;
    [[nodiscard]] double interpolation_alpha() const noexcept;

private:
    core::SimulationClock clock_;
    std::uint64_t tick_count_{0};
    double interpolation_alpha_{0.0};

    void fixed_update();
};

} // namespace runway::simulation
