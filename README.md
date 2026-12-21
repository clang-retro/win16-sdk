# win16-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win16](https://clang-retro.github.io/assets/brand/badges/win16.svg)](https://clang-retro.github.io/win16-sdk/)

Completeness: 100% ([how we measure it](docs/completeness.md))

The 16-bit Windows SDK lets you make programs and DLLs for Windows 1.x to
3.x with `clang --target=i8086-pc-win16` from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It has the
Windows 3.1 SDK headers, the import lists of the Windows API, the scripts
that build the Windows libraries into a DOS sysroot, and tests. We wrote
the headers for clang-retro under the Apache-2.0 WITH LLVM-exception
license.
[clang-retro/dos-sdk](https://github.com/clang-retro/dos-sdk) builds the
DOS sysroot and the toolchain packages.

## Quick start

Install the compiler and the Windows 1.x, 2.x and 3.x sysroot with one command
(Linux x86_64):

```sh
curl -fsSL https://clang-retro.github.io/install.sh | sh -s -- win16
export PATH="$HOME/.local/opt/clang-retro/bin:$PATH"
clang --config=win31.cfg -Os hello.c -o hello.exe
```

Or use the Docker image (any host that runs Docker):

```sh
docker run --rm -v "$PWD:/src" ghcr.io/clang-retro/win16 clang --config=win31.cfg -Os hello.c -o hello.exe
```

Refer to [Installing](docs/install.md) for all of the options, and to
[Building](docs/building.md) to build the sysroot yourself.

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=win31
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

- [Installing](docs/install.md)
- [Using the SDK](docs/using.md)
- [Windows versions](docs/versions.md)
- [Headers](docs/headers.md)
- [Static libraries](docs/libraries.md)
- [Completeness](docs/completeness.md)
- [Building the Windows libraries](docs/building.md)
- [Tests and CI](docs/tests.md)
- [Repository layout](docs/layout.md)
- [Documentation site](https://clang-retro.github.io/win16-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Refer to [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) and [docs/license.md](docs/license.md).
