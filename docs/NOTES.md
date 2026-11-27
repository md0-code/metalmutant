# Player notes

## Windows

Double-click `MetalMutant.exe`. Set the data folder, fullscreen, scale, sound, language and cheats in `metal.ini`. Run `MetalMutant.exe -d` to open the debug console. Use Alt+Enter to toggle fullscreen and Pause to quit.

## Miyoo Mini (Allium)

Copy `MetalMutant.pak` into `Apps/` on the SD card. Put the original Atari ST or DOS game files, including `MAIN.IO`, into its `data/` folder. The D-pad moves, A fires, B sends Escape, Start sends Return, Select sends F1, and Menu quits.

## Cheats and save states

| Action | Windows | Miyoo |
|---|---|---|
| Toggle infinite power | F6 | X |
| Toggle slow motion | F7 | L1 |
| Toggle turbo | F8 | R1 |
| Save / load state (experimental) | F11 / F12 | L2 / R2 |

Set `cheats=1` in `metal.ini` to enable the three cheats. Infinite power prevents damage and allows healing. Messages appear in the upper-left corner. The INFO option in the main menu explains the original game controls.

## Translation and game data

The English translation replaces French strings in memory. Comment out `language=` to play in French. When editing `translations/english.txt`, keep each replacement within the original string length.

The original CONTROL TEST can ask for a word from the game box. On Miyoo, load a save made after the check or restart the game. [Box scans](https://hol.abime.net/2456)
