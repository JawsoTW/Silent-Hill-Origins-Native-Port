# runtime

The game's PC runtime (EE scheduler, memory, IOP, GS/VU1, sound, files, pad). It started as a copy of an open-source PS2 runtime (THIRD_PARTY_LICENSE.txt is that project's licence, kept as it asks).
Never edited by hand: base\patches and ports\ go on top of it (tools\prepare.py runtime, build.bat step 2) into .tools\runtime, where the game is built.
