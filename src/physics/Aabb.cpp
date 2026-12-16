#include "runway/physics/Aabb.hpp"

namespace runway::physics {

bool Aabb::is_valid() const noexcept {
    return min.is_finite() && max.is_finite() &&
           max.x > min.x && max.y > min.y && max.z > min.z;
}

bool Aabb::contains(const Aabb& other) const noexcept {
    if (!is_valid() || !other.is_valid()) {
        return false;
    }

    return other.min.x >= min.x && other.max.x <= max.x &&
           other.min.y >= min.y && other.max.y <= max.y &&
           other.min.z >= min.z && other.max.z <= max.z;
}

bool Aabb::intersects(const Aabb& other) const noexcept {
    if (!is_valid() || !other.is_valid()) {
        return false;
    }

    // Face-touching objects do not overlap; this permits exact rack adjacency.
    return min.x < other.max.x && max.x > other.min.x &&
           min.y < other.max.y && max.y > other.min.y &&
           min.z < other.max.z && max.z > other.min.z;
}

math::Vec3 Aabb::size() const noexcept {
    return {
        max.x - min.x,
        max.y - min.y,
        max.z - min.z
    };
}

} // namespace runway::physics
