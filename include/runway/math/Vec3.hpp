#pragma once

#include <cmath>

namespace runway::math {

struct Vec3 final {
    double x{};
    double y{};
    double z{};

    [[nodiscard]] bool is_finite() const noexcept {
        return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
    }

    friend constexpr bool operator==(const Vec3&, const Vec3&) noexcept = default;
};

} // namespace runway::math
