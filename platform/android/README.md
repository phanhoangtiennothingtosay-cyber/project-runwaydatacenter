# Android application

This is the Android host for the SDL3 game shell.

## Targets

- Package ID: `com.runway.datacenter`
- ABI: `arm64-v8a`
- Minimum Android API: 21
- Compile SDK: 36
- NDK: 29.0.14206865
- SDL: 3.4.22 (pinned by the root CMake project)
- Gradle: 8.14.3
- Android Gradle Plugin: 8.13.2

The app uses the upstream SDL 3.4.22 Java Activity/JNI shim under `app/src/main/java/org/libsdl/app`. The upstream SDL license is preserved in `SDL-LICENSE.txt`.

The root CMake project builds two shared objects on Android:

- `libSDL3.so`, loaded by SDLActivity.
- `libmain.so`, which exports `SDL_main` and contains the game.

The simulation, settings, menu controller and renderer are still separate native modules. Android lifecycle and the SDL bridge remain outside the simulation core.

## Build a debug APK

Install Android SDK platform 36, build tools 36.0.0, NDK 29.0.14206865, CMake 3.22.1, JDK 21, and Gradle 8.14.3. Then run from the repository root:

```bash
gradle -p platform/android --no-daemon assembleDebug
```

APK output:

```text
platform/android/app/build/outputs/apk/debug/app-debug.apk
```

The initial Android target is ARM64 only. Additional ABIs can be added after device coverage and package size are evaluated.

## Current validation boundary

CI run #9 successfully built and uploaded the ARM64 debug APK. The package was inspected and contains both `libSDL3.so` and `libmain.so` under `lib/arm64-v8a/`. A successful CI APK build verifies Android cross-compilation and packaging; it does not replace touch, pause/resume, back-button, surface-recreation and settings-persistence testing on a physical Android device.
