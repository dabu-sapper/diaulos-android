# diaulos
PC and Android port of Pokémon Stadium 2 with Transfer Pak support and enhancements.

## Debug aids

`PORT_BOOT_SCENE=<spec>` boots straight into a scene for replays and routes: see [docs/BOOT_SCENE.md](docs/BOOT_SCENE.md).

## Enhancements

- **Order queueing:** Queue a command during turn resolution.
- **Hue choice:** Pick a Pokémon's colour with L / R, the stick or Z on its card before a battle.

## Android

The ARM64 app requires Android 10 or newer and OpenGL ES 3. Initialize the submodules and install JDK 21,
Android SDK 36, NDK 29.0.14206865 and CMake 3.31.6. With the SDK on PATH and ANDROID_HOME set, run

```sh
cd android
./gradlew assembleDebug
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

The handheld launcher rotates between both landscape orientations. Select **Load ROM** and choose your own
Stadium 2 (USA) ROM. The picker copies selected files into the app's storage. Back up saves before uninstalling.
The Android workflow builds an unsigned release APK and archives native symbols separately. For an installable
local test build, use the debug command above.
