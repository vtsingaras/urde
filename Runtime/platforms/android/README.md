# Metaforce for Android

This directory contains the Android port of Metaforce, a reverse-engineered native reimplementation of Metroid Prime.

## Features

- **Native Performance**: Runs natively on Android devices via NDK
- **Controller Support**: Full gamepad/controller support with button mapping
- **Graphics APIs**: Supports Vulkan and OpenGL ES 3.1
- **Flexible Settings**: Customizable graphics, audio, and control settings
- **Simple Setup**: Just need an Android device and a Metroid Prime ISO

## Requirements

- **Android Device**: Android 7.0 (API 24) or higher
- **Architecture**: ARM64 (arm64-v8a) or ARMv7 (armeabi-v7a)
- **Graphics**: Vulkan 1.1+ support recommended (falls back to OpenGL ES 3.1)
- **Storage**: ~2GB free space for game files
- **Input**: Touchscreen or compatible game controller

## Building from Source

### Prerequisites

1. **Android Studio** (or Android SDK + NDK separately)
2. **Android NDK**: Version 26.1.10909125
3. **Java Development Kit**: JDK 17
4. **CMake**: 3.22.1 or later
5. **Ninja**: Build system

### Build Steps

#### Using Android Studio

1. Open Android Studio
2. Select "Open an Existing Project"
3. Navigate to `Runtime/platforms/android`
4. Wait for Gradle sync to complete
5. Build > Make Project
6. Build > Build Bundle(s) / APK(s) > Build APK(s)

#### Using Command Line

```bash
# Set environment variables
export ANDROID_HOME=/path/to/android/sdk
export ANDROID_NDK=$ANDROID_HOME/ndk/26.1.10909125

# Navigate to Android project
cd Runtime/platforms/android

# Build APK (both ARM64 and ARMv7)
./gradlew assembleRelease

# Build for specific architecture
./gradlew assembleRelease -PANDROID_ABI=arm64-v8a
```

The APK will be generated at:
`app/build/outputs/apk/release/app-release.apk`

### Installing the APK

```bash
# Install via adb
adb install app/build/outputs/apk/release/app-release.apk

# Or copy to device and install manually
```

## Usage

1. **Launch the app** on your Android device
2. **Select ISO**: Tap "Select Game ISO" and browse to your Metroid Prime ISO file
3. **Configure Settings**: (Optional) Tap "Settings" to adjust graphics, audio, and controls
4. **Start Game**: Tap "Start Game" to begin playing

### Supported ISOs

- Metroid Prime (NTSC, PAL)
- Metroid Prime 2: Echoes (NTSC, PAL)
- Metroid Prime 3: Corruption (NTSC, PAL)

## Controller Support

The Android version supports:
- **Xbox Controllers** (Xbox One, Xbox Series X/S)
- **PlayStation Controllers** (DualShock 4, DualSense)
- **Generic HID Gamepads**
- **On-screen touch controls** (coming soon)

### Button Mappings

Default GameCube-style mappings:
- **A Button**: Jump/Accept
- **B Button**: Shoot/Cancel
- **X Button**: Missiles
- **Y Button**: Morph Ball
- **L/R Triggers**: Aim lock/free aim
- **Left Stick**: Movement
- **Right Stick**: Camera
- **D-Pad**: Visor/Beam selection
- **Start**: Pause menu

## Settings

### Graphics
- **Graphics API**: Choose between Vulkan (recommended) or OpenGL ES
- **Resolution Scale**: 50%-200% internal resolution
- **MSAA**: Anti-aliasing (1x, 2x, 4x, 8x)

### Audio
- **Volume**: 0-100%

### Controls
- **Vibration**: Enable/disable controller rumble
- **Controller Configuration**: Button remapping (coming soon)

### Game
- **Developer Mode**: Enable debug features and console

## Troubleshooting

### App Crashes on Launch
- Ensure your device meets minimum requirements
- Check that ISO file is valid and accessible
- Try lowering graphics settings

### Poor Performance
- Lower resolution scale to 75% or 50%
- Disable MSAA
- Close background apps
- Ensure device isn't thermal throttling

### Controller Not Working
- Check that controller is properly paired via Bluetooth
- Enable controller vibration in settings
- Try reconnecting the controller

### Storage Access Issues
- Grant storage permissions when prompted
- Use Android's built-in file picker (Storage Access Framework)
- ISO files can be on internal storage or SD card

## Development

### Project Structure

```
Runtime/platforms/android/
├── app/
│   ├── build.gradle          # App-level Gradle config
│   └── proguard-rules.pro    # ProGuard rules
├── build.gradle              # Project-level Gradle config
├── settings.gradle           # Gradle settings
├── gradle.properties         # Gradle properties
├── AndroidManifest.xml       # App manifest
├── java/                     # Java source code
│   └── org/axiodl/metaforce/
│       ├── LauncherActivity.java
│       ├── GameActivity.java
│       ├── SettingsActivity.java
│       └── UriHelper.java
├── res/                      # Android resources
│   ├── layout/              # UI layouts
│   ├── values/              # Strings, colors, styles
│   ├── xml/                 # Preferences, file paths
│   └── drawable/            # Icons and images
├── CAndroidController.hpp    # Native controller implementation
├── CAndroidController.cpp
└── MetaforceAndroid.cpp     # JNI bridge and native entry point
```

### Building Debug Version

```bash
./gradlew assembleDebug
adb install app/build/outputs/apk/debug/app-debug.apk

# View logs
adb logcat | grep Metaforce
```

### Architecture Notes

- **Native Library**: `libmetaforce.so` contains the C++ game engine
- **JNI Bridge**: `MetaforceAndroid.cpp` handles Java ↔ C++ communication
- **Controller Input**: Forwarded from Java InputEvent to native CAndroidController
- **File Access**: Uses Android SAF (Storage Access Framework) via content:// URIs

## Known Issues

- Touch controls not yet implemented (controller required)
- Some advanced graphics features may not work on all devices
- ISO loading may be slow on first launch (shader compilation)

## Credits

- **Metaforce Team**: Original engine developers
- **AxioDL**: Project maintainers
- **Android Port**: AI-assisted development

## License

See the main Metaforce LICENSE file for details.

## Support

For issues specific to the Android port:
1. Check existing GitHub issues
2. Include device model, Android version, and log output
3. Specify ISO version being used

For general Metaforce questions, see the main project README.
