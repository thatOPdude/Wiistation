# Wiistation help

[Download the latest release](https://github.com/thatOPdude/Wiistation/releases/latest) · [Icon guide](#icon-guide) · [Install](#installation-and-removal) · [Troubleshooting](#troubleshooting) · [Back to the project](../README.md)

[Required downloads and first launch](SETUP.md) · [Menu screenshots](MENUS.md)

## Icon guide

Start in **list view**. Point at a button and press **A**. With tooltips enabled, hold the pointer still over an icon to see its name. The numbers below count from the left on each row.

![Wiistation list view showing both rows of controls](library.png)

**Which grid?** Nine squares show **box covers**. Six squares show **Wii channel banners**.<br>
**Which disc?** The top-right disc opens the inserted game. The bottom-left disc starts installation.

### Top row · left to right

| # | Icon | What happens when you press A |
| --- | :---: | --- |
| 1 | ![Star](../data/images/favIcon.png) | **Favorites** — Show only your favorite games. Press again to show the rest. |
| 2 | ![Magnifying glass](../data/images/searchIcon.png) | **Search** — Open the on-screen keyboard and filter titles as you type. Clear the text to show all matches again. |
| 3 | ![A to Z](../data/images/abcIcon.png) | **Sort** — Each press cycles through alphabetical order, favorite rank, most played and number of players. The icon changes to a star, # or P. The star in this third slot sorts games. The first star filters them. |
| 4 | ![Three lines with dots](../data/images/arrangeList_gray.png) | **Change view** — The three lines show that list view is active. Press to advance to cover grid. In other views this control moves down beside the clock. |
| 5 | ![Nine squares](../data/images/arrangeGrid_gray.png) | **Cover grid · 3 × 3** — Browse rows of game boxes. Choose this for cover artwork. |
| 6 | ![Overlapping rectangles](../data/images/arrangeCarousel_gray.png) | **Carousel** — Browse a curved row of covers with one game in front. |
| 7 | ![Six squares](../data/images/arrangeBannerGrid_gray.png) | **Channel grid · 3 × 2** — Browse Wii Menu-style banner tiles. This view needs access to Wii system resources. |
| 8 | ![Gamepad](../data/images/loader_mode.png) | **Select Game Sources** — Check any combination of Wii games, GameCube games, NAND channels or EmuNAND channels, then choose **OK**. NAND means channels on the console. EmuNAND means channels in an emulated storage folder. |
| 9 | ![Checkbox](../data/images/category.png) | **Categories** — Filter by game categories. Use the gamepad to choose systems instead. |
| 10 | ![Padlock](../data/images/lock.png) | **Parental lock** — Lock or unlock restricted loader features. Unlocking may require your password. |
| 11 | ![Disc at top right](../data/images/dvd.png) | **Open inserted disc** — Read the disc in the Wii drive and open the game. For installation use the other disc at the bottom left. |

### Bottom row · left to right

| # | Icon | What happens when you press A |
| --- | :---: | --- |
| 1 | ![Disc at bottom left](../data/images/button_install.png) | **Install a game** — Start the process of copying a disc to storage. Check the destination and free space before confirming. |
| 2 | <img src="../data/images/settings_button.png" alt="Toolbox" width="68"> | **Settings** — Open global options including animation, audio, paths and parental controls. |
| 3 | ![SD card](../data/images/sdcard.png) | **SD mode** — Switch game storage between SD and USB. Confirming restarts Wiistation, resets the selected partition and disables NAND emulation mode. This switch requires running Wiistation from SD. |
| 4 | ![House](../data/images/browser.png) | **Homebrew Launcher** — Browse other homebrew apps. Press the Wii Remote’s physical **HOME** button for the exit menu. |
| 5 | **Clock** | Displays the time. Change its format or hide it in GUI Settings. |
| 6 | <img src="../data/images/menu_button_custom.png" alt="All" width="68"> | **Quick source switch** — Cycle through **All → Wii → GC → CH → Emu → All**. GC is GameCube, CH is console channels and Emu is EmuNAND. **All** returns to your custom gamepad selection, so unchecked sources can still be hidden. |
| 7 | ![Power symbol](../data/images/wiimote_poweroff.png) | **Power** — Open the shutdown choices. Choose Cancel to stay in Wiistation. |

### Where did the toolbar go?

In cover grid, carousel and channel grid, look **below the games**. The smaller row runs left to right through favorites, search, sort, sources, categories, lock and disc. The **view switch** is now between the clock and the source label. Press it to cycle **list → cover grid → carousel → channel grid → list**.

### Other controls

- **Game title** — Select a title to open its game screen. If Quick Boot is enabled, selection may launch it directly.
- **Large cover on the left** — Opens the cover downloader or game information, depending on **GUI Settings → Cover Action**.
- **Bar on the right** — Drag the bright handle or use the arrows to scroll. You can also use the directional pad.
- **Game count**, if enabled — Select the count to export a list as TXT or CSV.
- **Missing games?** Return the bottom source label to **All**, check the gamepad selection, then clear search, favorites and category filters.


## Installation and removal

**SD Wii games require the separate [USB Loader GX r1283 download](SETUP.md#what-you-need).** Check [the complete folder layout](SETUP.md#installation) before starting.

Use an SD card and console already set up for Wii homebrew. If you have an apps folder, copy just the wiistation folder inside it. Keep the original loader untouched.

    SD:/
      apps/
        usbloader_gx/
          boot.dol
        wiistation/
          boot.dol
          icon.png
          meta.xml
          COPYING
          COPYING.GPL2

**Upgrade** — Exit the app and back up the wiistation folder. Replace boot.dol and icon.png from the release. Keep your customized meta.xml for the current SD and IOS startup arguments unless a release specifically requires new metadata. The built-in loader updater is disabled. Separate database, language and utility updates retain upstream behavior.

**Remove** — Exit Wiistation and back up any covers or data you want to keep. Remove only apps/wiistation. Anything stored at a custom location outside that folder stays there.

## Find your games

Choose the gamepad in the top row to select Wii, GameCube, NAND or EmuNAND. Check the appropriate sources and press OK. The lower source control cycles views. Clear search, favorites and category filters when diagnosing an incomplete library.

The default paths for configuration and new downloads are under apps/wiistation. The loader also checks the following stock locations on the same device for reads when local files are absent.

| Content | Stock fallback |
| --- | --- |
| List covers | apps/usbloader_gx/images and images/2D |
| Banners | apps/usbloader_gx/cache_bnr |
| GameTDB | apps/usbloader_gx/wiitdb.xml |

Some other views and download checks use the configured paths directly. Shared custom paths may let an updater change or remove files. Keep the writable paths separate, especially before a full cover redownload. Nintendont is a separate app and may be shared.

## Troubleshooting

| Symptom | Check first |
| --- | --- |
| Black screen after Start | [Check the stock loader, SD mode and title](SETUP.md#black-screen-after-start). |
| No Homebrew Channel entry | Check the folder tree above. Avoid nested apps folders and source archives. |
| USB countdown with SD games | Press A during the countdown. Check SD mode in drive settings. Do not format a drive in response to an unexpected prompt. |
| Games missing | Check the gamepad source filter, active search and storage paths. Wiistation starts with fresh configuration. |
| Still background | Wait for the game browser, use the built-in theme and enable Wiistation animation in GUI Settings. |
| Pointer seems slightly high | The hand registers near its center. Aim the middle of the hand at small checkboxes. |
| No sound | Check Music Volume and SFX Volume separately in Sound Settings. |
| Banner grid unavailable | Keep the supplied HBC metadata and try list view. Banner grid depends on access to Wii resources. |
| Problem after updating | Restore your saved wiistation folder or launch the original loader. |

## Get help

[Open a bug report](https://github.com/thatOPdude/Wiistation/issues/new/choose) with your version, console or emulator, storage type, view and steps. A cropped photo can help with positioning. Leave out account details, keys, serial numbers, game files and private configuration.
