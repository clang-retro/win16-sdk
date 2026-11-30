# Redistributing the SDK

Every part of the Win16 SDK can be passed on: `NOTICE.md` lists the parts
and their licences. `tools/make-dist.sh PACKAGE win16-sdk.tar.xz` makes an
archive of the Win16 parts of an assembled clang-retro package (config
files, headers, import lists, the libraries of each model, the tools and
the licences in `share/licenses/win16-sdk/`), which unpacks over a
clang-retro package. Programs built with it link parts of picolibc, whose
notices (`COPYING.picolibc`) should go with them.

## Notice

<!-- include NOTICE.md -->
