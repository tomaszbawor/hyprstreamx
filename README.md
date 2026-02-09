# Hyprstreamx

Tool for sharing only one workspace on hyprland as virtual montor for OBS.

## Dev environment (Nix + direnv)

1. Install Nix with flakes enabled and direnv.
2. Run:

```bash
direnv allow
```

## Build

```bash
cmake --preset clang-debug
cmake --build --preset clang-debug
```

## Run

```bash
./build/app
```

## Lint / format

Format:

```bash
clang-format -i src/*.c include/*.h
```

clang-tidy (one-off):

```bash
cmake --preset clang-debug
cmake --build --preset clang-debug --target tidy
```

clang-tidy (on each build):

```bash
cmake --preset clang-debug-tidy
cmake --build --preset clang-debug-tidy
```

## clangd (Neovim)

This project generates `build/compile_commands.json` via CMake (see `CMakeLists.txt`) and
includes a `.clangd` that points clangd at `build/`.

On Nix/NixOS you may need to start clangd with `--query-driver` so it can discover the
system include paths used by the compiler wrappers:

```bash
clangd --query-driver=/nix/store/*/bin/clang,/nix/store/*/bin/clang++,/nix/store/*/bin/*-gcc,/nix/store/*/bin/gcc,/nix/store/*/bin/cc
```
