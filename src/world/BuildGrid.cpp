#include "runway/world/BuildGrid.hpp"

#include <cmath>
#include <limits>

namespace runway::world {
namespace {

std::optional<std::int64_t> to_cell_index(double coordinate) noexcept {
    if (!std::isfinite(coordinate)) {
        return std::nullopt;
    }

    const double rounded_down = std::floor(coordinate);
    const long double wide_value = static_cast<long double>(rounded_down);
    if (wide_value < static_cast<long double>(std::numeric_limits<std::int64_t>::min()) ||
        wide_value > static_cast<long double>(std::numeric_limits<std::int64_t>::max())) {
        return std::nullopt;
    }

    return static_cast<std::int64_t>(rounded_down);
}

std::optional<double> snap_axis(double value, double origin, double cell_size) noexcept {
    const double cell_coordinate = (value - origin) / cell_size;
    if (!std::isfinite(cell_coordinate)) {
        return std::nullopt;
    }

    const double snapped = origin + std::round(cell_coordinate) * cell_size;
    if (!std::isfinite(snapped)) {
        return std::nullopt;
    }
    return snapped;
}

} // namespace

BuildGrid::BuildGrid(math::Vec3 origin, double cell_size) noexcept
    : origin_(origin), cell_size_(cell_size) {}

bool BuildGrid::is_valid() const noexcept {
    return origin_.is_finite() && std::isfinite(cell_size_) && cell_size_ > 0.0;
}

double BuildGrid::cell_size() const noexcept {
    return cell_size_;
}

const math::Vec3& BuildGrid::origin() const noexcept {
    return origin_;
}

std::optional<GridCell> BuildGrid::cell_at(const math::Vec3& position) const noexcept {
    if (!is_valid() || !position.is_finite()) {
        return std::nullopt;
    }

    const auto x = to_cell_index((position.x - origin_.x) / cell_size_);
    const auto y = to_cell_index((position.y - origin_.y) / cell_size_);
    const auto z = to_cell_index((position.z - origin_.z) / cell_size_);
    if (!x.has_value() || !y.has_value() || !z.has_value()) {
        return std::nullopt;
    }

    return GridCell{*x, *y, *z};
}

std::optional<math::Vec3> BuildGrid::cell_origin(const GridCell& cell) const noexcept {
    if (!is_valid()) {
        return std::nullopt;
    }

    const math::Vec3 result{
        origin_.x + static_cast<double>(cell.x) * cell_size_,
        origin_.y + static_cast<double>(cell.y) * cell_size_,
        origin_.z + static_cast<double>(cell.z) * cell_size_
    };

    if (!result.is_finite()) {
        return std::nullopt;
    }
    return result;
}

std::optional<math::Vec3> BuildGrid::snap_position(const math::Vec3& position) const noexcept {
    if (!is_valid() || !position.is_finite()) {
        return std::nullopt;
    }

    const auto x = snap_axis(position.x, origin_.x, cell_size_);
    const auto y = snap_axis(position.y, origin_.y, cell_size_);
    const auto z = snap_axis(position.z, origin_.z, cell_size_);
    if (!x.has_value() || !y.has_value() || !z.has_value()) {
        return std::nullopt;
    }

    return math::Vec3{*x, *y, *z};
}

std::optional<physics::Aabb> BuildGrid::snap_bounds(const physics::Aabb& bounds) const noexcept {
    if (!is_valid() || !bounds.is_valid()) {
        return std::nullopt;
    }

    const auto snapped_min = snap_position(bounds.min);
    const auto snapped_max = snap_position(bounds.max);
    if (!snapped_min.has_value() || !snapped_max.has_value()) {
        return std::nullopt;
    }

    physics::Aabb result{*snapped_min, *snapped_max};
    if (!result.is_valid()) {
        return std::nullopt;
    }
    return result;
}

} // namespace runway::world
