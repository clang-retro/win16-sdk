# win16-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win16](https://clang-retro.github.io/assets/brand/badges/win16.svg)](https://clang-retro.github.io/win16-sdk/)

The 16-bit Windows SDK lets you make programs and DLLs for Windows 1.x
to 3.x with clang from [clang-retro/llvm](https://github.com/clang-retro/llvm).
It has the Windows 3.1 API headers, the import lists of the Windows API,
the scripts that build the Windows libraries, and tests. We wrote the
headers for clang-retro, so you can redistribute them.

Completeness: 100% ([how we measure it](docs/completeness.md))

## Get started

- [Install the compiler and the SDK](docs/install.md). One command
  installs them on Linux. A Docker image is also available.
- [Start a CMake project](docs/cmake.md).
- [Build the Windows libraries yourself](docs/building.md).

## Documentation

- [Using the SDK](docs/using.md)
- [Windows versions](docs/versions.md)
- [Headers](docs/headers.md)
- [Static libraries](docs/libraries.md)
- [Tests and CI](docs/tests.md)
- [Repository layout](docs/layout.md)
- [Documentation site](https://clang-retro.github.io/win16-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) and
[docs/license.md](docs/license.md).
