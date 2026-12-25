# Wiistation 1.2.1

Unofficial modification of [USB Loader GX v4.0-r1283](https://github.com/wiidev/usbloadergx/tree/v4.0-r1283), commit e25c4f3501ed957b7db73f79c51fdf00715ab2e2. See [upstream documentation](../README.upstream.md) for the original project description. Use the Wiistation instructions below for this build.

## Build

From the extracted source directory, using a Linux filesystem and Docker, run

    docker run --rm -v "$PWD:/src" -w /src devkitpro/devkitppc:20250527 make release -j2

With that same devkitPro environment already active, run

    make release -j2

The toolchain needs DEVKITPRO=/opt/devkitpro, DEVKITPPC=/opt/devkitpro/devkitPPC and /opt/devkitpro/tools/bin on PATH. The upstream portlibs and binary inputs are included. The build generates boot.dol and HBC/meta.xml. The icon is HBC/icon.png. To package manually from the project root, run

    mkdir -p package/apps/wiistation
    cp boot.dol HBC/icon.png HBC/meta.xml COPYING COPYING.GPL2 package/apps/wiistation/
    (cd package && zip -r ../Wiistation.zip apps)

A fresh build updates the HBC release timestamp. Build in a standalone folder outside any unrelated Git checkout. The revision label identifies the tagged upstream base. This is always marked unofficial.

## Modification notice

Wiistation changes dated 2026-12-25 include native GX wave and particle rendering, BlueMotion configuration and GUI setting, list and navigation layout, pointer and interface PNGs, loading and menu presentation, the HBC package, application path isolation, read-only media fallback and executable update protection. See GX-Blue-changes.txt for the modified paths. The source tree contains the actual PNG inputs. The optional tools/assets.py can regenerate the new interface assets from the unmodified tagged tree with Python, NumPy, Pillow and local Windows Segoe UI fonts. Run it from the parent directory with the source named gx. No asset generation is required to build.

USB Loader GX by the USB Loader GX team, blackb0x, Dimok and other contributors. Original authors retain their rights. Original file notices, including permissive and GPL notices, are preserved. Wiistation original changes are provided under GNU GPL v3 or later, without warranty. See COPYING, COPYING.GPL2 and individual file headers. Upstream bundled libraries and binary inputs remain under their respective terms. Keep the matching source archive and notices with any copies. No games, console firmware, keys or emulator test fixtures are included.

GX Blue 1.1 added selection and keyboard audio routing, response cues and optional startup audio. See [custom audio](AUDIO.md).

The audio edition includes supplied PS3 sound recordings converted to OGG. The code license does not grant rights to third-party recordings. These recordings remain the property of their respective owners.
