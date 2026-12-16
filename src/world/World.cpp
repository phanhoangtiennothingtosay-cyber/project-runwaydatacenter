#include "runway/world/World.hpp"

#include <algorithm>

namespace runway::world {

World::World(physics::Aabb world_bounds)
    : bounds_(world_bounds) {}

WorldError World::add_entity(const WorldEntity& entity) {
    if (!bounds_.is_valid()) {
        return WorldError::InvalidWorldBounds;
    }
    if (entity.id.is_nil()) {
        return WorldError::NilId;
    }
    if (entities_.contains(entity.id)) {
        return WorldError::DuplicateId;
    }
    if (!entity.bounds.is_valid()) {
        return WorldError::InvalidBounds;
    }

    const physics::Aabb* container_bounds = &bounds_;
    if (entity.parent_id.has_value()) {
        const auto parent_iterator = entities_.find(*entity.parent_id);
        if (parent_iterator == entities_.end()) {
            return WorldError::MissingParent;
        }

        if (!valid_parent_child(parent_iterator->second.kind, entity.kind)) {
            return WorldError::InvalidHierarchy;
        }
        container_bounds = &parent_iterator->second.bounds;
    } else if (entity.kind != EntityKind::LandPlot) {
        return WorldError::InvalidHierarchy;
    }

    if (!container_bounds->contains(entity.bounds)) {
        return WorldError::OutsideParentBounds;
    }

    for (const auto& [existing_id, existing] : entities_) {
        (void)existing_id;
        if (existing.parent_id != entity.parent_id) {
            continue;
        }
        if (entity.blocks_placement && existing.blocks_placement &&
            entity.bounds.intersects(existing.bounds)) {
            return WorldError::Collision;
        }
    }

    entities_.emplace(entity.id, entity);
    return WorldError::None;
}

WorldError World::remove_entity(const core::Uuid& id) {
    const auto iterator = entities_.find(id);
    if (iterator == entities_.end()) {
        return WorldError::NotFound;
    }
    if (has_children(id)) {
        return WorldError::HasChildren;
    }

    entities_.erase(iterator);
    return WorldError::None;
}

const WorldEntity* World::find(const core::Uuid& id) const noexcept {
    const auto iterator = entities_.find(id);
    return iterator == entities_.end() ? nullptr : &iterator->second;
}

std::vector<WorldEntity> World::entities() const {
    std::vector<WorldEntity> result;
    result.reserve(entities_.size());

    for (const auto& [id, entity] : entities_) {
        (void)id;
        result.push_back(entity);
    }

    // EntityKind is ordered parent-before-child; UUID bytes make sibling order
    // deterministic across runs regardless of unordered_map iteration order.
    std::sort(result.begin(), result.end(), [](const WorldEntity& left, const WorldEntity& right) {
        if (left.kind != right.kind) {
            return static_cast<unsigned int>(left.kind) <
                   static_cast<unsigned int>(right.kind);
        }
        return left.id.bytes() < right.id.bytes();
    });

    return result;
}

std::size_t World::entity_count() const noexcept {
    return entities_.size();
}

const physics::Aabb& World::bounds() const noexcept {
    return bounds_;
}

bool World::valid_parent_child(EntityKind parent, EntityKind child) noexcept {
    switch (child) {
    case EntityKind::LandPlot:
        return false;
    case EntityKind::Building:
        return parent == EntityKind::LandPlot;
    case EntityKind::Floor:
        return parent == EntityKind::Building;
    case EntityKind::Room:
        return parent == EntityKind::Floor;
    case EntityKind::Rack:
        return parent == EntityKind::Room;
    case EntityKind::Server:
        return parent == EntityKind::Rack;
    case EntityKind::HardwareComponent:
        return parent == EntityKind::Server;
    case EntityKind::StorageShelf:
        return parent == EntityKind::Rack || parent == EntityKind::Room;
    }

    return false;
}

bool World::has_children(const core::Uuid& id) const noexcept {
    for (const auto& [entity_id, entity] : entities_) {
        (void)entity_id;
        if (entity.parent_id.has_value() && *entity.parent_id == id) {
            return true;
        }
    }
    return false;
}

} // namespace runway::world
