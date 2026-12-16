#include "runway/persistence/WorldSerializer.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <cstddef>
#include <type_traits>
#include <fstream>
#include <limits>
#include <system_error>
#include <utility>

namespace runway::persistence {
namespace {

constexpr std::array<char, 4> file_magic{'R', 'W', 'D', 'C'};
constexpr std::uint16_t file_version = 1U;
constexpr std::uint32_t maximum_entity_count = 1'000'000U;
constexpr std::uintmax_t maximum_file_size = 128ULL * 1024ULL * 1024ULL;
constexpr std::uint8_t has_parent_flag = 0x01U;
constexpr std::uint8_t blocks_placement_flag = 0x02U;

template <typename Integer>
bool write_integer(std::ostream& output, Integer value) {
    static_assert(std::is_unsigned_v<Integer>);
    for (std::size_t index = 0U; index < sizeof(Integer); ++index) {
        const auto shift = static_cast<unsigned int>(index * 8U);
        const auto byte = static_cast<unsigned char>((value >> shift) & static_cast<Integer>(0xFFU));
        output.put(static_cast<char>(byte));
    }
    return output.good();
}

template <typename Integer>
bool read_integer(std::istream& input, Integer& value) {
    static_assert(std::is_unsigned_v<Integer>);
    value = 0U;
    for (std::size_t index = 0U; index < sizeof(Integer); ++index) {
        const int next = input.get();
        if (next == std::char_traits<char>::eof()) {
            return false;
        }
        const auto byte = static_cast<Integer>(static_cast<unsigned char>(next));
        const auto shift = static_cast<unsigned int>(index * 8U);
        value |= static_cast<Integer>(byte << shift);
    }
    return true;
}

bool write_double(std::ostream& output, double value) {
    return write_integer(output, std::bit_cast<std::uint64_t>(value));
}

bool read_double(std::istream& input, double& value) {
    std::uint64_t bits = 0U;
    if (!read_integer(input, bits)) {
        return false;
    }
    value = std::bit_cast<double>(bits);
    return true;
}

bool write_vec3(std::ostream& output, const math::Vec3& value) {
    return write_double(output, value.x) &&
           write_double(output, value.y) &&
           write_double(output, value.z);
}

bool read_vec3(std::istream& input, math::Vec3& value) {
    return read_double(input, value.x) &&
           read_double(input, value.y) &&
           read_double(input, value.z);
}

bool write_bounds(std::ostream& output, const physics::Aabb& bounds) {
    return write_vec3(output, bounds.min) && write_vec3(output, bounds.max);
}

bool read_bounds(std::istream& input, physics::Aabb& bounds) {
    return read_vec3(input, bounds.min) && read_vec3(input, bounds.max);
}

bool write_uuid(std::ostream& output, const core::Uuid& id) {
    const auto& bytes = id.bytes();
    output.write(
        reinterpret_cast<const char*>(bytes.data()),
        static_cast<std::streamsize>(bytes.size())
    );
    return output.good();
}

bool read_uuid(std::istream& input, core::Uuid& id) {
    core::Uuid::Storage bytes{};
    input.read(
        reinterpret_cast<char*>(bytes.data()),
        static_cast<std::streamsize>(bytes.size())
    );
    if (input.gcount() != static_cast<std::streamsize>(bytes.size())) {
        return false;
    }
    id = core::Uuid{bytes};
    return true;
}

} // namespace

WorldSerializationError WorldSerializer::save(
    const world::World& game_world,
    const std::filesystem::path& file_path
) {
    if (!game_world.bounds().is_valid()) {
        return WorldSerializationError::InvalidWorld;
    }

    const auto entities = game_world.entities();
    if (entities.size() > static_cast<std::size_t>(maximum_entity_count)) {
        return WorldSerializationError::TooManyEntities;
    }

    std::error_code filesystem_error;
    const auto parent_directory = file_path.parent_path();
    if (!parent_directory.empty()) {
        std::filesystem::create_directories(parent_directory, filesystem_error);
        if (filesystem_error) {
            return WorldSerializationError::IoError;
        }
    }

    auto temporary_path = file_path;
    temporary_path += ".tmp";

    {
        std::ofstream output(temporary_path, std::ios::binary | std::ios::trunc);
        if (!output) {
            return WorldSerializationError::IoError;
        }

        output.write(file_magic.data(), static_cast<std::streamsize>(file_magic.size()));
        const bool header_written =
            write_integer(output, file_version) &&
            write_integer(output, static_cast<std::uint16_t>(0U)) &&
            write_bounds(output, game_world.bounds()) &&
            write_integer(output, static_cast<std::uint32_t>(entities.size()));

        if (!header_written) {
            output.close();
            std::filesystem::remove(temporary_path, filesystem_error);
            return WorldSerializationError::IoError;
        }

        for (const auto& entity : entities) {
            const auto kind = static_cast<std::uint8_t>(entity.kind);
            std::uint8_t flags = entity.blocks_placement ? blocks_placement_flag : 0U;
            if (entity.parent_id.has_value()) {
                flags = static_cast<std::uint8_t>(flags | has_parent_flag);
            }

            const bool record_written =
                write_uuid(output, entity.id) &&
                write_integer(output, kind) &&
                write_integer(output, flags) &&
                write_bounds(output, entity.bounds) &&
                (!entity.parent_id.has_value() || write_uuid(output, *entity.parent_id));

            if (!record_written) {
                output.close();
                std::filesystem::remove(temporary_path, filesystem_error);
                return WorldSerializationError::IoError;
            }
        }

        output.flush();
        if (!output.good()) {
            output.close();
            std::filesystem::remove(temporary_path, filesystem_error);
            return WorldSerializationError::IoError;
        }
    }

    std::filesystem::rename(temporary_path, file_path, filesystem_error);
    if (!filesystem_error) {
        return WorldSerializationError::None;
    }

    // Replace an existing save on platforms where rename does not overwrite.
    filesystem_error.clear();
    std::filesystem::remove(file_path, filesystem_error);
    filesystem_error.clear();
    std::filesystem::rename(temporary_path, file_path, filesystem_error);
    if (filesystem_error) {
        std::filesystem::remove(temporary_path, filesystem_error);
        return WorldSerializationError::IoError;
    }

    return WorldSerializationError::None;
}

WorldLoadResult WorldSerializer::load(const std::filesystem::path& file_path) {
    std::error_code filesystem_error;
    const auto file_size = std::filesystem::file_size(file_path, filesystem_error);
    if (filesystem_error) {
        return {{}, WorldSerializationError::IoError};
    }
    if (file_size > maximum_file_size) {
        return {{}, WorldSerializationError::CorruptFile};
    }

    std::ifstream input(file_path, std::ios::binary);
    if (!input) {
        return {{}, WorldSerializationError::IoError};
    }

    std::array<char, file_magic.size()> magic{};
    input.read(magic.data(), static_cast<std::streamsize>(magic.size()));
    if (input.gcount() != static_cast<std::streamsize>(magic.size()) || magic != file_magic) {
        return {{}, WorldSerializationError::CorruptFile};
    }

    std::uint16_t version = 0U;
    std::uint16_t reserved = 0U;
    if (!read_integer(input, version) || !read_integer(input, reserved)) {
        return {{}, WorldSerializationError::CorruptFile};
    }
    if (version != file_version) {
        return {{}, WorldSerializationError::UnsupportedVersion};
    }
    if (reserved != 0U) {
        return {{}, WorldSerializationError::CorruptFile};
    }

    physics::Aabb world_bounds{};
    std::uint32_t entity_count = 0U;
    if (!read_bounds(input, world_bounds) ||
        !read_integer(input, entity_count) ||
        !world_bounds.is_valid()) {
        return {{}, WorldSerializationError::CorruptFile};
    }
    if (entity_count > maximum_entity_count) {
        return {{}, WorldSerializationError::TooManyEntities};
    }

    world::World restored_world{world_bounds};
    for (std::uint32_t index = 0U; index < entity_count; ++index) {
        core::Uuid id;
        std::uint8_t raw_kind = 0U;
        std::uint8_t flags = 0U;
        physics::Aabb entity_bounds{};

        if (!read_uuid(input, id) ||
            !read_integer(input, raw_kind) ||
            !read_integer(input, flags) ||
            !read_bounds(input, entity_bounds)) {
            return {{}, WorldSerializationError::CorruptFile};
        }

        if (raw_kind > static_cast<std::uint8_t>(world::EntityKind::StorageShelf) ||
            (flags & static_cast<std::uint8_t>(~(has_parent_flag | blocks_placement_flag))) != 0U) {
            return {{}, WorldSerializationError::CorruptFile};
        }

        std::optional<core::Uuid> parent_id;
        if ((flags & has_parent_flag) != 0U) {
            core::Uuid parent;
            if (!read_uuid(input, parent)) {
                return {{}, WorldSerializationError::CorruptFile};
            }
            parent_id = parent;
        }

        world::WorldEntity entity{
            id,
            static_cast<world::EntityKind>(raw_kind),
            entity_bounds,
            parent_id,
            (flags & blocks_placement_flag) != 0U
        };

        if (restored_world.add_entity(entity) != world::WorldError::None) {
            return {{}, WorldSerializationError::InvalidEntity};
        }
    }

    if (input.peek() != std::char_traits<char>::eof()) {
        return {{}, WorldSerializationError::CorruptFile};
    }

    WorldLoadResult result;
    result.world.emplace(std::move(restored_world));
    result.error = WorldSerializationError::None;
    return result;
}

} // namespace runway::persistence
