# PSP vs PS2 code differences (Silent Hill: Origins)

PSP = ULUS10285 `PSP_GAME/SYSDIR/BOOT.BIN` (plain ELF/PRX, not encrypted, same size as the ELF inside EBOOT.BIN; vaddr = file offset - 0x74, base 0).
PS2 = SLUS_217.31. Read 2026-11-18, read only. Goal (requested): a full **PSP mode** and/or a **PS2/PSP hybrid**.

Each item says whether it is **code-only** (can be done as a PC option with no PSP files) or **needs PSP files** (import via Import PSP Files).

## 1. How the two builds relate

- Same game source. Same classes (every PS2 class name is in the PSP build except `CAudioTransitions` and the pad class), same files in the same order. Inside a file the PSP compiler (gcc 3.x) orders and inlines functions differently, so many PSP functions are 2-4 PS2 functions merged (e.g. `CSlowMoTrigger::HandleEvents+SlowMoIn+SlowMoOut` = PSP 0x713EC; `CMessageRelay` 0x6EDC8). Those are **not** behaviour changes.
- Whole-binary function match: PSP 9,369 functions, PS2 9,652. **90% of PSP game code (by size) matched to a PS2 twin**; 67% of everything (libraries differ by platform). Map: `psp-eboot/psp_ps2_function_map.csv`; per-class coverage `psp-eboot/ps2_tu_coverage.txt`; leftovers `psp-eboot/unmatched_functions.txt`.
- Gameplay classes (player, enemies, AI/sight, weapons, cameras, triggers, puzzles, items, zones) match 90-99% with near-identical code. Earlier checks agree: enemy sight code and data identical, rand identical, CBloomCfg/CColorLight data identical.
- So **the real differences are in rendering, sound, menus/options, input, saving and loading**, listed below.

## 2. Flashlight (CSpotLight, PS2 0x142130.. / PSP 0x4109C..)

Same: torch messages (`PlayerTorchOn/Off`, `MsgUiTorchOn/Off`, `TimeTorchOn`), torch textures (TorchLight + acid/football/pumpkin/symbol), 45 degree cone, near plane 0.1 clamp, projection from the camera, area switch modes 2/5.

Different, light setup (constructor PS2 0x142130 vs PSP 0x4109C):

| | PS2 | PSP |
|---|---|---|
| Lights made | soft spot (type 0x82) **plus an ambient light (type 2)** | soft spot only (no ambient helper) |
| Spot radius | 200 | **50** |
| Spot falloff | none | PSP light plugin value **4.0** (setter 0x166120, default 5.0; PSP-only RW light extension) |
| Extra tables | none | 256-entry grey ramps built in the ctor (0xAB8 inverse bytes, 0xBB8 565, 0xFB8/0x13B8 RGBA) used by the light-buffer pass |
| Added to world | `RpWorldAddLight` (both lights) | added to zone light lists (0x7E3BC / 0x7E438) |

Different, drawing (same file, already decoded in earlier threads, see memory sh0-psp-flashlight):
- PS2 0x1436F0 (533 instr) world light pass = dest x (1 + texture). PSP 0x42B74 (355) = ADD 2 x texture x clamp(two white point lights at torch and 1.5 m behind, 1/(1+0.05 d^2)).
- PSP-only functions in the torch file: 0x43EFC stencil shadows, 0x41EE0 and 0x45058 extra GE passes; PSP torch rooms use a 256x160 light buffer (480x272 if 0x1EA905) composited with DST_COLOR x1 (0xE74E4).
- Already built: 0160 FLASHLIGHT=PSP, 0217 light buffer, 0218 room colours. **New for PSP mode (code-only):** radius 50, falloff 4, drop the ambient helper light. Untested.

## 3. Screen effects (post-FX manager PS2 0x1E43B0 / PSP 0xE3B68)

PS2 effect list: Bloom, Motion Blur, Noise Layer, Flex Filter, Night Vision, Border. PSP list: Bloom, **Bright**, Noise, (filter), (vision), **Gamma**, Border.

| Pass order | PS2 | PSP | Kind |
|---|---|---|---|
| Rain | in the rain class | **new full-screen rain pass first**, CPU-built Im3D quads (0x64BDC + helpers 0x63F88, 0x64464, about 1,180 instructions, none on PS2); runs when rain object 0x1EACB0 exists | code-only |
| Bloom | 0x1E55B8 thr 0.6 | 0xE4DB8 thr 0.4 (+ PSP-only globalstream CBloomCfg 0.7/0.1) | done in 0181/0182 |
| Depth palette A/B, table anim | same | same | - |
| Motion blur | 0x1E6330 (flag 0x33E6FC) | simpler one-draw pass 0xE59D0 (flag 0x1F14F1, skipped if 0x1F14FD) | code-only |
| **Brightness** | none | gamma pass 0xE5BC0, notch 0-4 at 0x1F1500, gamma = 1 - n/8 | done in 0151 |
| Film grain | 0x1E6C70 | two versions 0xE64D0 / 0xE6824 (static on/off) | - |
| Red vignette | radius clamp 5..90 | clamp **2..28** (smaller screen) | code-only |
| After | - | **Penance screen effect** 0x636AC -> 0x631AC (320 instr) and **Blackout screen effect** 0x57810 -> 0x57170 (424 instr), see section 11 | code-only |

## 4. Sound and music

- **`CAudioTransitions` (PS2 0x10F140-0x10FD38) is gone on PSP**: the entity that cross-fades music (`MsgPlayTransition`, play states pmStart/pmPlaying/pmFading/pmStopping). PSP music changes without that class. Code-only to switch off; sound thread knows the audio side.
- PSP music is ATRAC3 (`AT3BGMFLAG`, "ATRAC3 play/load thread"), own sound thread (0x85110, `soundThread`, `sound_lockSema`), PSP-only cues `AudioVoicesRespotted`. PS2 has `AudioFreezeSFX/UnfreezeSFX`, stream status names. PSP sound data already handled by 0153 PSP SOUNDS (needs PSP files).
- Full list of what is missing or different in the sound data: section 12.

## 5. Menus and options

- New-game options: PS2 = **Vibration** + Subtitles (0x1D0EE0); PSP = **Lighting** (brightness slider) + Subtitles (0xD279C). Code-only.
- PS2-only screens: `game_options_screen`, `extra_options_screen` (PS2 0x1D0C58, no PSP twin), `flauros_puzzle_screen` string, widescreen choice (`display_ws`, `display_4x3`). PSP has none of these (fixed 16:9).
- Save/load UI: PS2 memory-card screens (FileList_*, MEMCARD_*); PSP uses the system save dialog (SECURE.BIN, MC_Icon.png/MC_New.png/MC_Pic.png, `LoadFailRetry`, `MCMsg_DeleteConfirm`, libpng for icons). Platform only, nothing to port.

## 6. Controls

- PSP pad class `CPSPStndController` vs `CPSX2StndController` (PS2 0x1924C0, ctor differs most).
- PS2-only input queries: `INQ_CAMERA_PITCH` (right stick camera), `INQ_ACTN_JUMP`, `INQ_ACTN_STRAFE`, `INQ_ACTN_FIRE`; rumble messages (`MsgStart/StopBig/SmallRumble`, `CheckPadRumbles`). PSP has the same 10 basic queries without those. PC keeps PS2 controls; a PSP mode could only remove things (not useful).
- **Stick dead zone differs (code-only).** Player stick read PS2 0x12F020 / PSP 0x2CF74: both zero the stick when x² + y² < r². PS2 r = global 0x33836C, default **0.45**, and a controller attribute (case 2 in PS2 0x193A30) can change it per level. PSP r = **0.35** hard-coded (0.1225 = 0.35²). The stick curve is the same on both ((128 - raw) / 128, squared, sign kept).
- Button layout is **data, not code**: both builds map pad bits to message names given by controller attributes (PSP 0x94748, PS2 0x193A30). PSP pad read 0x942F8 swaps Circle and Cross when the PSP system "confirm button" setting asks for it. PSP also has a controller float (field 0xCC, default 0.3, attribute 0 forces 0.7) with no reader found in the pad code.
- PS2 `cThreatController` (0x168968 / 0x168A90) also keeps threat x 1024 as an integer (global 0x3386B4); PSP keeps only the float. Most likely the PS2 rumble/heartbeat strength, nothing to port.

## 7. Loading, files, system

- PSP reads `disc0:/PSP_GAME/USRDIR/`, UMD retry code, power/suspend callbacks (`ExitGame`, `GameRequestPause/Resume`), `libfont.prx` (system font; PS2 uses its own FontEUR/FontJAP). PMF movies instead of PSS (already handled by movie_port). Splash `splash272*.jpg` per language (PS2 `splash_n4/p4`).
- PSP texture cache (`Tex Cache Break`), PSP RW pipelines (PspAtomicLite, PspWSAllInOne, PspImmInstance, PspSubmitNoLight) instead of PS2 VU pipes. Platform only.
- Build tag in PSP: "RC15, 17/08/07, 17881, GOING TO KONAMI AND BABEL".

## 8. PS2-only debug leftovers (no PSP version)

Boot menu / QUICK BOOT, enemy debug toggles (Show Enemy States/Paths/Awareness, Disable All Ai), Bloody Feet / Blood Multiplier, Framerate Smoothing, Multi-Ticks, CPU clock, memory stats, light-buffer debug views. Not gameplay. (PSP keeps the `OptBloodyMess`/`OptBloodyPrints` options, same as PS2.)

## 9. What a PSP mode / hybrid can use

| Feature | Already | Still to do | Needs PSP files |
|---|---|---|---|
| Flashlight look | 0160, 0217, 0218 | radius 50, falloff 4, no ambient helper | no (0218 room colours yes) |
| Rain pass | - | port PSP rain pass 0x64BDC | no |
| Motion blur | - | PSP one-pass blur | no |
| Red vignette size | - | clamp 2..28 | no |
| Brightness | 0151 | - | no |
| Bloom | 0181/0182 | - | no |
| Music transitions | - | option to skip CAudioTransitions | no |
| New-game Lighting option | - | Lighting instead of Vibration in PSP mode | no |
| Blackout screen effect | - | port PSP 0x57170 | no |
| Penance screen effect | - | port PSP 0x631AC | no |
| Bloom blending between areas | check 0181/0182 | port PSP 0x61950 / 0x616B0 if not already | no |
| Stick dead zone | - | 0.35 instead of 0.45 in PSP mode (small, optional) | no |
| Sounds, models, rooms, textures, sky, movies | 0153-0183 | - | yes |

## 10. Not covered / limits

- About 10% of PSP game code by size has no PS2 twin. Section 11 sorts the biggest part of it. The rest is small functions, PSP system code and UI layout.
- The match is automatic (size, calls, constants, strings, field offsets); callee agreement 87%, so a few pairs are wrong (example: the player stick functions were paired wrongly and were found by hand).
- The constant check compares numbers per function pair. It cannot see a change that keeps the same numbers (for example a swapped `<` and `>`). The call check was too noisy to read pair by pair.
- Not decoded yet: the exact maths of the PSP rain, blackout and penance passes (what they draw is known, the formulas are not written out).
- Nothing here was run in game.

## 11. Deeper pass (2026-11-19)

Every matched PSP/PS2 function pair (3,976 game pairs) was compared for float constants, integer constants and strings, after folding in small helpers each compiler inlined. 358 pairs had different floats. After removing compiler noise (constants folded together like -5 x 0.5 = -2.5, reciprocals like 0.25 vs 4, 180/pi, 2^32, misreads) and constants that only moved to a nearby function, about 90 were left, and each was read by hand.

**Real differences found**
- **Stick dead zone** PS2 0.45 vs PSP 0.35 (section 6).
- **Blackout and Penance screen effects are drawn on PSP only.** Both builds have `cBlackOutFSE` and `cPenanceFSE` with the same settings (e.g. blackout 0.975 / 0.3 / 0.1 in both constructors), but on PS2 nothing reads the objects after they are made (PS2 globals 0x338608 / 0x33865C are only set and cleared). On PSP the post-FX manager draws them: blackout 0x57170 (animated with sin waves, 16:9 aware, 64-step grid) and penance 0x631AC. Same for **`CFullScreenRain`**: PS2 has the class and its Update (splash spots) but no draw code; PSP adds the 3 draw functions (0x64BDC, 0x63F88, 0x64464). Origins came out on PSP first, so these look like PSP effects the PS2 port dropped. Code-only. Worth a look in game to confirm the PS2 shows nothing for them.
- **Bloom blending between areas** (PSP only): 0x61950, called by the PSP bloom pass 0xE4DB8, walks the list of `CBloomCfg` objects (0x1EAC58) and blends their settings by distance, with a smooth (sin) fade and a `powf` falloff, into the live bloom values (0x1F1638..0x1F165C: threshold 0.4, 0.3, colour 1,1,1,1, 6, 1, 1.5, 0). PS2 has no such blending. May already be covered by 0181/0182.
- **PSP frame timer**: main loop PSP 0xD6D30 keeps a 16-frame average frame time (1e6 microseconds, 0.033 s start value). Platform only.
- **Confirm button swap** and **threat-to-rumble integer** (section 6). Platform only.

**Checked and the same** (differences were compiler noise or platform): gravity 9.81 in the player, enemy and zone code, cameras (CTnf, constraint, bike, FMA), weapons and projectiles, range damage, spawners, triggers, smashables, AI navigation and state code, cheat messages (same 10 on both), torch shadow size choice (both pick 0/64/128/192/256 from the zone setting), CFogConfig (matched pair; PSP only draws it with Im3D).

**Platform-only differences** (nothing to port): HUD and menu layout numbers (480x272 vs 512x448; PS2 text scales 0.5626 / 0.7507 / 0.875 / 114), save/load, sound thread, file paths, texture cache, and the PSP GE post-FX code (about 2,500 instructions in 0xE3000-0xE8000).

**Integer constants**: the differences in gameplay code are object sizes (PSP objects are smaller), struct offsets and switch sizes (for example `CForceItemTrigger` attributes 37 on PS2 vs 35 on PSP). No gameplay value change found.

**Unmatched PSP game code, biggest parts** (instructions): GE post-FX about 2,500, rain draw 1,180, save system about 1,000, sound thread about 650, UI about 600, blackout 424, bloom blending 331, penance 320. Everything over 70 instructions was looked at.

Tools for this pass (scratch, copied to `psp-eboot/tools/`): sem.py (per-function constants), diff2.py (pair diff), ffilt.py / ffilt2.py (noise filters), ifilt.py (integers), fctx.py / cand.py (show a constant in context). Lists: `psp-eboot/float_diffs_filtered.txt`.

Tools: `psp-eboot/tools/*.py` (paths point at a cloud scratch folder; edit `bins.py` B= to rerun). Order: funcs.py, match.py, align4.py (m5), align5.py (edit to read m5 write m6, then m6 to m7), then report/tus/mdis/tu/callers/best for reading.

## 12. Sound and music: what is missing or different (2026-11-19)

Source: `tools\recomp\audio_audit.py compare` run on the PC 2026-11-05 (PS2 ISO vs PSP Data). Full output copied to `audio-psp-compare/audio_compare.txt`; older summary in `audio-psp-compare/findings.md`. PS2 has 303 sound files (zones + characters), PSP 263. Waves in all: PS2 787, PSP 799. Both use the same format (RenderWare Audio 0x1C020037, PS-ADPCM), so any PSP wave plays unchanged on the PS2 sound path.

Lengths below are worked out from size and rate (PS-ADPCM = 16 bytes per 28 samples), not listened to.

### 12.1 Clips that exist only on PSP (33)
Missing from every PS2 file. Monster takes first, then world sounds.

| Clip | PSP rate | Used by | What it adds |
|---|---|---|---|
| 2back_tnfvox2 | 22050 | Two-Back (2back, 2backnotnf) | 2nd grab voice (cue 2back_tnf) |
| bigcar_spotted2 | 16000 | Carrion Mother | 2nd "spotted" |
| bigcar_walk1 | 16000 | Carrion Mother | 3rd walk step |
| bo_cal_idle1, bo_cal_idle2 | 11025 | Caliban, Caliban boss | idle has 3 clips instead of 1 |
| bo_cal_walk1, bo_cal_walk4 | 32000 | Caliban, Caliban boss | walk and run have 4 clips instead of 2 |
| car_rangeattack2 | 22050 | Carrion | 3rd ranged attack |
| car_walk2 | 16000 | Carrion | 3rd walk step |
| nurse_foot5 .. nurse_foot8 | 14500 | Nurse, Nurse (sanitarium) | footsteps 8 clips instead of 4 |
| rem_attack2 | 22050 | Remnant (invisible man) | 3rd attack |
| rem_idlevox2 | 16000 | Remnant | 3rd idle voice |
| sd_idle2, sd_idle3 | 22050 | Sad Daddy (+ tongue) | idle 3 clips instead of 1 |
| sd_tentidle3 | 22050 | Sad Daddy | 3rd tentacle idle |
| ten_idle3, ten_idle4 | 22050 | Sad Daddy | aggressive tentacle idle 4 clips instead of 2 |
| sj_grunt4, sj_step4, sj_walk3, sj_tnfhit3 | 16000-22050 | Straitjacket (all 3 kinds) | 4th grunt, step, walk; 3rd grab hit |
| door_sanswing | 22050 | 62 Cedar Grove Sanitarium rooms | swinging door |
| thea_claspdoor | 22050 | 33 theatre rooms | clasp door |
| door_wood | 16000 | 17 rooms (hospital, Dark hospital, to_ho) | wooden door; on PS2 the hospital lobby cue plays nothing (data bug, fixed by 0150/0153) |
| doord_metal | 16000 | 13 Dark hospital rooms | dark metal door |
| lift_open, lift_close | 18000 | hospital elevator rooms | elevator doors |
| teleport | 16000 | 17 theatre rooms | mirror teleport; on PS2 the costume store cue plays nothing (data bug, fixed by 0153) |
| townca_mas2 | 11025 | to_ca, to_ca_r, to_mo | town ambience layer (on PS2 cue townho_rock2 plays townca_mas3 instead) |
| townho_garbage2 | 18500 | to_ho | 3rd garbage sound |

Where a world sound (doors, lift) is missing on PS2, the PS2 zone files don't name it at all: those areas use the shared PS2 `do_*` transition sounds instead, so it isn't silent except for the two data bugs.

### 12.2 Cues with fewer clips on PS2 (21 cues, 46 places)
| Cue | PS2 clips | PSP clips |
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
| townho_rock2 | townca_mas3 | townca_mas2 (other clip) |

### 12.3 Ambience loops cut short on PS2 (41 loops)
This was missed in the first summary. These loops are much shorter on PS2, so they repeat more, and a few are cut to a fraction of a second. Most are also at a lower rate.

| Loop | Area | PS2 | PSP |
|---|---|---|---|
| darktown_vox | to_darkstreet | 0.5 s | 20.7 s |
| cult_layer | eg_cult | 5.4 s | 32.5 s |
| townca_murmur | to_th | 0.2 s | 13.4 s |
| thea_arielbscl / r | th_1_backstagecorridor | 0.2 s | 8.6 / 7.0 s |
| townca_mas1 / mas3 | to_ca, to_ca_r, to_mo | 0.5 / 0.3 s | 12.4 / 11.9 s |
| townca_debris | to_ca, to_ca_r, to_ce | 0.5 s | 12.0 s |
| townho_rock1 | to_ce, to_ho, to_sa | 0.4 s | 11.7 s |
| darktown_set1 / set2 | to_darkstreet | 0.8 / 0.6 s | 6.0 / 7.2 s |
| darktown_amb | eg_stairs, to_darkstreet | 4.5 s | 9.0 s |
| townca_amb | to_ca, to_ca_r, to_lumberyard | 1.9 s | 12.7 s |
| townho_amb, townho_gates1 | to_ho | 2.8 s, 3.4 s | 12.8 s, 11.9 s |
| townsa_amb, townsa_windl / r | to_sa | 4.4 s, 5.7 s | 9.0 s, 13.1 s |
| townca_windl | to_ca, to_ca_r, to_mo | 3.0 s | 5.4 s |
| townce_windl / r | to_ce | 4.5 s | 9.1 s |
| motel_alley1l / r, alley2l / r | motel alleys | 4.6-4.9 s | 13.8-15.5 s |
| motel_alley1dpound | mo_1_alley1_d | 3.2 s | 11.0 s |
| motel_dblbayambl / r | double bays, pool area | 4.1 s | 13.9 s |
| motel_dblbaydambl / r | dark double bays, pool | 0.2-0.3 s | 2.0 s |
| motel_emplbayambl / r | employee / single bays | 5.3 s | 17.0 s |
| motel_gates1 / 2 | courtyard, bays | 3.4 / 3.2 s | 11.9 / 10.0 s |
| motel_gatesdark1 / 2 | dark alley, bays, pool | 5.9 / 5.2 s | 12.2 / 10.2 s |
| motel_trash | mo_1_singlebays | 4.5 s | 12.1 s |
| motel_walkway3l / r | mo_2_walkway3, walkwaypool | 5.2 s | 10.5 s |
| san_meztone | sanitarium corridors | 8.1 s | 17.4 s |

### 12.4 Lower sample rate on PS2 (229 waves, 449 places)
- PSP rate higher: 208 waves. Most common: 16 kHz -> 22 kHz (62), 15 -> 22 (35), 14.5 -> 22 (30), 18 -> 22 (12), 18 -> 32 (11), 20 -> 26 (8). Monsters are mostly 14.5 kHz on PS2 against 22 kHz on PSP.
- PS2 rate higher: 5 waves (2back_idle1/2 14.5 vs 11 kHz; motel_dblbaydambl/r 32 vs 8 kHz, but cut short, see 12.3; door_jammed 22 vs 16 kHz).
- Same rate, different length: 16 waves (most are the cut loops in 12.3, plus footstep_stone3, motel_poolwalkway, motel_roomtonewind, townho_hospintro).

### 12.5 Cue settings (7 cues, 381 places)
Only the background voice cues differ: vox_motel1/2 (53 motel zones), vox_san1/2/3 (65 sanitarium zones), vox_theatre1/2 (40 theatre zones). Setting word 9 of the cue is 0 on PS2 and 1 on PSP. What that word does isn't decoded yet (a flag on the cue: loop, 3D or similar).

### 12.6 Moved, not missing (restructure)
- 107 waves the checker lists as "only on PSP" are on the PS2 in another file. Travis's sounds (weapons, combos, footsteps in blood, panting, heartbeat, radio static, pickups, Nurse grab voices) live in one shared PS2 bank, `AudioPlayer` (618 KB); on PSP each Travis file carries them.
- Door and area-change sounds (motel, theatre, town, sanitarium doors, ui_teleport*, ui_fallhole...) are in 40 small PS2-only `do_*` files plus `hospitaldoor`, shared between rooms.
- Cutscene sound: PS2 .ads inside IGC.ARC; PSP inside the PMF movies.

### 12.7 Music and movies
- Music: same tracks, same lengths. PS2 = RenderWare stream, PS-ADPCM stereo ~44.1 kHz, ~403 kbps; PSP = ATRAC3 stereo 44.1 kHz, ~132 kbps. By bitrate PS2 should sound a little better (not listened to).
- Music only on PS2: MENU.RWS and SCN01.RWS.
- Movies: PSP has 45 PMF files, PS2 60 PSS files (PS2 has a 4:3 and a 16:9 copy of each, "N"/"W"). PSP-only movies: CLIMAX, KONAMI, LEGAL, ICON1, GOMOVIE_E3, BGMOVIEJAP, SCENE21A/B and the per-language warning/RECC screens; the movie threads cover these.

### 12.8 Code differences in the sound system (from the EBOOT)
- `CAudioTransitions` (music cross-fades, `MsgPlayTransition`) exists only on PS2 (section 4).
- PS2 has the messages `AudioFreezeSFX` / `AudioUnfreezeSFX` (registered in the Audio::Manager constructor PS2 0x10BCA8) and the stream status names; PSP has none of these.
- PSP only: the `AudioVoicesRespotted` message, its own sound thread (0x85110, `soundThread`, `sound_lockSema`, `sound_status_eventflag`), ATRAC3 music threads (`ATRAC3 load/play thread`, `AT3BGMFLAG`) and the sceSasCore voice mixer. PS2 uses libsd/sdrdrv/RWA on the IOP instead.
- The rest of the Audio::Manager code (cue lookup, 64 cue slots, wave dictionary loading) has PS2 twins in the function map; the constant check found no gameplay change there.

### 12.9 What the PSP SOUNDS option already covers
0153 (PSP SOUNDS on) swaps in the PSP zone and character files, so 12.1-12.5 should come with it (not checked in game): extra clips, more variety, full-length loops, PSP rates and cue settings. With it off, only the two data bugs are fixed. Full PSP rates need the 8 MB sound RAM patch (0152). Music and movies are separate (movies: movie_port).

### 12.10 Not checked
- No listening test; the music wasn't decoded.
- Cue setting word 9 not decoded.
