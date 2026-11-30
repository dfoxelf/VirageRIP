<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/viragerip-banner-installer-dark.png">
    <img src="docs/assets/viragerip-banner-installer-light.png" alt="VirageRIP" width="760">
  </picture>
</p>

# VirageRIP

[![CI](https://github.com/dfoxelf/VirageRIP/actions/workflows/ci.yml/badge.svg)](https://github.com/dfoxelf/VirageRIP/actions/workflows/ci.yml)

A cross-platform Epson RIP built on PAPPL for Windows, macOS, and Linux.
The project aims to let users print from their usual applications through IPP,
without installing a VirageRIP PPD. Printers, paper profiles, and curves will
be managed in a shared browser interface.

The initial build starts a local PAPPL HTTP listener and serves the branded
interface. The next milestone is a local IPP queue that captures one print job
to a file.

## Development

The [CI workflow](.github/workflows/ci.yml) builds PAPPL 1.4.13 and VirageRIP on
Windows x64, macOS arm64, macOS x86_64 (Intel), and Linux x64. Windows x64 CI
compiles on GitHub's Windows Server 2022 image using Visual Studio 2022.
Windows 11 x64 is the client target for runtime and printing checks.

CI applies a [small listener fix](patches/pappl-1.4.13-listener.patch)
before building PAPPL so it only pauses new connections at the client limit.
Use the same PAPPL dependency setup when building locally.

With PAPPL available, run:

```sh
cmake -S . -B build
cmake --build build --config Release
```

On Windows, configure with `-A x64 -DPAPPL_SOURCE_DIR=<path>` and use the PAPPL
source tree built by its Visual Studio solution. On macOS and Linux, CMake finds
PAPPL via `pkg-config`.

Run the built executable with the `web` directory as its argument and open the
local URL it prints. Open [docs/index.html](docs/index.html) locally to view the
styled development guide.

## License

GPL-3.0-only. See the [original VirageRIP design guide](docs/style/STYLE_GUIDE_RU.txt)
for the approved typography, colors, and print template.
