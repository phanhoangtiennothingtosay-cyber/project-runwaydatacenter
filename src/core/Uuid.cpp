#include "runway/core/Uuid.hpp"

#include <array>
#include <chrono>
#include <random>

namespace runway::core {
namespace {

constexpr std::uint64_t gregorian_epoch_offset_100ns = 0x01B21DD213814000ULL;

int hex_value(char character) noexcept {
    if (character >= '0' && character <= '9') {
        return character - '0';
    }
    if (character >= 'a' && character <= 'f') {
        return character - 'a' + 10;
    }
    if (character >= 'A' && character <= 'F') {
        return character - 'A' + 10;
    }
    return -1;
}

} // namespace

std::optional<Uuid> Uuid::parse(std::string_view text) noexcept {
    if (text.size() != 36U ||
        text[8] != '-' || text[13] != '-' ||
        text[18] != '-' || text[23] != '-') {
        return std::nullopt;
    }

    Storage bytes{};
    std::size_t output_index = 0U;
    int high_nibble = -1;

    for (const char character : text) {
        if (character == '-') {
            continue;
        }

        const int value = hex_value(character);
        if (value < 0) {
            return std::nullopt;
        }

        if (high_nibble < 0) {
            high_nibble = value;
        } else {
            if (output_index >= bytes.size()) {
                return std::nullopt;
            }
            bytes[output_index] = static_cast<std::uint8_t>(
                static_cast<unsigned int>(high_nibble) * 16U +
                static_cast<unsigned int>(value)
            );
            ++output_index;
            high_nibble = -1;
        }
    }

    if (output_index != bytes.size() || high_nibble >= 0) {
        return std::nullopt;
    }

    return Uuid{bytes};
}

Uuid Uuid::generate_v6() {
    std::random_device random_device;
    std::array<std::uint32_t, 8> seed_values{};
    for (auto& seed_value : seed_values) {
        seed_value = random_device();
    }

    std::seed_seq seed_sequence(seed_values.begin(), seed_values.end());
    std::mt19937_64 generator(seed_sequence);
    const std::uint64_t random_bits = generator();

    const auto now = std::chrono::system_clock::now().time_since_epoch();
    const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(now).count();
    const auto unix_ticks = static_cast<std::uint64_t>(nanoseconds / 100);
    const std::uint64_t timestamp =
        (unix_ticks + gregorian_epoch_offset_100ns) & 0x0FFFFFFFFFFFFFFFULL;

    const auto time_low = static_cast<std::uint32_t>(timestamp & 0xFFFFFFFFULL);
    const auto time_mid = static_cast<std::uint16_t>((timestamp >> 32U) & 0xFFFFULL);
    const auto time_high = static_cast<std::uint16_t>((timestamp >> 48U) & 0x0FFFULL);
    const auto clock_sequence = static_cast<std::uint16_t>(random_bits & 0x3FFFULL);
    std::uint64_t node = (generator() & 0x0000FFFFFFFFFFFFULL);

    // Mark the random node as locally administered; do not expose a hardware MAC.
    node |= 0x0000010000000000ULL;

    Storage bytes{};
    bytes[0] = static_cast<std::uint8_t>((time_low >> 24U) & 0xFFU);
    bytes[1] = static_cast<std::uint8_t>((time_low >> 16U) & 0xFFU);
    bytes[2] = static_cast<std::uint8_t>((time_low >> 8U) & 0xFFU);
    bytes[3] = static_cast<std::uint8_t>(time_low & 0xFFU);
    bytes[4] = static_cast<std::uint8_t>((time_mid >> 8U) & 0xFFU);
    bytes[5] = static_cast<std::uint8_t>(time_mid & 0xFFU);
    bytes[6] = static_cast<std::uint8_t>(0x60U | ((time_high >> 8U) & 0x0FU));
    bytes[7] = static_cast<std::uint8_t>(time_high & 0xFFU);
    bytes[8] = static_cast<std::uint8_t>(0x80U | ((clock_sequence >> 8U) & 0x3FU));
    bytes[9] = static_cast<std::uint8_t>(clock_sequence & 0xFFU);

    for (std::size_t index = 0U; index < 6U; ++index) {
        const auto shift = static_cast<unsigned int>((5U - index) * 8U);
        bytes[10U + index] = static_cast<std::uint8_t>((node >> shift) & 0xFFU);
    }

    return Uuid{bytes};
}

std::string Uuid::to_string() const {
    constexpr char digits[] = "0123456789abcdef";
    std::string result;
    result.reserve(36U);

    for (std::size_t index = 0U; index < bytes_.size(); ++index) {
        if (index == 4U || index == 6U || index == 8U || index == 10U) {
            result.push_back('-');
        }

        const auto byte = bytes_[index];
        result.push_back(digits[(byte >> 4U) & 0x0FU]);
        result.push_back(digits[byte & 0x0FU]);
    }

    return result;
}

std::size_t UuidHash::operator()(const Uuid& value) const noexcept {
    // FNV-1a over the 16 UUID bytes; deterministic across processes.
    std::size_t hash = static_cast<std::size_t>(1469598103934665603ULL);
    for (const auto byte : value.bytes()) {
        hash ^= static_cast<std::size_t>(byte);
        hash *= static_cast<std::size_t>(1099511628211ULL);
    }
    return hash;
}

} // namespace runway::core
