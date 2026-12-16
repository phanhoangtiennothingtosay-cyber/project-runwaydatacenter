#pragma once

#include "runway/core/Uuid.hpp"
#include "runway/physics/Aabb.hpp"

#include <optional>
#include <unordered_map>
#include <vector>

namespace runway::world {

enum class EntityKind {
    LandPlot,
    Building,
    Floor,
    Room,
    Rack,
    Server,
    HardwareComponent,
    StorageShelf
};

struct WorldEntity final {
    core::Uuid id{};
    EntityKind kind{EntityKind::LandPlot};
    physics::Aabb bounds{};
    std::optional<core::Uuid> parent_id{};
    bool blocks_placement{true};
};

enum class WorldError {
    None,
    InvalidWorldBounds,
    NilId,
    DuplicateId,
    InvalidBounds,
    MissingParent,
    InvalidHierarchy,
    OutsideParentBounds,
    Collision,
    NotFound,
    HasChildren
};

class World final {
public:
    explicit World(physics::Aabb world_bounds);

    [[nodiscard]] WorldError add_entity(const WorldEntity& entity);
    [[nodiscard]] WorldError remove_entity(const core::Uuid& id);

    [[nodiscard]] const WorldEntity* find(const core::Uuid& id) const noexcept;
    [[nodiscard]] std::vector<WorldEntity> entities() const;
    [[nodiscard]] std::size_t entity_count() const noexcept;
    [[nodiscard]] const physics::Aabb& bounds() const noexcept;

private:
    physics::Aabb bounds_{};
    std::unordered_map<core::Uuid, WorldEntity, core::UuidHash> entities_{};

    [[nodiscard]] static bool valid_parent_child(
        EntityKind parent,
        EntityKind child
    ) noexcept;
    [[nodiscard]] bool has_children(const core::Uuid& id) const noexcept;
};

} // namespace runway::world
