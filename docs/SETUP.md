# Set up Wiistation

[Download Wiistation 1.2.1 with audio](https://github.com/thatOPdude/Wiistation/releases/download/v1.2.1-audio/Wiistation-1.2.1-Audio.zip) · [Icon guide](HELP.md#icon-guide) · [Menu photos](MENUS.md) · [Troubleshooting](HELP.md#troubleshooting)

## What you need

These instructions target an original Wii. If a game already starts from SD in USB Loader GX, keep that working setup and go straight to [installation](#installation).

| Component | When you need it | Get it |
| --- | --- | --- |
| Homebrew Channel | Opens Wiistation on a homebrew-enabled Wii | [Console setup guide](https://wii.hacks.guide/) · [HackMii Installer](https://bootmii.org/download/) |
| FAT32 SD card | Stores the apps and, in SD mode, the games | [Storage and game layout](https://wii.hacks.guide/wii-loaders.html) |
| d2x cIOS | Wii game loading on original hardware | [Read the console-specific guide first](https://wii.hacks.guide/cios.html) · [Original Wii installer](https://oscwii.org/library/app/d2x-cios-installer) |
| USB Loader GX r1283 | **Required for Wii games launched from SD** | [Download r1283 ZIP](https://github.com/wiidev/usbloadergx/releases/download/v4.0-r1283/usbloadergx_r1283.zip) · [Upstream release](https://github.com/wiidev/usbloadergx/releases/tag/v4.0-r1283) |
| Wiistation | Animated browser and launcher | [App ZIP](https://github.com/thatOPdude/Wiistation/releases/download/v1.2.1-audio/Wiistation-1.2.1-Audio.zip) |
| Nintendont | Only for the GameCube setup below | [Instructions and files](https://github.com/FIX94/Nintendont) |

Use the guide for your specific hardware before any system changes. Wii mini and Wii U vWii use different procedures. Wiistation does not install system software. GX Blue, a forwarder channel, Priiloader, Dolphin and a separate theme pack are not required to open the app.

## Installation

1. Back up the SD card. If USB Loader GX is missing, extract the upstream ZIP and copy its usbloader_gx folder into the card’s apps folder. Keep a working installation if you have one.
2. Extract the Wiistation app ZIP on your computer. Open the extracted apps folder and copy **wiistation** into the card’s existing **apps** folder. Avoid a second apps folder inside the first.
3. Compare the paths below. Keep the supplied meta.xml for SD mode. Game folders below are examples for your [own disc backups](https://wii.hacks.guide/dump-games.html). Replace the sample ID with the real six-character ID.

~~~
SD:/
  apps/
    wiistation/
      boot.dol
      icon.png
      meta.xml
    usbloader_gx/
      boot.dol
      icon.png
      meta.xml
  wbfs/
    Game Title [ABC123]/
      ABC123.wbfs
~~~

4. Safely eject the card. On the Wii open **Homebrew Channel → USB Loader GX** and test a Wii game in SD mode first. If the USB countdown appears, press A for SD mode.
5. Return to Homebrew Channel and open **Wiistation**. A or B skips the animated intro. Select the gamepad, tick Wii, press OK and switch the lower source selector to All or Wii. Select a game and press Start.

## Why the original loader appears

For SD Wii images, Wiistation passes the selected six-character ID to **sd:/apps/usbloader_gx/boot.dol** with SD mode on, loader IOS 249, boot IOS 58 and USB port 0. A brief stock loading screen is expected. Configure final game launch settings in USB Loader GX. Both apps may record play counts. Do not put the Wiistation executable in the stock folder.

**USB storage** — Select the SD-card icon or open Settings → Hard Drive Settings → SD Card Mode and turn it off. Verify the storage choice after restart. USB games use the fork’s internal launch path. This path has less testing than SD mode.

## GameCube

Follow the [Nintendont setup guide](https://github.com/FIX94/Nintendont#readme). The [loader download](https://raw.githubusercontent.com/FIX94/Nintendont/master/loader/loader.dol) goes in **apps/nintendont** as **boot.dol**, alongside [meta.xml](https://raw.githubusercontent.com/FIX94/Nintendont/master/nintendont/meta.xml) and [icon.png](https://raw.githubusercontent.com/FIX94/Nintendont/master/nintendont/icon.png). Use **games/Game Title [ABC123]/game.iso** on your storage device. Test in Nintendont, then enable GameCube under the gamepad icon. Check Custom Paths if you installed Nintendont elsewhere.

## Upgrading from GX Blue

Wiistation starts with its own configuration. Keep any wanted artwork and settings backed up before removing **apps/gxblue**. Never rename that folder over the stock loader. Once the new setup works, GX Blue can be removed. For later updates see [upgrade and removal](HELP.md#installation-and-removal).

## Black screen after Start

- Try the same title in the original loader using the same storage. If it fails in both apps, check storage, your disc dump and the console-specific setup guide.
- If only Wiistation fails, verify the original r1283 executable is in the stock folder. Check SD mode in both apps. Report whether the stock splash appeared and whether the title screen loaded.
- If a game is missing, clear search, favorites and category filters. Check both the bottom source selector and the gamepad checkboxes. [View examples](MENUS.md#library-and-views).
- Avoid formatting storage or reinstalling system software just to troubleshoot a display problem. [Report a reproducible problem](https://github.com/thatOPdude/Wiistation/issues/new/choose).
