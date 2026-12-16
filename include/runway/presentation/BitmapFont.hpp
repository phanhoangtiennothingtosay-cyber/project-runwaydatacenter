#pragma once

#include <SDL3/SDL.h>

#include <string_view>

namespace runway::presentation {

void draw_bitmap_text(
    SDL_Renderer* renderer,
    std::string_view text,
    float x,
    float y,
    int scale,
    SDL_Color color
);

} // namespace runway::presentation
