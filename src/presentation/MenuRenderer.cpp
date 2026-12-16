#include "runway/presentation/MenuRenderer.hpp"

#include "runway/presentation/BitmapFont.hpp"
#include "runway/ui/MenuLayout.hpp"

#include <algorithm>
#include <array>
#include <string>

namespace runway::presentation {
namespace {

constexpr SDL_Color background{8, 16, 28, 255};
constexpr SDL_Color panel{15, 29, 45, 255};
constexpr SDL_Color panel_light{22, 42, 60, 255};
constexpr SDL_Color line{37, 67, 83, 255};
constexpr SDL_Color muted{113, 143, 158, 255};
constexpr SDL_Color text{222, 239, 242, 255};
constexpr SDL_Color accent{50, 220, 190, 255};
constexpr SDL_Color accent_dark{15, 104, 104, 255};
constexpr SDL_Color warning{255, 184, 92, 255};

void set_color(SDL_Renderer* renderer, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
}

void fill(SDL_Renderer* renderer, float x, float y, float width, float height, SDL_Color color) {
    set_color(renderer, color);
    const SDL_FRect rectangle{x, y, width, height};
    SDL_RenderFillRect(renderer, &rectangle);
}

void outline(SDL_Renderer* renderer, float x, float y, float width, float height, SDL_Color color) {
    set_color(renderer, color);
    const SDL_FRect rectangle{x, y, width, height};
    SDL_RenderRect(renderer, &rectangle);
}

void line_segment(SDL_Renderer* renderer, float x1, float y1, float x2, float y2, SDL_Color color) {
    set_color(renderer, color);
    SDL_RenderLine(renderer, x1, y1, x2, y2);
}

void label(SDL_Renderer* renderer, std::string_view value, float x, float y, int scale, SDL_Color color = text) {
    draw_bitmap_text(renderer, value, x, y, scale, color);
}

float text_width(std::string_view value, int scale) {
    return static_cast<float>(value.size() * static_cast<std::size_t>(6 * scale));
}

void center_label(SDL_Renderer* renderer, std::string_view value, float center_x, float y, int scale, SDL_Color color = text) {
    label(renderer, value, center_x - text_width(value, scale) * 0.5F, y, scale, color);
}

void draw_button(
    SDL_Renderer* renderer,
    const ui::layout::Rect& bounds,
    std::string_view caption,
    bool enabled = true,
    bool primary = false
) {
    const SDL_Color base = enabled
        ? (primary ? accent_dark : panel_light)
        : SDL_Color{17, 27, 38, 255};
    const SDL_Color border = enabled
        ? (primary ? accent : line)
        : SDL_Color{34, 47, 57, 255};

    fill(renderer, bounds.x, bounds.y, bounds.width, bounds.height, base);
    outline(renderer, bounds.x, bounds.y, bounds.width, bounds.height, border);
    label(renderer, caption, bounds.x + 28.0F, bounds.y + 28.0F, 3, enabled ? text : muted);

    if (primary) {
        fill(renderer, bounds.x, bounds.y, 5.0F, bounds.height, accent);
    }
}

void draw_toggle(SDL_Renderer* renderer, float x, float y, bool enabled) {
    const SDL_Color color = enabled ? accent_dark : SDL_Color{38, 49, 60, 255};
    fill(renderer, x, y, 150.0F, 44.0F, color);
    outline(renderer, x, y, 150.0F, 44.0F, enabled ? accent : line);
    label(renderer, enabled ? "ON" : "OFF", x + 51.0F, y + 16.0F, 2, text);
}

void draw_setting_row(SDL_Renderer* renderer, const ui::layout::Rect& bounds, std::string_view title, std::string_view description) {
    fill(renderer, bounds.x, bounds.y, bounds.width, bounds.height, panel);
    outline(renderer, bounds.x, bounds.y, bounds.width, bounds.height, line);
    label(renderer, title, bounds.x + 30.0F, bounds.y + 18.0F, 3, text);
    label(renderer, description, bounds.x + 30.0F, bounds.y + 54.0F, 1, muted);
}

void draw_segmented(
    SDL_Renderer* renderer,
    float x,
    float y,
    std::array<std::string_view, 3> names,
    int selected
) {
    constexpr float width = 150.0F;
    constexpr float gap = 8.0F;

    for (int index = 0; index < 3; ++index) {
        const float item_x = x + static_cast<float>(index) * (width + gap);
        const bool active = index == selected;
        fill(renderer, item_x, y, width, 44.0F, active ? accent_dark : panel_light);
        outline(renderer, item_x, y, width, 44.0F, active ? accent : line);
        center_label(renderer, names[static_cast<std::size_t>(index)], item_x + width * 0.5F, y + 16.0F, 2);
    }
}

void draw_background(SDL_Renderer* renderer) {
    fill(renderer, 0.0F, 0.0F, ui::layout::canvas_width, ui::layout::canvas_height, background);

    for (int x = 0; x <= 1600; x += 80) {
        line_segment(renderer, static_cast<float>(x), 0.0F, static_cast<float>(x), 900.0F,
                     SDL_Color{15, 29, 42, 255});
    }
    for (int y = 0; y <= 900; y += 80) {
        line_segment(renderer, 0.0F, static_cast<float>(y), 1600.0F, static_cast<float>(y),
                     SDL_Color{15, 29, 42, 255});
    }

    fill(renderer, 0.0F, 0.0F, 1600.0F, 7.0F, accent_dark);
    fill(renderer, 0.0F, 7.0F, 1600.0F, 2.0F, accent);
}

void draw_rack(SDL_Renderer* renderer, float x, float y, float width, float height, int variant) {
    fill(renderer, x, y, width, height, SDL_Color{13, 25, 38, 255});
    outline(renderer, x, y, width, height, SDL_Color{66, 103, 119, 255});
    fill(renderer, x + 10.0F, y + 12.0F, width - 20.0F, 9.0F, SDL_Color{31, 55, 70, 255});

    const float unit_height = (height - 42.0F) / 7.0F;
    for (int unit = 0; unit < 7; ++unit) {
        const float unit_y = y + 31.0F + static_cast<float>(unit) * unit_height;
        fill(renderer, x + 9.0F, unit_y, width - 18.0F, unit_height - 5.0F,
             SDL_Color{23, 43, 58, 255});
        fill(renderer, x + 17.0F, unit_y + 7.0F, width - 56.0F, 3.0F,
             SDL_Color{55, 84, 98, 255});
        const bool active = ((unit + variant) % 3) != 0;
        fill(renderer, x + width - 27.0F, unit_y + 6.0F, 5.0F, 5.0F,
             active ? accent : warning);
        fill(renderer, x + width - 17.0F, unit_y + 6.0F, 5.0F, 5.0F,
             (unit % 2) == 0 ? SDL_Color{67, 139, 188, 255} : muted);
    }
    fill(renderer, x + width * 0.5F - 12.0F, y + height + 7.0F, 24.0F, 4.0F, line);
}

void draw_dashboard(SDL_Renderer* renderer) {
    fill(renderer, 690.0F, 130.0F, 820.0F, 670.0F, SDL_Color{11, 23, 36, 255});
    outline(renderer, 690.0F, 130.0F, 820.0F, 670.0F, line);
    label(renderer, "FACILITY OVERVIEW", 735.0F, 170.0F, 3, text);
    label(renderer, "SIMULATED INFRASTRUCTURE", 735.0F, 210.0F, 2, muted);

    draw_rack(renderer, 760.0F, 330.0F, 105.0F, 340.0F, 0);
    draw_rack(renderer, 890.0F, 330.0F, 105.0F, 340.0F, 1);
    draw_rack(renderer, 1020.0F, 330.0F, 105.0F, 340.0F, 2);
    draw_rack(renderer, 1150.0F, 330.0F, 105.0F, 340.0F, 0);
    draw_rack(renderer, 1280.0F, 330.0F, 105.0F, 340.0F, 1);

    fill(renderer, 735.0F, 250.0F, 730.0F, 1.0F, line);
    label(renderer, "POWER", 745.0F, 270.0F, 2, muted);
    label(renderer, "COOLING", 970.0F, 270.0F, 2, muted);
    label(renderer, "NETWORK", 1210.0F, 270.0F, 2, muted);
    fill(renderer, 745.0F, 300.0F, 170.0F, 6.0F, accent_dark);
    fill(renderer, 970.0F, 300.0F, 170.0F, 6.0F, accent_dark);
    fill(renderer, 1210.0F, 300.0F, 170.0F, 6.0F, accent_dark);

    label(renderer, "BUILD", 745.0F, 725.0F, 2, muted);
    label(renderer, "CONNECT", 970.0F, 725.0F, 2, muted);
    label(renderer, "OPERATE", 1210.0F, 725.0F, 2, muted);
}

} // namespace

void MenuRenderer::render(
    SDL_Renderer* renderer,
    const ui::MenuController& menu,
    const settings::Settings& current,
    float frames_per_second
) const {
    if (renderer == nullptr) {
        return;
    }

    draw_background(renderer);

    switch (menu.screen()) {
    case ui::Screen::MainMenu:
        render_main_menu(renderer);
        break;
    case ui::Screen::Settings:
        render_settings(renderer, current);
        break;
    case ui::Screen::CampaignPreview:
        render_campaign_preview(renderer);
        break;
    case ui::Screen::QuitConfirmation:
        render_quit_confirmation(renderer);
        break;
    }

    if (current.show_fps) {
        const int fps = static_cast<int>(std::max(0.0F, frames_per_second));
        const std::string fps_label = "FPS " + std::to_string(fps);
        label(renderer, fps_label, 1450.0F, 32.0F, 2, muted);
    }

    SDL_RenderPresent(renderer);
}

void MenuRenderer::render_main_menu(SDL_Renderer* renderer) const {
    label(renderer, "PROJECT", 112.0F, 112.0F, 5, text);
    label(renderer, "RUNWAY", 112.0F, 166.0F, 8, accent);
    label(renderer, "DATA CENTER", 118.0F, 260.0F, 3, text);
    label(renderer, "BUILD THE INFRASTRUCTURE", 118.0F, 303.0F, 2, muted);
    line_segment(renderer, 112.0F, 340.0F, 612.0F, 340.0F, line);

    draw_button(renderer, ui::layout::new_campaign, "NEW CAMPAIGN", true, true);
    draw_button(renderer, ui::layout::load_campaign, "LOAD CAMPAIGN", false);
    draw_button(renderer, ui::layout::settings_button, "SETTINGS");
    draw_button(renderer, ui::layout::exit, "EXIT");

    draw_dashboard(renderer);
    label(renderer, "FROM A SINGLE SERVER TO A TECHNOLOGY EMPIRE", 112.0F, 812.0F, 2, muted);
    label(renderer, "ALPHA FOUNDATION  /  ANDROID FIRST  /  C++20 + SDL3", 112.0F, 850.0F, 1, muted);
    fill(renderer, 690.0F, 820.0F, 820.0F, 1.0F, line);
    label(renderer, "REVENUE IS OPTIONAL. ELECTRICITY BILLS ARE NOT.", 735.0F, 842.0F, 2, accent);
}

void MenuRenderer::render_settings(SDL_Renderer* renderer, const settings::Settings& current) const {
    label(renderer, "SETTINGS", 160.0F, 100.0F, 6, text);
    label(renderer, "ADAPT THE EXPERIENCE TO YOUR DEVICE", 164.0F, 160.0F, 2, muted);

    draw_setting_row(renderer, ui::layout::setting_fullscreen, "DISPLAY MODE", "WINDOWED OR FULLSCREEN");
    draw_toggle(renderer, 1230.0F, 229.0F, current.fullscreen);

    draw_setting_row(renderer, ui::layout::setting_vsync, "VERTICAL SYNC", "LIMIT PRESENTATION TO THE DISPLAY REFRESH");
    draw_toggle(renderer, 1230.0F, 337.0F, current.vsync);

    draw_setting_row(renderer, ui::layout::setting_quality, "GRAPHICS PRESET", "USED BY THE ADAPTIVE RENDERER WHEN 3D CONTENT IS ENABLED");
    int quality = 1;
    if (current.graphics_quality == settings::GraphicsQuality::Low) quality = 0;
    if (current.graphics_quality == settings::GraphicsQuality::High) quality = 2;
    draw_segmented(renderer, 900.0F, 445.0F, {"LOW", "BALANCED", "HIGH"}, quality);

    draw_setting_row(renderer, ui::layout::setting_ui_scale, "INTERFACE SCALE", "USED BY THE GAME HUD; THE MENU REMAINS RESPONSIVE");
    int scale = 1;
    if (current.ui_scale == settings::UiScale::Compact) scale = 0;
    if (current.ui_scale == settings::UiScale::Large) scale = 2;
    draw_segmented(renderer, 900.0F, 553.0F, {"COMPACT", "STANDARD", "LARGE"}, scale);

    draw_setting_row(renderer, ui::layout::setting_fps, "PERFORMANCE COUNTER", "SHOW THE CURRENT FRAME RATE");
    draw_toggle(renderer, 1230.0F, 661.0F, current.show_fps);

    draw_button(renderer, ui::layout::settings_back, "BACK");
    draw_button(renderer, ui::layout::settings_reset, "RESTORE DEFAULTS");
    label(renderer, "CHANGES ARE SAVED AUTOMATICALLY", 565.0F, 794.0F, 2, muted);
}

void MenuRenderer::render_campaign_preview(SDL_Renderer* renderer) const {
    label(renderer, "NEW CAMPAIGN", 112.0F, 130.0F, 6, text);
    label(renderer, "YOUR COMPANY STARTS WITH A PLAN", 116.0F, 195.0F, 2, accent);

    fill(renderer, 112.0F, 270.0F, 1375.0F, 380.0F, panel);
    outline(renderer, 112.0F, 270.0F, 1375.0F, 380.0F, line);
    label(renderer, "CAMPAIGN SETUP IS THE NEXT GAMEPLAY MILESTONE", 160.0F, 330.0F, 3, text);
    label(renderer, "THE MENU SHELL IS IN PLACE. COMPANY CREATION, START YEAR,", 160.0F, 410.0F, 2, muted);
    label(renderer, "SAVE SLOTS AND THE SIMULATION WORLD WILL BE CONNECTED", 160.0F, 450.0F, 2, muted);
    label(renderer, "AFTER THE MENU AND SETTINGS PASS IS VERIFIED.", 160.0F, 490.0F, 2, muted);
    label(renderer, "NO PLACEHOLDER CAMPAIGN WILL BE CREATED OR SAVED.", 160.0F, 570.0F, 2, warning);
    draw_button(renderer, ui::layout::campaign_back, "BACK TO MENU", true, true);
}

void MenuRenderer::render_quit_confirmation(SDL_Renderer* renderer) const {
    fill(renderer, 0.0F, 0.0F, 1600.0F, 900.0F, SDL_Color{5, 10, 18, 230});
    fill(renderer, 400.0F, 320.0F, 800.0F, 300.0F, panel);
    outline(renderer, 400.0F, 320.0F, 800.0F, 300.0F, accent_dark);
    center_label(renderer, "LEAVE THE DATA CENTER?", 800.0F, 390.0F, 4, text);
    center_label(renderer, "UNSAVED SETTINGS ARE WRITTEN AUTOMATICALLY.", 800.0F, 455.0F, 2, muted);
    draw_button(renderer, ui::layout::quit_cancel, "KEEP PLAYING");
    draw_button(renderer, ui::layout::quit_confirm, "EXIT GAME", true, true);
}

} // namespace runway::presentation
