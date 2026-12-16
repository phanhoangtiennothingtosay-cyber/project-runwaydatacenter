#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace runway::core {

// RFC 9562 UUID. Bytes are stored in canonical network byte order.
class Uuid final {
public:
    using Storage = std::array<std::uint8_t, 16>;

    constexpr Uuid() noexcept = default;
    explicit constexpr Uuid(Storage bytes) noexcept : bytes_(bytes) {}

    [[nodiscard]] static std::optional<Uuid> parse(std::string_view text) noexcept;
    [[nodiscard]] static Uuid generate_v6();

    [[nodiscard]] constexpr const Storage& bytes() const noexcept { return bytes_; }
    [[nodiscard]] constexpr bool is_nil() const noexcept {
        for (const auto byte : bytes_) {
            if (byte != 0U) {
                return false;
            }
        }
        return true;
    }
    [[nodiscard]] constexpr std::uint8_t version() const noexcept {
        return static_cast<std::uint8_t>(bytes_[6] >> 4U);
    }
    [[nodiscard]] constexpr bool has_rfc4122_variant() const noexcept {
        return (bytes_[8] & 0xC0U) == 0x80U;
    }

    [[nodiscard]] std::string to_string() const;

    friend constexpr bool operator==(const Uuid&, const Uuid&) noexcept = default;

private:
    Storage bytes_{};
};

struct UuidHash final {
    [[nodiscard]] std::size_t operator()(const Uuid& value) const noexcept;
};

} // namespace runway::core
