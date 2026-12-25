<div align="center">

# GX Blue

**An animated game browser for the original Nintendo Wii**

[Download GX Blue 1.1](https://github.com/thatOPdude/GX-Blue/releases/download/v1.1.0/GX-Blue-1.1.zip) · [Icon guide](docs/HELP.md#icon-guide) � [Setup & help](docs/HELP.md#installation-and-removal) · [Build from source](docs/BUILD.md) · [Report a bug](https://github.com/thatOPdude/GX-Blue/issues/new/choose)

![GX Blue in Dolphin with an illustrated demo cover, six titles and moving cyan waves](docs/waves.webp)

*Dolphin capture with a test library. [View a still frame](docs/library.png) · [Watch the video](https://github.com/thatOPdude/GX-Blue/releases/download/v1.1.0/GX-Blue-Dolphin.mp4)*

</div>

GX Blue is a standalone Homebrew Channel app based on [USB Loader GX v4.0-r1283](https://github.com/wiidev/usbloadergx/tree/v4.0-r1283). Five layers of waves and drifting particles run on the Wii’s graphics hardware. A six-row list keeps the selected cover in view, with search, sorting and source filters along the top.

## Install in three steps

1. Back up your SD card. Download **GX-Blue-1.1.zip** from [Releases](https://github.com/thatOPdude/GX-Blue/releases/latest). The green Code button downloads source files.
2. Extract the ZIP at the card root. Check that you have **SD:/apps/gxblue/boot.dol** beside **icon.png** and **meta.xml**.
3. Launch **GX Blue** from the Homebrew Channel. For SD-only use, press **A** during the USB countdown.

Keep the existing USB Loader GX folder. GX Blue uses its own settings and does not import your PIN or parental controls. Review those before sharing the console. This package assumes a Wii already set up for homebrew and your games. It includes no games, firmware, forwarder or system modifications.

## A closer look

| Startup · widescreen | Game list · 4:3 |
| --- | --- |
| ![GX Blue loading with USB countdown](docs/startup.png) | ![4:3 layout with animation disabled](docs/standard.png) |

- **Movement** — Switch the waves off in Settings → GUI Settings → GX Blue animation. The loading screen is still. Motion begins in the browser.
- **Library** — Choose the gamepad icon for sources, the star for favorites and A–Z for sorting. List, grid, carousel and banner grid remain available subject to the original hardware requirements.
- **Sound** — Navigation, confirmations, keyboard and back cues follow the SFX setting. The public build uses upstream sounds. [Use your own music or build a personal sound pack](docs/AUDIO.md).
- **Storage** — The list can read covers from the original loader. Banners and the GameTDB database also have read fallbacks. New configuration stays separate by default.

## Compatibility

Developed for original Wii and tested in Dolphin 2506 with a synthetic library. The public 1.1 build reached the browser in Dolphin. Earlier layout tests covered both aspect ratios, grid, carousel and static mode. Real-device game launching, Nintendont, banner grid, network operations and every controller combination have not been verified for this release. Keep a working backup.

[Installation and removal](docs/HELP.md) · [Troubleshooting](docs/HELP.md#troubleshooting) · [Source and license notes](docs/BUILD.md)

## Credits

An unofficial fork by [thatOPdude](https://github.com/thatOPdude), built on work by the USB Loader GX team, blackb0x, Dimok and the contributors credited in the source. GX Blue changes are available under [GPL v3 or later](COPYING). Original files and bundled components retain their respective notices. See [upstream documentation](README.upstream.md) and [GPL v2](COPYING.GPL2). No affiliation with Nintendo or Sony.
