# win16-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win16](https://clang-retro.github.io/assets/brand/badges/win16.svg)](https://clang-retro.github.io/win16-sdk/)

Completeness: 99.9% ([how we measure it](docs/completeness.md))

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

The libraries are in the clang-retro toolchain package. Compile a
program with this command:

```sh
clang --target=i8086-pc-win16 --sysroot=<sysroot> -Os hello.c -o hello.exe
```

## Documentation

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
