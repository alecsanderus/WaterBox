# WaterBox

[Русский](README_RU.md) | **English**

WaterBox is a 2D particle sandbox written in C++20 and SDL3. It runs on Windows, Linux, and Android.

## Features

- Grid-based simulation for solids and liquids
- Gravity, density, and friction
- Realistic liquid behavior
- Field editing tools, including drawing and movement
- Mouse, keyboard, and SDL touch input
- Builds for Windows, Linux, and Android
- Material and category configuration through JSON

## Building on Linux

```bash
git clone --recursive https://github.com/alecsanderus/WaterBox.git
cd WaterBox

cmake --preset linux-debug
cmake --build out/build/linux-debug
```

For a Release build, use the `linux-release` preset.

Run the application:

```bash
./out/build/linux-debug/WaterBox/WaterBox
```


If the repository was cloned without submodules:

```bash
git submodule update --init --recursive
```

On Ubuntu/Debian, install the build dependencies with:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake ninja-build pkg-config \
  libgl-dev libegl-dev libwayland-dev libxkbcommon-dev \
  libx11-dev libxrandr-dev libxcursor-dev libxi-dev libxtst-dev \
  libxinerama-dev libxss-dev libxfixes-dev libxrender-dev \
  libdbus-1-dev libudev-dev libdrm-dev libgbm-dev \
  libpulse-dev libpipewire-0.3-dev libasound2-dev
```

The project requires CMake 4.0 or newer.

## Building on Windows

MSVC, Ninja and CMake are required. The build can be started from the Visual Studio Developer Command Prompt or from Visual Studio.

```powershell
git clone --recursive https://github.com/alecsanderus/WaterBox.git
cd WaterBox

cmake --preset x64-debug
cmake --build out/build/x64-debug --config Debug
```

For a Release build, use the `x64-release` preset. The `x86-debug` and `x86-release` presets are also available.

## Building for Android

Android builds require Android SDK, Android NDK, and JDK 21:

```bash
cd android
./gradlew assembleDebug
```

## License

This project is licensed under [GNU LGPL v3](LICENSE.txt).
