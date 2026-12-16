#pragma once

#include "runway/math/Vec3.hpp"
#include "runway/physics/Aabb.hpp"

#include <cstdint>
#include <optional>

namespace runway::world {

struct GridCell final {
    std::int64_t x{};
    std::int64_t y{};
    std::int64_t z{};

    friend constexpr bool operator==(const GridCell&, const GridCell&) noexcept = default;
};

// A uniform three-dimensional construction grid, measured in metres.
class BuildGrid final {
public:
    BuildGrid(math::Vec3 origin, double cell_size) noexcept;

    [[nodiscard]] bool is_valid() const noexcept;
    [[nodiscard]] double cell_size() const noexcept;
    [[nodiscard]] const math::Vec3& origin() const noexcept;

    [[nodiscard]] std::optional<GridCell> cell_at(const math::Vec3& position) const noexcept;
    [[nodiscard]] std::optional<math::Vec3> cell_origin(const GridCell& cell) const noexcept;
    [[nodiscard]] std::optional<math::Vec3> snap_position(const math::Vec3& position) const noexcept;
    [[nodiscard]] std::optional<physics::Aabb> snap_bounds(const physics::Aabb& bounds) const noexcept;

private:
    math::Vec3 origin_{};
    double cell_size_{1.0};
};

} // namespace runway::world
