# Custom audio

## Background music without compiling

Place an MP3, OGG, WAV or AIF file on the SD card. Open Settings → Sound Settings → Background Music and choose it. Music Volume, SFX Volume and Music Loop Mode are separate controls.

## Personal sound packs

The audio edition includes the startup chime and menu cues. System NG covers errors. The background loop remains the original loader music. Set SFX Volume above zero to hear the startup and buttons. [Earlier build with upstream audio](https://github.com/thatOPdude/Wiistation/releases/tag/v1.2.1). To build a custom version, use a fresh source copy and audio you have permission to use. The helper below makes a separate working tree outside the checkout, leaving the original sounds intact. It requires Python 3 and FFmpeg with libvorbis.

    python tools/soundpack.py /path/to/my-clips /path/to/my-private-build
    cd /path/to/my-private-build
    make release -j2

Use the [build environment](BUILD.md) for the final step. Give your files these base names and a .wav, .flac, .mp3 or .ogg extension. All entries are optional. Keep navigation clips short. Test the volume before using headphones.

| Base name | Event |
| --- | --- |
| blueintro | Once as the browser opens, before music becomes audible |
| button_over | Hover and list movement |
| button_click | Select, type or activate |
| button_click2 | Toolbar and dialog actions |
| menuin | Open the HOME menu |
| menuout | Back, cancel, clear or close HOME |
| blueok | OK and success prompts |
| blueng | Recognized error and permission prompts |
| success | Installation success |

The startup cue uses SFX volume. External themes can override some sounds. Keep personal recordings and custom binaries out of public commits and bug reports.
