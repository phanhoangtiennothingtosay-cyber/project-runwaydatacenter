#pragma once

namespace runway::presentation {

// Backend-neutral renderer contract.
// Concrete implementations may use SDL3 integration with OpenGL ES, Vulkan,
// SDL_GPU, or another validated backend. SDL3 itself belongs in platform/
// presentation adapters, never in the simulation core.
//
// Implementations consume presentation data and must not own or mutate
// simulation/business state.
class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void begin_frame() = 0;
    virtual void render_frame() = 0;
    virtual void end_frame() = 0;
};

} // namespace runway::presentation
