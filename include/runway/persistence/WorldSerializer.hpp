#pragma once

#include "runway/world/World.hpp"

#include <filesystem>
#include <optional>

namespace runway::persistence {

enum class WorldSerializationError {
    None,
    IoError,
    InvalidWorld,
    TooManyEntities,
    CorruptFile,
    UnsupportedVersion,
    InvalidEntity
};

struct WorldLoadResult final {
    std::optional<world::World> world{};
    WorldSerializationError error{WorldSerializationError::None};
};

class WorldSerializer final {
public:
    // Versioned binary save format. The implementation is endian-stable and
    // validates the hierarchy again when loading.
    [[nodiscard]] static WorldSerializationError save(
        const world::World& world,
        const std::filesystem::path& file_path
    );

    [[nodiscard]] static WorldLoadResult load(
        const std::filesystem::path& file_path
    );
};

} // namespace runway::persistence
