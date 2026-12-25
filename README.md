<div align="center">

# Wiistation

**An animated game browser for the original Wii**<br>
Formerly GX Blue · Based on USB Loader GX r1283

[**Download Wiistation 1.2.1 with audio**](https://github.com/thatOPdude/Wiistation/releases/download/v1.2.1-audio/Wiistation-1.2.1-Audio.zip) · [Setup & downloads](docs/SETUP.md) · [Every toolbar icon](docs/HELP.md#icon-guide) · [35 menu screenshots](docs/MENUS.md)

![Wiistation startup and game browser captured in Dolphin](docs/preview.webp)

[Still image](docs/screens/library.png) · [Troubleshooting](docs/HELP.md#troubleshooting) · [Report a bug](https://github.com/thatOPdude/Wiistation/issues/new/choose)

</div>

> **Playing Wii games from SD? Keep [USB Loader GX r1283](https://github.com/wiidev/usbloadergx/releases/download/v4.0-r1283/usbloadergx_r1283.zip) installed.** Wiistation handles browsing and passes the selected game to the original loader. The two apps have separate folders.

## First launch

1. Check the [requirements and download links](docs/SETUP.md#what-you-need). If USB Loader GX already plays your SD games, leave it in place.
2. Extract the app ZIP. Copy the **wiistation** folder into **SD:/apps/** beside **usbloader_gx**. Leave the included metadata in place.
3. Open **Homebrew Channel → Wiistation**. Press A or B to skip the intro. Select the gamepad to choose systems, then select a game and press Start.

## Find your way around

| [Which games appear?](docs/MENUS.md#select-game-sources) | [Where are the settings?](docs/MENUS.md#global-settings) |
| --- | --- |
| ![Source checkboxes](docs/screens/sources.png) | ![Global settings](docs/screens/page1.png) |
| The gamepad selects systems. The bottom label cycles through them. | Choose the toolbox at bottom left. Use the arrows for more pages. |

**Nine squares** open the cover grid. **Six squares** open channel banners. The [illustrated icon guide](docs/HELP.md#icon-guide) maps both rows from left to right, including the two disc controls.

- [GameCube and Nintendont](docs/SETUP.md#gamecube) · [Moving from GX Blue](docs/SETUP.md#upgrading-from-gx-blue)
- [Download covers](docs/MENUS.md#cover-download) · [Music and personal sound packs](docs/AUDIO.md) · [Build from source](docs/BUILD.md)
- [Black screen after Start](docs/SETUP.md#black-screen-after-start) · [Release history](https://github.com/thatOPdude/Wiistation/releases)

## Compatibility and credits

A user reported success on an original Wii with the personal test build. Dolphin testing covered menus and SD title selection with a synthetic library and an instrumented loader. The audio edition includes the PS3 startup recording and interface sounds. It uses the original menu music after startup. The Homebrew Channel version field says “Personal” because this is the same package. Full game compatibility, USB launches, channel banners and GameCube playback remain unverified for this release. No games or system files are bundled.

An unofficial fork by [thatOPdude](https://github.com/thatOPdude) based on [USB Loader GX](https://github.com/wiidev/usbloadergx/tree/v4.0-r1283). Thanks to blackb0x, Dimok and the original contributors. See [license and modification notes](docs/BUILD.md), [GPL v3](COPYING) and [GPL v2](COPYING.GPL2). Independent of Nintendo and Sony. The intro lettering is decorative. No registration claim is made for Wiistation.
