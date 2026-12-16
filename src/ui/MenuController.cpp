#include "runway/ui/MenuController.hpp"

#include "runway/ui/MenuLayout.hpp"

namespace runway::ui {

UiAction MenuController::click(float x, float y, settings::Settings& current) {
    using namespace layout;

    switch (screen_) {
    case Screen::MainMenu:
        if (new_campaign.contains(x, y)) {
            screen_ = Screen::CampaignPreview;
        } else if (settings_button.contains(x, y)) {
            screen_ = Screen::Settings;
        } else if (exit.contains(x, y)) {
            screen_ = Screen::QuitConfirmation;
        }
        return UiAction::None;

    case Screen::Settings:
        if (settings_back.contains(x, y)) {
            screen_ = Screen::MainMenu;
            return UiAction::None;
        }
        if (settings_reset.contains(x, y)) {
            current = settings::Settings{};
            return UiAction::SettingsChanged;
        }
        if (setting_fullscreen.contains(x, y)) {
            current.fullscreen = !current.fullscreen;
            return UiAction::SettingsChanged;
        }
        if (setting_vsync.contains(x, y)) {
            current.vsync = !current.vsync;
            return UiAction::SettingsChanged;
        }
        if (setting_quality.contains(x, y)) {
            switch (current.graphics_quality) {
            case settings::GraphicsQuality::Low:
                current.graphics_quality = settings::GraphicsQuality::Balanced;
                break;
            case settings::GraphicsQuality::Balanced:
                current.graphics_quality = settings::GraphicsQuality::High;
                break;
            case settings::GraphicsQuality::High:
                current.graphics_quality = settings::GraphicsQuality::Low;
                break;
            }
            return UiAction::SettingsChanged;
        }
        if (setting_ui_scale.contains(x, y)) {
            switch (current.ui_scale) {
            case settings::UiScale::Compact:
                current.ui_scale = settings::UiScale::Standard;
                break;
            case settings::UiScale::Standard:
                current.ui_scale = settings::UiScale::Large;
                break;
            case settings::UiScale::Large:
                current.ui_scale = settings::UiScale::Compact;
                break;
            }
            return UiAction::SettingsChanged;
        }
        if (setting_fps.contains(x, y)) {
            current.show_fps = !current.show_fps;
            return UiAction::SettingsChanged;
        }
        return UiAction::None;

    case Screen::CampaignPreview:
        if (campaign_back.contains(x, y)) {
            screen_ = Screen::MainMenu;
        }
        return UiAction::None;

    case Screen::QuitConfirmation:
        if (quit_confirm.contains(x, y)) {
            return UiAction::QuitRequested;
        }
        if (quit_cancel.contains(x, y)) {
            screen_ = Screen::MainMenu;
        }
        return UiAction::None;
    }

    return UiAction::None;
}

void MenuController::press_escape() noexcept {
    switch (screen_) {
    case Screen::MainMenu:
        screen_ = Screen::QuitConfirmation;
        break;
    case Screen::Settings:
    case Screen::CampaignPreview:
    case Screen::QuitConfirmation:
        screen_ = Screen::MainMenu;
        break;
    }
}

void MenuController::press_enter() noexcept {
    if (screen_ == Screen::QuitConfirmation) {
        return;
    }
    if (screen_ == Screen::MainMenu) {
        screen_ = Screen::CampaignPreview;
    }
}

} // namespace runway::ui
