#pragma once

#include <filesystem>

namespace runway::settings {

enum class GraphicsQuality {
    Low,
    Balanced,
    High
};

enum class UiScale {
    Compact,
    Standard,
    Large
};

struct Settings {
    bool fullscreen{false};
    bool vsync{true};
    GraphicsQuality graphics_quality{GraphicsQuality::Balanced};
    UiScale ui_scale{UiScale::Standard};
    bool show_fps{true};

    static Settings load(const std::filesystem::path& file_path);
    bool save(const std::filesystem::path& file_path) const;
};

const char* to_string(GraphicsQuality value) noexcept;
const char* to_string(UiScale value) noexcept;

} // namespace runway::settings
