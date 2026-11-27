METAL MUTANT (Silmarils, 1991) — modern Windows port
=====================================================

Runs the original, untouched game files through a re-implementation of
Silmarils' ALIS engine (https://github.com/maestun/alis) with local
additions: config file, translation layer, cheat hotkeys.

RUN
---
Double-click MetalMutant.exe. Everything is configured in metal.ini
(data folder, fullscreen, window scale, sound, language, cheats).

KEYS
----
In-game controls are the original ones — see the INFO option in the
main menu or the original manual. Engine keys added by this port:

Alt+Enter         toggle fullscreen
F11 / F12         save state / load state (experimental)
F8                turbo (cheat, if enabled in metal.ini)
F7                slow motion (cheat, if enabled in metal.ini)
F6                toggle infinite power
Pause             quit

Press F6 once to prevent damage and again to resume taking damage.
Energy pickups still work while infinite power is on.

All cheat and save-state feedback is shown in-game (green text,
top-left corner) and mirrored to the console window.

TRANSLATION
-----------
translations\english.txt is applied at load time by patching the
original French strings in memory — the game files on disk are never
modified. Edit the file to improve wording, or comment out the
"language=" line in metal.ini to play in French. Rule: a translated
line may not be longer than the original (it will be truncated).

NOTE ON COPY PROTECTION
-----------------------
The original game may occasionally ask for a word from the back of the
game box ("CONTROL TEST"). Box scans can be found on the Hall of Light
page for Metal Mutant (https://hol.abime.net/2456) or on abandonware
archive sites.

CREDITS
-------
Game: Silmarils, 1991. Engine re-implementation: the ALIS project
(Olivier Huguenot, Vadim Kindl, MIT license). Not affiliated.
