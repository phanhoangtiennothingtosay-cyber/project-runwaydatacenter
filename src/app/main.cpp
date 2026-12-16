#include "runway/presentation/MenuRenderer.hpp"
#include "runway/settings/Settings.hpp"
#include "runway/ui/MenuController.hpp"
#include "runway/ui/MenuLayout.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <chrono>
#include <filesystem>

namespace {

constexpr int initial_window_width = 1440;
constexpr int initial_window_height = 810;

void apply_settings(
    SDL_Window* window,
    SDL_Renderer* renderer,
    const runway::settings::Settings& settings
) {
    if (!SDL_SetWindowFullscreen(window, settings.fullscreen)) {
        SDL_Log("Could not apply fullscreen setting: %s", SDL_GetError());
    }

    if (!SDL_SetRenderVSync(renderer, settings.vsync ? 1 : 0)) {
        SDL_Log("Could not apply VSync setting: %s", SDL_GetError());
    }
}

std::filesystem::path settings_file_path() {
    char* preferences = SDL_GetPrefPath("ProjectRunway", "DataCenter");
    if (preferences == nullptr) {
        SDL_Log("Could not locate preferences directory: %s", SDL_GetError());
        return {};
    }

    const std::filesystem::path directory{preferences};
    SDL_free(preferences);
    return directory / "settings.cfg";
}

void handle_ui_action(
    runway::ui::UiAction action,
    SDL_Window* window,
    SDL_Renderer* renderer,
    const runway::settings::Settings& settings,
    const std::filesystem::path& settings_path,
    bool& running
) {
    if (action == runway::ui::UiAction::QuitRequested) {
        running = false;
    } else if (action == runway::ui::UiAction::SettingsChanged) {
        apply_settings(window, renderer, settings);
        if (!settings_path.empty() && !settings.save(settings_path)) {
            SDL_Log("Could not save settings.");
        }
    }
}

} // namespace

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return 1;
    }

    const std::filesystem::path settings_path = settings_file_path();
    runway::settings::Settings settings;
    if (!settings_path.empty()) {
        settings = runway::settings::Settings::load(settings_path);
    }

    SDL_Window* window = SDL_CreateWindow(
        "Project Runway: Data Center",
        initial_window_width,
        initial_window_height,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
    );
    if (window == nullptr) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    if (!SDL_SetRenderLogicalPresentation(
            renderer,
            static_cast<int>(runway::ui::layout::canvas_width),
            static_cast<int>(runway::ui::layout::canvas_height),
            SDL_LOGICAL_PRESENTATION_LETTERBOX
        )) {
        SDL_Log("Logical render layout failed: %s", SDL_GetError());
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    apply_settings(window, renderer, settings);

    runway::ui::MenuController menu;
    runway::presentation::MenuRenderer menu_renderer;
    bool running = true;

    using Clock = std::chrono::steady_clock;
    auto fps_window_start = Clock::now();
    int frames_in_window = 0;
    float frames_per_second = 0.0F;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                running = false;
                break;

            case SDL_EVENT_KEY_DOWN:
                if (!event.key.repeat && event.key.key == SDLK_ESCAPE) {
                    menu.press_escape();
                } else if (!event.key.repeat &&
                           (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER)) {
                    menu.press_enter();
                }
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    SDL_Event pointer_event = event;
                    if (SDL_ConvertEventToRenderCoordinates(renderer, &pointer_event)) {
                        const auto action = menu.click(
                            pointer_event.button.x,
                            pointer_event.button.y,
                            settings
                        );
                        handle_ui_action(action, window, renderer, settings, settings_path, running);
                    }
                }
                break;

            case SDL_EVENT_FINGER_DOWN: {
                SDL_Event pointer_event = event;
                if (SDL_ConvertEventToRenderCoordinates(renderer, &pointer_event)) {
                    const auto action = menu.click(
                        pointer_event.tfinger.x,
                        pointer_event.tfinger.y,
                        settings
                    );
                    handle_ui_action(action, window, renderer, settings, settings_path, running);
                }
                break;
            }

            default:
                break;
            }
        }

        const auto now = Clock::now();
        ++frames_in_window;
        const float elapsed = std::chrono::duration<float>(now - fps_window_start).count();
        if (elapsed >= 0.5F) {
            frames_per_second = static_cast<float>(frames_in_window) / elapsed;
            frames_in_window = 0;
            fps_window_start = now;
        }

        SDL_SetRenderDrawColor(renderer, 8, 16, 28, 255);
        SDL_RenderClear(renderer);
        menu_renderer.render(renderer, menu, settings, frames_per_second);

        if (!settings.vsync) {
            SDL_Delay(8);
        }
    }

    if (!settings_path.empty() && !settings.save(settings_path)) {
        SDL_Log("Could not save settings on shutdown.");
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
