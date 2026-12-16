# Platform Adapters

SDL3 is the selected cross-platform platform and multimedia layer.

Current native application responsibilities:
- Window and application lifecycle
- Event processing
- Mouse and touch input
- VSync and fullscreen control
- Application settings storage

The game simulation and settings model remain separate from SDL-specific code. The 2D menu is rendered through SDL_Renderer; this does not lock the future 3D renderer to SDL_Renderer.

## Android

Android is the first target and must be validated on both lower/mid-range and high-end devices. SDL3 provides Android integration, but an Android package still requires the SDL Android project/activity and Gradle/NDK packaging layer. The native desktop menu shell is not an APK.

## Future rendering path

- SDL_Renderer: current 2D menu and UI foundation.
- OpenGL ES: broad-compatibility 3D backend candidate for Android.
- Vulkan: optional 3D backend after runtime capability checks.
- SDL_GPU: optional backend where device/driver support is adequate; do not assume broad availability on Android.
- Metal: future iOS backend.

References:
- https://wiki.libsdl.org/SDL3/FAQDevelopment
- https://wiki.libsdl.org/SDL3/CategoryGPU
- https://github.com/libsdl-org/SDL/blob/main/docs/README-android.md
