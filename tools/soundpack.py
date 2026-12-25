"""Create a separate GX Blue source copy with user-supplied Ogg Vorbis cues."""
import argparse
import shutil
import subprocess
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("clips", type=Path)
parser.add_argument("destination", type=Path)
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
dest = args.destination.resolve()
if dest.exists() or root in dest.parents or not args.clips.is_dir():
    parser.error("Use an existing clips directory and a fresh destination outside the checkout.")
names = "blueintro button_over button_click button_click2 menuin menuout blueok blueng success".split()
inputs = {}
for p in args.clips.iterdir():
    key = p.stem.lower()
    if p.is_file() and key in names and p.suffix.lower() in {".wav", ".flac", ".ogg", ".mp3"}:
        if key in inputs:
            parser.error("Duplicate cue " + key)
        inputs[key] = p
if not inputs or not shutil.which("ffmpeg"):
    parser.error("Provide named audio clips and install FFmpeg with libvorbis.")
shutil.copytree(root, dest, ignore=shutil.ignore_patterns(".git", "build", "package", "*.dol", "*.elf", "*.zip"))
for name, path in inputs.items():
    target = dest / "data" / "sounds" / (name + ".ogg")
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(path.resolve()),
                    "-map_metadata", "-1", "-vn", "-af", "apad=pad_dur=0.05",
                    "-ar", "32000", "-ac", "2", "-c:a", "libvorbis", "-q:a", "5",
                    str(target)], check=True)
    print("Added", name)
print("Build with make release -j2 in", dest)
