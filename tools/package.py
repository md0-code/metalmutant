"""Package the built player and its documentation without including private game data."""

import re
import shutil
import sys
import tarfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOCS = ("README.md", "LICENSE", "docs/CHANGELOG.md", "docs/THIRD_PARTY.md",
        "docs/NOTES.md")


def package(target, player, dist):
    files = ["metal.ini", "translations/english.txt", *DOCS]
    version = (ROOT / "src/VERSION").read_text().strip()
    releases = dist / "releases"
    releases.mkdir(parents=True, exist_ok=True)
    for name in DOCS:
        dest = player / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / name, dest)

    if target == "windows":
        files += ["MetalMutant.exe", "SDL2.dll", "README.txt"]
        (dist / "data").mkdir(exist_ok=True)
        archive = releases / f"MetalMutant-{version}-windows-x64.zip"
        with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as out:
            out.writestr("data/", b"")
            for name in files:
                dest = dist / name
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(player / name, dest)
                out.write(dest, name)
    elif target == "miyoo":
        files += ["metalmutant", "launch.sh", "README-MIYOO.txt", "data/PUT-GAME-FILES-HERE.txt"]
        archive = releases / f"MetalMutant-{version}-miyoo-armv7.tar.gz"
        with tarfile.open(archive, "w:gz") as out:
            for name in files:
                out.add(player / name, f"MetalMutant.pak/{name}", recursive=False)
    else:
        raise ValueError(target)
    # Leave the current package for each target in releases/.
    suffix = archive.name[len(f"MetalMutant-{version}"):]
    for old in releases.glob(f"MetalMutant-*{suffix}"):
        if old != archive and re.fullmatch(r"MetalMutant-\d+\.\d+\.\d+" + re.escape(suffix), old.name):
            old.unlink()
    print(archive)


if __name__ == "__main__":
    package(sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3]))
