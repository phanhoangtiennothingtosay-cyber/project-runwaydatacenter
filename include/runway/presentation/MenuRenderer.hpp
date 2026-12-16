#pragma once

#include "runway/settings/Settings.hpp"
#include "runway/ui/MenuController.hpp"

#include <SDL3/SDL.h>

namespace runway::presentation {

class MenuRenderer {
public:
    void render(
        SDL_Renderer* renderer,
        const ui::MenuController& menu,
        const settings::Settings& settings,
        float frames_per_second
    ) const;

private:
    void render_main_menu(SDL_Renderer* renderer) const;
    void render_settings(SDL_Renderer* renderer, const settings::Settings& settings) const;
    void render_campaign_preview(SDL_Renderer* renderer) const;
    void render_quit_confirmation(SDL_Renderer* renderer) const;
};

} // namespace runway::presentation
