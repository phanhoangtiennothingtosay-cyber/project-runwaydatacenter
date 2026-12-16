# Platform Adapters

Platform-specific implementations live here. They may depend on portable core interfaces; portable core code must not depend on these adapters.

## Selected platform layer: SDL3

SDL3 is the selected cross-platform platform and multimedia layer.

Planned responsibilities:
- Application and window lifecycle integration
- Event handling and input abstraction
- Audio integration
- Graphics surface/context creation and presentation integration
- Platform capability discovery

SDL3 integration is selected architecturally but is not yet wired into the current CMake build.

## Rendering boundary

The game's 3D renderer remains a separate module behind `runway::presentation::IRenderer`.

- SDL_Renderer is SDL's 2D rendering API; it may be useful for UI and overlays.
- SDL_GPU is a lower-level GPU API with Vulkan, Direct3D 12, and Metal backends. Its Android support is limited by device/driver capabilities.
- OpenGL ES is the broad-compatibility baseline candidate for Android 3D rendering.
- Vulkan is an optional higher-performance backend after runtime capability checks and device validation.
- A future iOS path may use Metal.

Do not couple the simulation engine to SDL3 or any graphics API. Do not assume SDL_GPU/Vulkan is available on every Android device.

References:
- https://wiki.libsdl.org/SDL3/FAQDevelopment
- https://wiki.libsdl.org/SDL3/CategoryGPU
- https://wiki.libsdl.org/SDL3/SDL_HINT_RENDER_DRIVER

Initial target: Android. Future target: iOS, subject to a separate implementation phase.
