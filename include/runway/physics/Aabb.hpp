#pragma once

#include "runway/math/Vec3.hpp"

namespace runway::physics {

// Axis-aligned bounds in metres. Y is the vertical axis.
struct Aabb final {
    math::Vec3 min{};
    math::Vec3 max{};

    [[nodiscard]] bool is_valid() const noexcept;
    [[nodiscard]] bool contains(const Aabb& other) const noexcept;
    [[nodiscard]] bool intersects(const Aabb& other) const noexcept;
    [[nodiscard]] math::Vec3 size() const noexcept;
};

} // namespace runway::physics
