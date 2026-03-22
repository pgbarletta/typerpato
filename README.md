# typerpato

`typerpato` is a header-only C++ library for printing the deduced type of an
expression.

The library lives in `include/typerpato/typerpato.hpp`. The `example` target is
only a sample program that demonstrates how to use the header.

## Requirements

- CMake 3.16 or newer
- A C++20-capable compiler

## Build

Use an out-of-source build:

```bash
cmake -S . -B build
cmake --build build
```

This configures the header-only library target and builds the sample program
`example`. Example builds are enabled by default through the `examples` target.

You can also use the preset file:

```bash
cmake --preset debug
cmake --build --preset debug
cmake --preset release
cmake --build --preset release
```

The presets also generate `compile_commands.json` under the preset build
directory, and the repository-level `.clangd` points clangd at `build/debug` by
default so Neovim can resolve project includes from the source tree.

To build just the example target explicitly:

```bash
cmake --build build --target examples
```

## Run the example

```bash
./build/example
```

## Install

To install the headers and CMake export set:

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/your/prefix
cmake --build build
cmake --install build
```

This installs the header files under `include/` and exports the `typerpato::typerpato`
interface target for downstream projects.

## Using `find_package`

After installation, downstream projects can consume the library with:

```cmake
find_package(typerpato CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE typerpato::typerpato)
```

The package config is installed to `lib/cmake/typerpato/` under the chosen
install prefix.
