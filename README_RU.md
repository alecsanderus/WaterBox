# WaterBox

**Русский** | [English](README.md)

WaterBox — 2D песочница с физикой частиц, написанная на C++20 и SDL3. Проект работает на Windows, Linux и Android.

## Возможности

- Сеточная симуляция твёрдых тел и жидкостей
- Гравитация, плотность, трение.
- Реалистичное поведение жидкостей
- Инструменты редактирования поля (рисование, перемещение и тд)
- Поддержка мыши, клавиатуры и сенсорного ввода SDL
- Сборка для Windows, Linux, Android
- Конфигурация материалов и категорий через JSON


## Сборка на Linux

```bash
git clone --recursive https://github.com/alecsanderus/WaterBox.git
cd WaterBox

cmake --preset linux-debug
cmake --build out/build/linux-debug
```
Для Release используйте preset `linux-release`.

Запуск:

```bash
./out/build/linux-debug/WaterBox/WaterBox
```

Если локально уже клонированный репозиторий не содержит подмодулей:

```bash
git submodule update --init --recursive
```

Для Ubuntu/Debian системные зависимости для сборки можно установить так:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake ninja-build pkg-config \
  libgl-dev libegl-dev libwayland-dev libxkbcommon-dev \
  libx11-dev libxrandr-dev libxcursor-dev libxi-dev libxtst-dev \
  libxinerama-dev libxss-dev libxfixes-dev libxrender-dev \
  libdbus-1-dev libudev-dev libdrm-dev libgbm-dev \
  libpulse-dev libpipewire-0.3-dev libasound2-dev
```

Проект требует CMake 4.0 или новее.

## Сборка на Windows

Требуется CMake, Ninja и компилятор MSVC. Сборку рекомендуется запускать из Visual Studio Developer Command Prompt или вручную из самой vs.

```powershell
git clone --recursive https://github.com/alecsanderus/WaterBox.git
cd WaterBox

cmake --preset x64-debug
cmake --build out/build/x64-debug --config Debug
```

Для Release используйте preset `x64-release`. Доступны также presets `x86-debug` и `x86-release`.

## Сборка для Android

Для Android-сборки нужны Android SDK, Android NDK и JDK 21:

```bash
cd android
./gradlew assembleDebug
```


## Лицензия

Проект распространяется по лицензии [GNU LGPL v3](LICENSE.txt).
