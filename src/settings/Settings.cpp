#include "runway/settings/Settings.hpp"

#include <algorithm>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>

namespace runway::settings {
namespace {

bool parse_bool(std::string_view value, bool fallback) {
    if (value == "true" || value == "1" || value == "yes") {
        return true;
    }
    if (value == "false" || value == "0" || value == "no") {
        return false;
    }
    return fallback;
}

GraphicsQuality parse_quality(std::string_view value) {
    if (value == "low") {
        return GraphicsQuality::Low;
    }
    if (value == "high") {
        return GraphicsQuality::High;
    }
    return GraphicsQuality::Balanced;
}

UiScale parse_ui_scale(std::string_view value) {
    if (value == "compact") {
        return UiScale::Compact;
    }
    if (value == "large") {
        return UiScale::Large;
    }
    return UiScale::Standard;
}

} // namespace

const char* to_string(GraphicsQuality value) noexcept {
    switch (value) {
    case GraphicsQuality::Low: return "low";
    case GraphicsQuality::Balanced: return "balanced";
    case GraphicsQuality::High: return "high";
    }
    return "balanced";
}

const char* to_string(UiScale value) noexcept {
    switch (value) {
    case UiScale::Compact: return "compact";
    case UiScale::Standard: return "standard";
    case UiScale::Large: return "large";
    }
    return "standard";
}

Settings Settings::load(const std::filesystem::path& file_path) {
    Settings result;
    std::ifstream input(file_path);
    if (!input) {
        return result;
    }

    std::string line;
    while (std::getline(input, line)) {
        const auto separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        const std::string key = line.substr(0, separator);
        const std::string value = line.substr(separator + 1);

        if (key == "fullscreen") {
            result.fullscreen = parse_bool(value, result.fullscreen);
        } else if (key == "vsync") {
            result.vsync = parse_bool(value, result.vsync);
        } else if (key == "graphics_quality") {
            result.graphics_quality = parse_quality(value);
        } else if (key == "ui_scale") {
            result.ui_scale = parse_ui_scale(value);
        } else if (key == "show_fps") {
            result.show_fps = parse_bool(value, result.show_fps);
        }
    }

    return result;
}

bool Settings::save(const std::filesystem::path& file_path) const {
    std::error_code error;
    const auto parent = file_path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, error);
        if (error) {
            return false;
        }
    }

    auto temporary_path = file_path;
    temporary_path += ".tmp";

    {
        std::ofstream output(temporary_path, std::ios::trunc);
        if (!output) {
            return false;
        }

        output << "fullscreen=" << (fullscreen ? "true" : "false") << '\n'
               << "vsync=" << (vsync ? "true" : "false") << '\n'
               << "graphics_quality=" << to_string(graphics_quality) << '\n'
               << "ui_scale=" << to_string(ui_scale) << '\n'
               << "show_fps=" << (show_fps ? "true" : "false") << '\n';

        if (!output.good()) {
            return false;
        }
    }

    std::filesystem::rename(temporary_path, file_path, error);
    if (!error) {
        return true;
    }

    // Windows does not replace an existing destination during rename.
    error.clear();
    std::filesystem::remove(file_path, error);
    error.clear();
    std::filesystem::rename(temporary_path, file_path, error);
    if (error) {
        std::filesystem::remove(temporary_path, error);
        return false;
    }

    return true;
}

} // namespace runway::settings
