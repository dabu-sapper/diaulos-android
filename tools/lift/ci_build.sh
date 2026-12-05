#!/bin/sh
# Builds what tools/lift/regen_all.sh reads (the game, port and libultraship libraries) on a GitHub Ubuntu 24.04 runner,
# for .github/workflows/lift-tables.yml. No ROM is involved. SDL3 is not packaged for 24.04: built from git into
# $SDL3_PREFIX (cached by the workflow), without X11/Wayland: the regen only needs the libraries, never a window. The final link may fail while the tables are stale; the libraries are enough.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
sudo apt-get update -qq
sudo apt-get install -y -qq clang lld ninja-build ccache libglew-dev libzip-dev zipcmp zipmerge ziptool nlohmann-json3-dev \
    libspdlog-dev libtinyxml2-dev libgles-dev libegl-dev libpng-dev libbz2-dev libclang-common-18-dev >/dev/null
if [ ! -f "$SDL3_PREFIX/lib/cmake/SDL3/SDL3Config.cmake" ]; then
    git clone -q --depth 1 -b release-3.2.x https://github.com/libsdl-org/SDL "$RUNNER_TEMP/sdl3"
    cmake -S "$RUNNER_TEMP/sdl3" -B "$RUNNER_TEMP/sdl3/build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_C_COMPILER=clang \
        -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_UNIX_CONSOLE_BUILD=ON -DCMAKE_INSTALL_PREFIX="$SDL3_PREFIX" >/dev/null
    cmake --build "$RUNNER_TEMP/sdl3/build" >/dev/null
    cmake --install "$RUNNER_TEMP/sdl3/build" >/dev/null
fi
# clang only, like every supported build (docs/BUILDING.md): the tables depend on which symbols the compiler keeps
cmake -S "$root" -B "$root/build" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH="$SDL3_PREFIX" \
    -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
    -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache >/dev/null
ninja -C "$root/build" -k 0 diaulos >"$RUNNER_TEMP/ninja.log" 2>&1 || {
    echo "::notice::the link failed (expected while the tables are stale); the libraries are what the regen reads"
    grep -E '^FAILED' "$RUNNER_TEMP/ninja.log" | head -20 || true; grep -E 'undefined reference|error:' "$RUNNER_TEMP/ninja.log" | head -20 || true; }
for lib in libdiaulos_game.a libport_os.a libultraship/src/libultraship.a libultraship/libImGui.a; do
    test -f "$root/build/$lib" || { echo "::error::build/$lib was not built"; tail -50 "$RUNNER_TEMP/ninja.log"; exit 1; }
done
