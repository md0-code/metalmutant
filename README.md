# Metal Mutant

Play Silmarils’ 1991 action game on Windows or Miyoo Mini (Allium) using the [ALIS engine](https://github.com/maestun/alis). The port adds an English translation, save states, infinite power, slow motion and turbo.

## Play

Extract the Windows package, copy your original game files (including `MAIN.IO`) into `data/` and run `MetalMutant.exe`. On Miyoo, copy `MetalMutant.pak` into `Apps/` on the SD card and put your game files in the package’s `data/` directory.

Press F6 on Windows or X on Miyoo to toggle infinite power. [Controls and configuration](docs/NOTES.md)

## Build

On Windows, install Visual Studio 2022 Build Tools with C++ support, CMake, Git and Python 3. Run:

```powershell
.\tools\setup.ps1 -GameData "D:\path\to\Metal Mutant"
```

The Windows player is in `dist/`. For Miyoo, install the Miyoo cross-toolchain in `../toolchain` alongside the checkout, then run `bash tools/build-miyoo-allium.sh` on Linux with Git, CMake and Python 3. Both build scripts produce an archive in `dist/releases/`.

## Credits

Metal Mutant is © Silmarils. The port and ALIS use the MIT license. [License](LICENSE) · [Third-party notices](docs/THIRD_PARTY.md) · [Changes](docs/CHANGELOG.md)
