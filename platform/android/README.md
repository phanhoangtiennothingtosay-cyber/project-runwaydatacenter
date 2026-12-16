# Android Platform Layer

Android is the first target, but this directory is intentionally only a boundary marker in the initial scaffold.

Planned responsibilities:
- Android application lifecycle and activity integration
- Native window and input adaptation
- Device capability and performance-tier detection
- Asset access and app-private storage
- Renderer/backend integration

Keep Android/JNI headers out of `include/runway/core` and all portable simulation modules.

The Android packaging approach and graphics backend have not yet been selected. Do not treat this directory as a buildable Android app yet.
