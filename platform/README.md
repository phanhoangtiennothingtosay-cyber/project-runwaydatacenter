# Platform Adapters

SDL3 is the selected cross-platform platform and multimedia layer.

## Native application

Current native application responsibilities:
- Window and application lifecycle
- Event processing
- Mouse and touch input
- VSync and fullscreen control
- Application settings storage

The game simulation and settings model remain separate from SDL-specific code. The 2D menu is rendered through SDL_Renderer; this does not lock the future 3D renderer to SDL_Renderer.

## Android — first release target

The Android host project lives in `platform/android/`. It uses the upstream SDL 3.4.22 Java Activity/JNI shim and builds the root CMake project as ARM64 shared libraries.

- Package ID: `com.runway.datacenter`
- Minimum API: 21
- Compile SDK: 36
- ABI: `arm64-v8a`
- NDK: 29.0.14206865
- Gradle: 8.14.3
- Android Gradle Plugin: 8.13.2

Build instructions and validation boundaries are documented in [platform/android/README.md](android/README.md).

The Android project is an APK build host, not a separate copy of the game logic. It links the same portable settings, menu state, renderer and simulation modules as the native target.

## Future rendering path

- SDL_Renderer: current 2D menu and UI foundation.
- OpenGL ES: broad-compatibility 3D backend candidate for Android.
- Vulkan: optional 3D backend after runtime capability checks.
- SDL_GPU: optional backend where device/driver support is adequate; do not assume broad availability on Android.
- Metal: future iOS backend.

References:
- https://wiki.libsdl.org/SDL3/README-android
- https://wiki.libsdl.org/SDL3/FAQDevelopment
- https://wiki.libsdl.org/SDL3/CategoryGPU
