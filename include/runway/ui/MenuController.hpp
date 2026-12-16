#pragma once

#include "runway/settings/Settings.hpp"

namespace runway::ui {

enum class Screen {
    MainMenu,
    Settings,
    CampaignPreview,
    QuitConfirmation
};

enum class UiAction {
    None,
    SettingsChanged,
    QuitRequested
};

class MenuController {
public:
    [[nodiscard]] Screen screen() const noexcept { return screen_; }

    UiAction click(float x, float y, settings::Settings& settings);
    void press_escape() noexcept;
    void press_enter() noexcept;

private:
    Screen screen_{Screen::MainMenu};
};

} // namespace runway::ui
