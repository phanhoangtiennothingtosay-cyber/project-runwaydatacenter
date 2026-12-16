#pragma once

namespace runway::ui::layout {

struct Rect {
    float x{};
    float y{};
    float width{};
    float height{};

    [[nodiscard]] bool contains(float point_x, float point_y) const noexcept {
        return point_x >= x && point_x <= x + width &&
               point_y >= y && point_y <= y + height;
    }
};

inline constexpr float canvas_width = 1600.0F;
inline constexpr float canvas_height = 900.0F;

inline constexpr Rect new_campaign{112.0F, 370.0F, 500.0F, 78.0F};
inline constexpr Rect load_campaign{112.0F, 470.0F, 500.0F, 78.0F};
inline constexpr Rect settings_button{112.0F, 570.0F, 500.0F, 78.0F};
inline constexpr Rect exit{112.0F, 670.0F, 500.0F, 78.0F};

inline constexpr Rect setting_fullscreen{160.0F, 210.0F, 1280.0F, 82.0F};
inline constexpr Rect setting_vsync{160.0F, 318.0F, 1280.0F, 82.0F};
inline constexpr Rect setting_quality{160.0F, 426.0F, 1280.0F, 82.0F};
inline constexpr Rect setting_ui_scale{160.0F, 534.0F, 1280.0F, 82.0F};
inline constexpr Rect setting_fps{160.0F, 642.0F, 1280.0F, 82.0F};
inline constexpr Rect settings_back{160.0F, 770.0F, 260.0F, 70.0F};
inline constexpr Rect settings_reset{1180.0F, 770.0F, 260.0F, 70.0F};

inline constexpr Rect campaign_back{112.0F, 760.0F, 300.0F, 70.0F};
inline constexpr Rect quit_confirm{820.0F, 510.0F, 280.0F, 72.0F};
inline constexpr Rect quit_cancel{510.0F, 510.0F, 280.0F, 72.0F};

} // namespace runway::ui::layout
