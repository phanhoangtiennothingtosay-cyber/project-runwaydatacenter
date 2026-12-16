#include "runway/core/SimulationClock.hpp"
#include "runway/settings/Settings.hpp"
#include "runway/simulation/Simulation.hpp"
#include "runway/ui/MenuController.hpp"
#include "runway/ui/MenuLayout.hpp"

#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_clock_advances_fixed_steps() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{100});

    require(batch.steps == 5U, "100 ms should produce five 60 Hz steps, capped at five");
    require(batch.interpolation_alpha >= 0.0, "Interpolation alpha must not be negative");
    require(batch.interpolation_alpha < 1.0, "Interpolation alpha must be below one");
}

void test_clock_ignores_negative_elapsed_time() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{-10});

    require(batch.steps == 0U, "Negative elapsed time must not advance simulation");
    require(batch.interpolation_alpha == 0.0, "Negative elapsed time must leave no accumulator");
}

void test_simulation_counts_ticks() {
    runway::simulation::Simulation simulation;
    simulation.advance(std::chrono::milliseconds{50});

    require(simulation.tick_count() == 3U, "50 ms should advance three 60 Hz ticks");
}

void test_settings_round_trip() {
    const auto path = std::filesystem::temp_directory_path() /
        "project-runway-settings-test" / "settings.cfg";

    std::error_code error;
    std::filesystem::remove_all(path.parent_path(), error);

    runway::settings::Settings original;
    original.fullscreen = true;
    original.vsync = false;
    original.graphics_quality = runway::settings::GraphicsQuality::High;
    original.ui_scale = runway::settings::UiScale::Large;
    original.show_fps = false;

    require(original.save(path), "Settings should save to a writable path");

    const auto loaded = runway::settings::Settings::load(path);
    require(loaded.fullscreen, "Fullscreen should survive settings round trip");
    require(!loaded.vsync, "VSync should survive settings round trip");
    require(loaded.graphics_quality == runway::settings::GraphicsQuality::High,
            "Graphics quality should survive settings round trip");
    require(loaded.ui_scale == runway::settings::UiScale::Large,
            "UI scale should survive settings round trip");
    require(!loaded.show_fps, "FPS visibility should survive settings round trip");

    std::filesystem::remove_all(path.parent_path(), error);
}

void test_menu_navigation_and_settings() {
    using namespace runway;

    ui::MenuController menu;
    settings::Settings current;

    require(menu.screen() == ui::Screen::MainMenu, "Menu should start on main screen");

    menu.click(
        ui::layout::settings_button.x + 10.0F,
        ui::layout::settings_button.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::Settings, "Settings button should open settings");

    const auto action = menu.click(
        ui::layout::setting_vsync.x + 20.0F,
        ui::layout::setting_vsync.y + 20.0F,
        current
    );
    require(action == ui::UiAction::SettingsChanged, "Changing VSync should request apply/save");
    require(!current.vsync, "VSync setting should toggle");

    menu.click(
        ui::layout::settings_reset.x + 10.0F,
        ui::layout::settings_reset.y + 10.0F,
        current
    );
    require(current.vsync, "Restore defaults should restore VSync");

    menu.click(
        ui::layout::settings_back.x + 10.0F,
        ui::layout::settings_back.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::MainMenu, "Back should return to main menu");

    menu.click(
        ui::layout::new_campaign.x + 10.0F,
        ui::layout::new_campaign.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::CampaignPreview,
            "New campaign should open the campaign preview");
}

} // namespace

int main() {
    try {
        test_clock_advances_fixed_steps();
        test_clock_ignores_negative_elapsed_time();
        test_simulation_counts_ticks();
        test_settings_round_trip();
        test_menu_navigation_and_settings();
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All Project Runway unit tests passed.\n";
    return 0;
}
