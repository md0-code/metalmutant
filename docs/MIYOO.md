METAL MUTANT (Silmarils, 1991) — Miyoo Mini port (Allium CFW)
==============================================================

Runs the original, untouched game files through a re-implementation of
Silmarils' ALIS engine (https://github.com/maestun/alis) with local
additions: config file, translation layer, cheats, save states.

INSTALL
-------
1. Copy this MetalMutant.pak folder to Apps/ on your SD card.
2. Copy your original Metal Mutant game files (Atari ST or DOS version)
   into MetalMutant.pak/data/. The set must include MAIN.IO — that is
   the file the engine looks for; without it the game shows
   "NO GAME FILES FOUND" and exits.
   NO GAME DATA IS INCLUDED — bring your own copy.
3. Launch Metal Mutant from the Apps menu.

Everything is configured in metal.ini (data folder, sound, language,
cheats).

BUTTONS
-------
D-pad             move / navigate (joystick directions)
A                 fire / action (joystick button)
B                 Esc — pause, skip, back
Start             Return — confirm
Select            F1
Menu              quit back to Allium

Engine features added by this port:
L2 / R2           save state / load state (experimental)
R1                turbo (cheat, if enabled in metal.ini)
L1                slow motion (cheat, if enabled in metal.ini)
X                 toggle infinite power

Press X once to prevent damage and again to resume taking damage.
Energy pickups still work while infinite power is on.

All cheat and save-state feedback is shown in-game (green text,
top-left corner); the messages name the actual device buttons.

TRANSLATION
-----------
translations/english.txt is applied at load time by patching the
original French strings in memory — the game files on disk are never
modified. Comment out the "language=" line in metal.ini to play in
French.

NOTE ON COPY PROTECTION
-----------------------
The original game may occasionally ask for a word from the back of the
game box ("CONTROL TEST"). Typing it needs a keyboard, which the Miyoo
does not have — if it triggers, quit and restart, or load a save state
made after a passed check. Box scans: https://hol.abime.net/2456

CREDITS
-------
Game: Silmarils, 1991. Engine re-implementation: the ALIS project
(Olivier Huguenot, Vadim Kindl, MIT license). Not affiliated.
