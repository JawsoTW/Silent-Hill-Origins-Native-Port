# Silent Hill: Origins: PS2 vs PSP differences

PS2 = SLUS_217.31. PSP = ULUS10285. Addresses are PS2 / PSP.

## Flashlight
- PS2 makes a soft spot light plus an ambient helper light. PSP makes the soft spot only.
- Spot radius: PS2 200, PSP 50.
- Spot falloff: PS2 none, PSP 4.0 (PSP-only light setting).
- PS2 adds the lights to the world. PSP adds the light to the zone light lists.
- World light pass: PS2 darkens/lights the scene as dest x (1 + texture). PSP adds 2 x texture x two white point lights (at the torch and 1.5 m behind it, falloff 1/(1 + 0.05 d²)).
- PSP only: stencil shadows from the torch, extra light-buffer passes, a 256x160 light buffer composited over the scene, and 256-step grey ramp tables built when the light is made.
- Same on both: torch on/off messages, torch textures, 45 degree cone, near plane 0.1, projection from the camera, area switch modes.

## Screen effects
- PS2 effect list: Bloom, Motion Blur, Noise Layer, Flex Filter, Night Vision, Border. PSP list: Bloom, Bright, Noise, filter, vision, Gamma, Border.
- Full-screen rain: drawn on PSP only (3 functions, 0x64BDC / 0x63F88 / 0x64464). PS2 has the rain object and its splash update but no draw code.
- Blackout screen effect: drawn on PSP only (0x57170, animated sin-wave grid). PS2 has the object and its settings but never draws it.
- Penance screen effect: drawn on PSP only (0x631AC). PS2 has the object but never draws it.
- Bloom threshold: PS2 0.6, PSP 0.4. PSP also has extra global bloom settings (0.7 / 0.1).
- Bloom blending: PSP blends the settings of nearby bloom areas by distance with a smooth fade (0x61950 / 0x616B0). PS2 doesn't.
- Motion blur: PS2 multi-step pass (0x1E6330), PSP a simpler one-draw pass (0xE59D0).
- Brightness: PSP has a gamma pass with 5 notches (gamma = 1 - n/8). PS2 has none.
- Film grain: PS2 one version, PSP two (static on/off).
- Red vignette radius limits: PS2 5 to 90, PSP 2 to 28.
- Same on both: depth palettes and table animation.

## Sound
### Only on PSP
- 33 clips that no PS2 file has:
  - Two-Back: 2back_tnfvox2
  - Carrion Mother: bigcar_spotted2, bigcar_walk1
  - Caliban: bo_cal_idle1, bo_cal_idle2, bo_cal_walk1, bo_cal_walk4
  - Carrion: car_rangeattack2, car_walk2
  - Nurse: nurse_foot5, nurse_foot6, nurse_foot7, nurse_foot8
  - Remnant: rem_attack2, rem_idlevox2
  - Sad Daddy: sd_idle2, sd_idle3, sd_tentidle3, ten_idle3, ten_idle4
  - Straitjacket: sj_grunt4, sj_step4, sj_walk3, sj_tnfhit3
  - Doors and world: door_sanswing (sanitarium, 62 rooms), thea_claspdoor (theatre, 33 rooms), door_wood (hospital and Dark hospital, 17 rooms), doord_metal (Dark hospital, 13 rooms), lift_open, lift_close (hospital elevator), teleport (theatre, 17 rooms), townca_mas2 (town), townho_garbage2 (town by the hospital)
- The PSP background voice cues (vox_motel1/2, vox_san1/2/3, vox_theatre1/2) have one setting (cue word 9) set to 1; it is 0 on PS2.

### Fewer clips per sound on PS2 (21 sounds)
| Sound | PS2 | PSP |
|---|---|---|
| 2back_tnf | 1 | 2 |
| bigcar_spotted | 1 | 2 |
| bigcar_walk | 2 | 3 |
| bo_cal_idle | 1 | 3 |
| bo_cal_walk, bo_cal_run | 2 | 4 |
| car_rangeattack, car_walk | 2 | 3 |
| nurse_footstep | 4 | 8 |
| rem_attack, rem_idlevox | 2 | 3 |
| sd_idle | 1 | 3 |
| sd_tentidle | 2 | 3 |
| ten_idleagg | 2 | 4 |
| sj_attack1l, sj_attack2l | 2 | 3 |
| sj_grunt, sj_step, sj_walk | 3 | 4 |
| townho_garbage | 2 | 3 |
| townho_rock2 | plays townca_mas3 | plays townca_mas2 |

### Ambience loops shorter on PS2 (41 loops)
| Loop | Area | PS2 | PSP |
|---|---|---|---|
| darktown_vox | dark town street | 0.5 s | 20.7 s |
| cult_layer | cult | 5.4 s | 32.5 s |
| townca_murmur | town by the theatre | 0.2 s | 13.4 s |
| thea_arielbscl / r | theatre backstage corridor | 0.2 s | 8.6 / 7.0 s |
| townca_mas1 / mas3 | town | 0.5 / 0.3 s | 12.4 / 11.9 s |
| townca_debris | town | 0.5 s | 12.0 s |
| townho_rock1 | town | 0.4 s | 11.7 s |
| darktown_set1 / set2 | dark town street | 0.8 / 0.6 s | 6.0 / 7.2 s |
| darktown_amb | dark town | 4.5 s | 9.0 s |
| townca_amb | town | 1.9 s | 12.7 s |
| townho_amb, townho_gates1 | town by the hospital | 2.8 s, 3.4 s | 12.8 s, 11.9 s |
| townsa_amb, townsa_windl / r | town by the sanitarium | 4.4 s, 5.7 s | 9.0 s, 13.1 s |
| townca_windl | town | 3.0 s | 5.4 s |
| townce_windl / r | town | 4.5 s | 9.1 s |
| motel_alley1l / r, alley2l / r | motel alleys | 4.6-4.9 s | 13.8-15.5 s |
| motel_alley1dpound | dark motel alley | 3.2 s | 11.0 s |
| motel_dblbayambl / r | motel double bays, pool | 4.1 s | 13.9 s |
| motel_dblbaydambl / r | dark double bays, pool | 0.2-0.3 s | 2.0 s |
| motel_emplbayambl / r | motel employee / single bays | 5.3 s | 17.0 s |
| motel_gates1 / 2 | motel courtyard, bays | 3.4 / 3.2 s | 11.9 / 10.0 s |
| motel_gatesdark1 / 2 | dark motel | 5.9 / 5.2 s | 12.2 / 10.2 s |
| motel_trash | motel single bays | 4.5 s | 12.1 s |
| motel_walkway3l / r | motel walkway | 5.2 s | 10.5 s |
| san_meztone | sanitarium corridors | 8.1 s | 17.4 s |
(Lengths worked out from size and sample rate.)

### Sample rate
- 229 sounds have a lower sample rate on PS2. Monsters are mostly 14.5 kHz on PS2 and 22 kHz on PSP. Common changes: 16 to 22 kHz (62 sounds), 15 to 22 (35), 14.5 to 22 (30), 18 to 22 (12), 18 to 32 (11), 20 to 26 (8).
- 5 sounds have a higher rate on PS2: 2back_idle1/2 (14.5 vs 11 kHz), motel_dblbaydambl/r (32 vs 8 kHz), door_jammed (22 vs 16 kHz).

### Missing sounds on PS2 (silent there)
- Hospital lobby (ho_1_lobby, ho_e_lobby): cue ui_doorwoodo plays door_wood, which isn't on the PS2 disc.
- Theatre costume store (th_2_costumestore): cue ui_teleport plays teleport, which isn't on the PS2 disc.

### Arranged differently (not missing)
- PS2 keeps Travis's sounds in one shared bank (AudioPlayer, 618 KB): weapons, combos, bloody footsteps, panting, heartbeat, radio static, pickups, Nurse grab voices. PSP keeps them in each Travis file.
- PS2 keeps door and area-change sounds in 40 small do_* files plus hospitaldoor. PSP keeps them in the zone files.
- Cutscene sound: PS2 in IGC.ARC (.ads), PSP inside the movies.

### Music
- Same tracks, same lengths.
- PS2: RenderWare stream, PS-ADPCM stereo, about 44.1 kHz, about 403 kbps. PSP: ATRAC3 stereo, 44.1 kHz, about 132 kbps.
- Only on PS2: MENU and SCN01 tracks.

### Sound code
- Only on PS2: CAudioTransitions (music cross-fades, MsgPlayTransition), AudioFreezeSFX / AudioUnfreezeSFX messages, stream status names, libsd / sdrdrv / RWA sound driver on the IOP.
- Only on PSP: AudioVoicesRespotted message, own sound thread, ATRAC3 music threads, sceSasCore voice mixer.

## Movies
- PSP: 45 PMF files. PS2: 60 PSS files (a 4:3 and a 16:9 copy of each).
- Only on PSP: CLIMAX, KONAMI, LEGAL, ICON1, GOMOVIE_E3, BGMOVIEJAP, SCENE21A, SCENE21B, and per-language warning and RECC screens.

## Controls
- Stick dead zone: PS2 0.45 (can be changed per level by a controller setting), PSP 0.35 (fixed). The stick curve is the same.
- Only on PS2: camera pitch on the right stick, jump, strafe and fire inputs, rumble.
- PS2 keeps a second threat value (x 1024 as a whole number), most likely for rumble. PSP doesn't.
- PSP swaps Circle and Cross when the system confirm-button setting asks for it.
- PSP has an extra controller value (default 0.3, set to 0.7 by one setting) with no use found.
- Same on both: the button layout comes from game data.

## Menus and options
- New-game options: PS2 Vibration + Subtitles, PSP Lighting (brightness) + Subtitles.
- Only on PS2: game options screen, extra options screen, widescreen / 4:3 choice.
- Save and load: PS2 memory-card screens, PSP system save dialog with icons.
- HUD and menu layout: PS2 512x448, PSP 480x272, with different text sizes and positions.

## Loading and system
- PSP: UMD paths and retry code, power and suspend handling, system font (libfont), splash272 pictures per language, texture cache, PSP drawing pipelines, frame-time average over 16 frames.
- PS2: own fonts (FontEUR / FontJAP), splash_n4 / p4 pictures, VU drawing pipelines.
- PSP build tag: "RC15, 17/08/07, 17881, GOING TO KONAMI AND BABEL".

## Debug leftovers only on PS2
- Boot menu / quick boot, enemy debug views (states, paths, awareness, disable AI), Bloody Feet / blood multiplier, framerate smoothing, multi-ticks, CPU clock, memory stats, light-buffer debug views.

## Same on both
- Player, enemies, AI and sight, weapons, projectiles, damage, cameras, triggers, puzzles, items, zones, spawners: same code and the same numbers (gravity 9.81 included).
- Random number generator, cheat list (same 10 cheats), fog settings, torch shadow size choice.
- PSP objects are smaller in memory; that is layout only.
