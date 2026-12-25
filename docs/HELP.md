# GX Blue help

[Download the latest release](https://github.com/thatOPdude/GX-Blue/releases/latest) · [Back to the project](../README.md)

## Installation and removal

Use an SD card and console already set up for Wii homebrew. If you have an apps folder, copy just the gxblue folder inside it. Keep the original loader untouched.

    SD:/
      apps/
        gxblue/
          boot.dol
          icon.png
          meta.xml
          COPYING
          COPYING.GPL2

**Upgrade** — Exit the app and back up the gxblue folder. Replace boot.dol and icon.png from the release. Keep your customized meta.xml for the current SD and IOS startup arguments unless a release specifically requires new metadata. The built-in loader updater is disabled. Separate database, language and utility updates retain upstream behavior.

**Remove** — Exit GX Blue and back up any covers or data you want to keep. Remove only apps/gxblue. Anything stored at a custom location outside that folder stays there.

## Find your games

Choose the gamepad in the top row to select Wii, GameCube, NAND or EmuNAND. Check the appropriate sources and press OK. The lower source control cycles views. Clear search, favorites and category filters when diagnosing an incomplete library.

The default paths for configuration and new downloads are under apps/gxblue. The loader also checks the following stock locations on the same device for reads when local files are absent.

| Content | Stock fallback |
| --- | --- |
| List covers | apps/usbloader_gx/images and images/2D |
| Banners | apps/usbloader_gx/cache_bnr |
| GameTDB | apps/usbloader_gx/wiitdb.xml |

Some other views and download checks use the configured paths directly. Shared custom paths may let an updater change or remove files. Keep the writable paths separate, especially before a full cover redownload. Nintendont is a separate app and may be shared.

## Troubleshooting

| Symptom | Check first |
| --- | --- |
| No Homebrew Channel entry | Check the folder tree above. Avoid nested apps folders and source archives. |
| USB countdown with SD games | Press A during the countdown. Check SD mode in drive settings. Do not format a drive in response to an unexpected prompt. |
| Games missing | Check the gamepad source filter, active search and storage paths. GX Blue starts with fresh configuration. |
| Still background | Wait for the game browser, use the built-in theme and enable GX Blue animation in GUI Settings. |
| Pointer seems slightly high | The hand registers near its center. Aim the middle of the hand at small checkboxes. |
| No sound | Check Music Volume and SFX Volume separately in Sound Settings. |
| Banner grid unavailable | Keep the supplied HBC metadata and try list view. Banner grid depends on access to Wii resources. |
| Problem after updating | Restore your saved gxblue folder or launch the original loader. |

## Get help

[Open a bug report](https://github.com/thatOPdude/GX-Blue/issues/new/choose) with your version, console or emulator, storage type, view and steps. A cropped photo can help with positioning. Leave out account details, keys, serial numbers, game files and private configuration.
