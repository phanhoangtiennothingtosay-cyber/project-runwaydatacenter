#include "runway/core/SimulationClock.hpp"

#include <algorithm>
#include <stdexcept>

namespace runway::core {

SimulationClock::SimulationClock(
    Duration fixed_step,
    std::uint32_t max_steps_per_advance
)
    : fixed_step_(fixed_step),
      max_steps_per_advance_(max_steps_per_advance) {
    if (fixed_step_ <= Duration::zero()) {
        throw std::invalid_argument("Simulation fixed step must be positive");
    }
    if (max_steps_per_advance_ == 0U) {
        throw std::invalid_argument("Maximum simulation steps must be positive");
    }
}

SimulationClock::StepBatch SimulationClock::advance(Duration elapsed) {
    if (elapsed < Duration::zero()) {
        elapsed = Duration::zero();
    }

    const auto maximum_elapsed =
        fixed_step_ * static_cast<double>(max_steps_per_advance_);
    accumulator_ += std::min(elapsed, maximum_elapsed);

    const auto available_steps = static_cast<std::uint64_t>(
        accumulator_.count() / fixed_step_.count()
    );
    const auto steps = static_cast<std::uint32_t>(
        std::min<std::uint64_t>(available_steps, max_steps_per_advance_)
    );

    accumulator_ -= fixed_step_ * static_cast<double>(steps);

    const double alpha = std::clamp(
        accumulator_.count() / fixed_step_.count(),
        0.0,
        1.0
    );

    return StepBatch{steps, alpha};
}

SimulationClock::Duration SimulationClock::fixed_step() const noexcept {
    return fixed_step_;
}

std::uint32_t SimulationClock::max_steps_per_advance() const noexcept {
    return max_steps_per_advance_;
}

} // namespace runway::core
