#pragma once

#include <chrono>
#include <cstdint>

namespace runway::core {

class SimulationClock final {
public:
    using Duration = std::chrono::duration<double>;

    struct StepBatch final {
        std::uint32_t steps{0};
        double interpolation_alpha{0.0};
    };

    explicit SimulationClock(
        Duration fixed_step = Duration{1.0 / 60.0},
        std::uint32_t max_steps_per_advance = 5
    );

    [[nodiscard]] StepBatch advance(Duration elapsed);

    [[nodiscard]] Duration fixed_step() const noexcept;
    [[nodiscard]] std::uint32_t max_steps_per_advance() const noexcept;

private:
    Duration fixed_step_;
    Duration accumulator_{0.0};
    std::uint32_t max_steps_per_advance_;
};

} // namespace runway::core
