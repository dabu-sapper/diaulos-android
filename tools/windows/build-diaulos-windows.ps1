# Builds Diaulos on Windows with llvm-mingw (clang + lld + libc++) and vcpkg. See docs/BUILDING.md.
# The vcpkg dependencies go into a separate vcpkg_installed_llvm folder and are built by llvm-mingw's clang/libc++
# through the repo's cmake/vcpkg-triplets overlay, so GCC-built spdlog/fmt (libstdc++) can't reach the link.
# Safe to rerun: vcpkg skips packages already installed, CMake reuses build-win-llvm.
# Run from the diaulos checkout:  powershell -ExecutionPolicy Bypass -File tools\windows\build-diaulos-windows.ps1
param(
    [string]$LlvmMingw = $(if ($env:LLVM_MINGW) { $env:LLVM_MINGW } else { "C:\tools\llvm-mingw-20261006-ucrt-x86_64" }),
    [string]$BuildDir  = "build-win-llvm",
    [string]$BuildType = "RelWithDebInfo"
)
$ErrorActionPreference = "Stop"

if (-not $env:VCPKG_ROOT -or -not (Test-Path "$env:VCPKG_ROOT\vcpkg.exe")) {
    throw "Set VCPKG_ROOT to your vcpkg checkout (the folder with vcpkg.exe)."
}
if (-not (Test-Path "$LlvmMingw\bin\x86_64-w64-mingw32-clang.exe")) {
    throw "llvm-mingw not found at '$LlvmMingw'. Pass -LlvmMingw <folder> or set LLVM_MINGW."
}

$env:PATH       = "$LlvmMingw\bin;$env:PATH"      # llvm-mingw's clang before any GCC MinGW on PATH
$dependencyRoot = "$PWD\vcpkg_installed_llvm"     # not the default vcpkg_installed: never reuse GCC-built packages
$overlay        = "$PWD\cmake\vcpkg-triplets"     # x64-mingw-static pinned to x86_64-w64-mingw32-clang

# sdl3[vulkan]: vcpkg builds SDL without Vulkan unless asked, and the game then cannot load any Vulkan driver (the
# launcher shows Vulkan as unavailable). --recurse lets vcpkg rebuild an sdl3 installed earlier without it.
$packages = @("zlib", "bzip2", "sdl3[vulkan]", "glew", "libzip", "nlohmann-json", "tinyxml2", "spdlog", "fmt", "glslang")
& "$env:VCPKG_ROOT\vcpkg.exe" install @packages `
    --recurse `
    --triplet x64-mingw-static --host-triplet x64-mingw-static `
    "--overlay-triplets=$overlay" "--x-install-root=$dependencyRoot"
if ($LASTEXITCODE -ne 0) { throw "vcpkg install failed. Stop here." }

$configureArguments = @(
    "-S", ".",
    "-B", $BuildDir,
    "-G", "Ninja",
    "-DCMAKE_BUILD_TYPE=$BuildType",
    "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake",
    "-DVCPKG_TARGET_TRIPLET=x64-mingw-static",
    "-DVCPKG_HOST_TRIPLET=x64-mingw-static",
    "-DVCPKG_OVERLAY_TRIPLETS=$overlay",
    "-DVCPKG_INSTALLED_DIR=$dependencyRoot",
    "-DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=$PWD/cmake/toolchain-mingw-clang.cmake"
)
cmake @configureArguments
if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed. Stop here." }

cmake --build $BuildDir --parallel
if ($LASTEXITCODE -ne 0) { throw "Compilation failed." }

Write-Host "Built $BuildDir\diaulos.exe. Run: .\$BuildDir\diaulos.exe `"<path to Stadium 2 US ROM>`""
