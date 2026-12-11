# How Silent Hill: Origins works inside (game_mechanics.md)

A plain-words guide to the game's engine systems: how each room picks its flashlight and shadow type, how
lighting, fog, mirrors, effects, menus, textures, sound, music, movies and loading work, and where the PS2 and PSP
versions differ.

- PS2 = SLUS_217.31 (the game we port). PSP = ULUS10285 (`BOOT.BIN`, used for PSP mode).
- Addresses like `0x179C80` are PS2 code addresses unless marked "PSP". They match the names in the decomp
  (`sho-decomp-clean/decomp/FUNCTIONS.md`, `FUNCTIONS_BY_AREA.md`).
- **(guess)** marks anything worked out but not proven. Everything else was read from the game code, decoded
  from F9 captures, or measured from the disc files. Unless it says "seen in game", it comes from reading the
  code, not from playing.
- Written 2026-11-26 from the decomp, PSP_DIFFERENCES.md, PS2_PSP_DIFFERENCE_LIST.md, IOP_MODULES.md,
  QUIRKS_RANKED.md, the laptop's `build\zone_shadows_czone.txt` and the notes from earlier threads.
- Checked line by line against the decomp source on 2026-11-26 (second pass). The fixes from that pass are listed
  in "What the 11-26 check changed" at the end.

---

## Contents

1. [The big picture: how one frame is made](#1-the-big-picture-how-one-frame-is-made)
2. [Rooms (zones) and their settings](#2-rooms-zones-and-their-settings)
3. [Room types: what CZone command 9 does](#3-room-types-what-czone-command-9-does)
4. [The flashlight](#4-the-flashlight)
5. [Flashlight shadows](#5-flashlight-shadows)
6. [Ground shadows (the blob under characters)](#6-ground-shadows-the-blob-under-characters)
7. [Room lighting and character lighting](#7-room-lighting-and-character-lighting)
8. [Fog](#8-fog)
9. [See-through things, fire and smoke](#9-see-through-things-fire-and-smoke)
10. [Screen effects](#10-screen-effects)
11. [Mirrors](#11-mirrors)
12. [Textures](#12-textures)
13. [2D: menus, HUD, text and pictures](#13-2d-menus-hud-text-and-pictures)
14. [Sound effects](#14-sound-effects)
15. [Music](#15-music)
16. [Movies and cutscenes](#16-movies-and-cutscenes)
17. [Files, loading and streaming](#17-files-loading-and-streaming)
18. [PS2 vs PSP: quick table](#18-ps2-vs-psp-quick-table)
19. [Still unknown](#19-still-unknown)

---

## 1. The big picture: how one frame is made

The PS2 has two main chips for this game: the **EE** (the main CPU, runs the game code) and the **IOP** (a second
CPU that reads the disc, plays sound and reads the controllers). Drawing goes EE -> **VU1** (a small vector chip
that turns models into triangles) -> **GS** (the chip that paints pixels). The game is built on **RenderWare**
(RW), a ready-made engine, with Climax's own code on top.

One frame, in order:

1. **Main loop** `0x1F5DD0` calls the per-frame step `0x1D7DD8` (the decomp names it "ShutdownGameSystems", which
   is wrong: it runs every frame). That step sends the frame's messages and makes small off-screen pictures that
   must exist before the room is drawn: inventory item pictures (item cameras, `0x1F0E88`) and **one**
   ground-shadow picture per frame (`0x167358`, section 6).
2. **Render** (the render message `0x6F8910`, handled by the zone at `0x179A18`):
   1. The flashlight slots are set up and, in type-2 rooms only, the torch draws its depth/silhouette picture
      (`0x143268` -> `0x142E80`), see section 5. (Older notes called `0x1D8458` "Render"; it is really the pause
      handler.)
   2. The room is drawn by the zone renderer `0x179C80`. This picks one of the room types (section 3). Inside
      it: level, props, characters, blood, see-through objects (fire, smoke, glass), fog sheets and the torch lens
      flares (`0x146880` -> `0x145418` works out how straight a torch points at the camera, `0x1459D0` draws the
      flare quads). The visible torch beam is the `fx_light_beam` effect model, not code here.
   3. **Screen effects** (`0x1E43B0`): bloom, depth tint, film grain, motion blur, red damage border (section 10).
   4. **2D** on top: HUD, prompts, menus, text (section 13).
3. **Show the picture**: at the TV's vertical blank (vsync) the interrupt handler `0x1F0B90` -> `0x1F0158` flips
   which of the two screen buffers is shown (`0x1EFFA8` writes the display registers) and also draws the screen
   fade strip used for fades and loading. The game normally runs at
   30 frames a second (one new picture every 2 vsyncs).

The room renderer also has a fixed **draw order by "render group"**. Every model piece (RW "atomic") has a group
byte (`RpAtomic +0x63`, the high byte of `+0x62`); the low byte `+0x62` is its **light group** (section 7). The
draw call `0x25EA78` sorts visible pieces into lists by group (`0x7043B0`), then `0x25ECA0(mask)` draws chosen
lists. That is how the game draws "level first, then characters, then blood, then see-through", and how it can
draw only the shadow casters for the flashlight camera.

The groups, as read from every place in the code that sets the byte (all values below are bit masks):

| Group | What is in it | Set by |
|---|---|---|
| 0x01 | everything by default: characters, Travis, most props | every new model piece and clone (`0x2552E0`, `0x255558`) |
| 0x02 | room objects whose own setting (entity record kind 0) is 3: drawn late with blending | `0x13B438` -> `0x13BA58` |
| 0x04 | room objects whose own setting is 1: drawn **with the room**, so the light picture darkens them like walls | `0x13B438` -> `0x13BA58` |
| 0x08 | nothing sets it, so this list is always empty | |
| 0x10 | flashlight-shadow casters: the characters' **shadow models** (`*_shadow.dff`) and items lying on the floor | `0x166FE0`, `0x167468` (on/off), `SetupItem` `0x191B50` -> `0x192138` |
| 0x20 | the **ground-shadow blobs** under characters (each blob's own piece, drawn by `0x166278`) | `0x165EF0` |
| 0x40 | the **mirror reflection** copies (up to 32 cloned pieces) | `CPlayerReflector` `0x139660` -> `0x13A328` -> `0x13A5D8` |

(Older notes said 0x04 = Travis and 0x11 = items; both were wrong. Which kinds of room object carry setting 1 or 3
is in their data, not in code.)

---

## 2. Rooms (zones) and their settings

The game world is cut into **zones** (rooms or outdoor areas). There are **214** in the shipped game. Each is a
member of `SH.ARC` holding the room's models, its textures, its sound list and the game objects in it. One of
those objects is the **CZone** entity, which carries the room's settings as numbered commands. The parser is
`0x176F08` + `0x177160` (PSP `0x7B414` / `0x7B610`).

Commands that matter for drawing:

| Cmd | Name | Where it is kept | What it does |
|---|---|---|---|
| 9 | **room type** (mode) | CZone `+0xC0` (PSP `+0xB0`) | which renderer draws the room (section 3) |
| 10 | outdoor flashlight on | CZone `+0xC4` (PSP `+0xB4`) | lets the flashlight light an outdoor room (type 3/4) |
| 11 | ground-shadow strength | global `0x338698` (PSP `0x1EACD8`) | how dark the blob under characters is (section 6) |
| 12 | level casts flashlight shadows | CZone `+0xC8` -> global `0x3384B0` (PSP `+0xB5`) | on: walls and furniture cast shadows; off: only characters and items do |
| 13 | flashlight shadow map size | CZone `+0xCC` -> global `0x33849C` | 0 = 256, 1 = none, 2 = 64, 3 = 128, 4 = 192, 5 = 256 pixels square; then snapped to the nearest of the 5 sizes at `0x690DA0` (`0x143268`) |
| 14 | light buffer size | CZone `+0xD0` -> global `0x3384A0` | PSP: 2 = full screen (480x272) light buffer instead of 256x160. **PS2 stores it but nothing reads it**, so it does nothing on PS2 |
| 15 | light-picture softening | CZone `+0xD4` -> global `0x3384A4` | the half-size blur of the light picture (`0x1E7700`, section 3). On in every shipped room ("c0" in the table) |
| 16 | unknown | CZone `+0xD8` | an on/off value ("c1"); nothing found that reads it |
| 17 | unknown | CZone `+0xDC` | a number ("c4"; 2 only in ho_1_examroom); nothing found that reads it |
| 18 | bloom on/off | CZone `+0xE0` -> bloom switch `0x33E6F4` (through `0x1E48C8`) | turns the bloom screen effect on for the room ("c8"; on in dh_1_exterior, dh_1_hallway, dh_1_room, dh_2_shrine, eg_cult, ho_b_storeroom) |

What the shipped rooms use (PS2 disc, from `zone_shadows_czone.txt`):

| Setting | Values in the 214 rooms |
|---|---|
| Room type (9) | type 2: 180 rooms, type 3: 20, type 4: 4, type 0: 10. **Types 1 and 5 are never used.** |
| Outdoor flashlight (10) | on only in **IntroRoad** (the opening road) |
| Ground-shadow strength (11) | 0.125 in 189 rooms; from 0.0 (Dahlia's house outside: no ground shadows) to 0.5 (theatre lobbies and stairwell) |
| Level casts (12) | on in 210 rooms; off in eg_cult, ho_1_lobby, sa_2_eastcorridor, sa_2_mezzanine |
| Shadow map size (13) | 256 in 212 rooms; 128 in sa_2_mezzanine_d; 64 in th_1_auditorium |
| Light buffer (14) | full screen in 6 dark-sanitarium rooms (dayroom, far west staircase, female dorm 3, female seclusion, male seclusion 2 and 3, all `_d`) |

PS2 and PSP settings are the same except in 6 rooms: ho_1_elevator ground shadow 0.2 on PS2 vs 0.125 on PSP, and
the "level casts" switch is flipped in 5 rooms (off on PS2 only: ho_1_lobby, sa_2_eastcorridor, sa_2_mezzanine; off
on PSP only: th_1_auditorium, th_1_auditoriumclosed).

**Each room has two copies of its level.** CZone `+0x58` is the normal level (bright, white vertex colours, the
one you see) and `+0x5C` is a **dark copy** (same shapes, dim grey vertex colours, average about 15-27 out of 255).
The dark copy is only for the flashlight's light picture (section 4). The PSP has one level per room with dim,
coloured baked light instead.

Room names: `ho_` hospital, `sa_` sanitarium, `mo_` motel, `th_` theatre, `to_` town, `dh_` Dahlia's (burning)
house, `eg_` end game, the number is the floor (`b` basement, `e` = second visit), and `_d` = the "Otherworld"
(dark) version of the room.

---

## 3. Room types: what CZone command 9 does

The zone renderer `0x179C80` looks up the room type in the table at `0x696E20` and runs that type's draw
function. Before and after, it resets the drawing state (`0x178AC8`, `0x1D8340`) and finishes with see-through
objects (`0x179558`), flashlight beams/flares and screen effects.

### Type 0: plain room (`0x1794D0`)
Used by 10 rooms: the hospital's first-visit hallways, lobby and elevator, and the theatre lobby. These are lit
rooms where the flashlight adds nothing to the walls.
- Fog on, level drawn, groups 0x0D (0x01 + 0x04 + 0x08: characters and props), blood (`0x158D90`, the blood
  drops and pools drawn as textured quads), fog off, then groups 0x62 (0x02 + 0x20 ground shadows + 0x40 mirror
  copies).
- No flashlight light picture, no flashlight shadows. The flashlight still lights **characters** through the RW
  spot light (section 7).

### Type 1: nothing
The renderer draws no level at all. No shipped room uses it (probably for loading/blank screens **(guess)**).

### Type 2: dark room with flashlight and flashlight shadows (`0x178FF0`)
180 rooms: almost every indoor room. This is where the game's look comes from. Step by step:

(Read from the code in this order. If the room has no dark copy the plain type-0 path is used instead.)

1. The main camera is moved into the **dark copy** of the level.
2. For each lit flashlight (list `0x33847C`, `0x146940`): if the torch has a shadow map (`torch+0x1A0`), the
   shadow pass `0x144CC0` + `0x143F48` runs (section 5). `0x146940` only does this while the player's room is
   type 2.
3. The dark copy is drawn, colour only, into the frame, together with group 0x20 (the **ground-shadow blobs**,
   so they darken the light picture). This is the "how lit is it without the flashlight" base.
4. The flashlight passes `0x1469C8` -> `0x143430` run per torch: the **TorchLight** texture (64x64, in Travis's
   texture pack) is projected from the torch like a slide projector and **added**. Shadowed spots get no torch
   light.
5. Softening `0x1E7700` when cmd 15 is on (`0x3384A4`, on in every shipped room): the light picture is shrunk to
   half size with smoothing and stretched back (a cheap blur).
6. `0x247AA8` copies the green channel into alpha and clears the colour. The frame's alpha now holds a grey
   **light picture**: dark-copy light plus flashlight, capped at 2x.
7. The main camera goes back to the normal level. Fog on. The normal (bright, textured) level is drawn, then
   **group 0x04** (room objects that belong with the walls).
8. Then the whole screen is **multiplied** by the light picture (`0x1E7458`, which copies the screen onto itself
   in 32-pixel strips; mode `0x3384BC`: 0 = "Cd x As", 1 = the same with a fixed half strength, 2 = "Cs x Ad +
   Cd"). This is the moment the room and group 0x04 go dark except where the flashlight points.
9. Groups 0x01 and 0x02 (characters, Travis, most props) are drawn **after** the multiply, so the light picture
   does not darken them; they get their light from RW lights instead (section 7).
10. Blood (`0x158D90`), then group 0x40 (mirror copies, see section 11), fog off.

In short: **screen = (textured room + group 0x04) x (dark room light - ground shadows + flashlight light)**, then
characters on top.

### Type 3 and 4: outdoor (`0x1792E8`)
Type 3: 20 rooms (IntroRoad, the town streets `to_*`, motel outside areas, Dahlia's house outside). Type 4: 4 rooms
(Dahlia's house inside rooms and shrine, motel pool area). Both use the same function, which takes no type flag
(the 1/0 seen in the table is never read). The only two differences:
- Type 3 sets the film specks' strength `0x3386A8` to 0.25 (all other types 1.0), so the scratches and specks of
  the grain effect are four times fainter outdoors (section 10).
- Type 4 turns **black fog** on for the see-through pass (`0x179558`), so fire and smoke fade to black with
  distance.

Draw order: fog on, level, blood, (outdoor flashlight, below), groups 0x0D, fog off, group 0x20 (ground shadows),
the fog sheets (`0x160468`, with the room's fog colour), then group 0x02 with blending.
- **Outdoor flashlight:** the function has its own flashlight pass (dark copy + `0x1469C8` -> `0x143430`), but
  only if the room's command 10 is on **and** the global `0x3384B8` is 0. On the PS2 disc that global is 1 and no
  code ever writes it, so **the PS2 never lights IntroRoad with the flashlight**; the beam you see there is the
  `fx_light_beam` effect model, not real light. The PSP has no such global (`0x7C008`), so on PSP the flashlight
  really does light IntroRoad (with a full-screen 480x272 light buffer and its stencil shadows).

### Type 5: dark room with flashlight but no shadows
Same function as type 2 (`0x178FF0`); the shadow pass is skipped. No shipped room uses it.

### The flashlight "area switch"
The area switch at `0x338474` (PSP `0x1EA8E8`) is set through `0x146860` when the room type is 2 or 5. A second
word `0x338478` goes with it: 1 in type 2, 0 in type 5, and the room's cmd 10 (outdoor flashlight) in every other
type. On PS2 the switch only changes the flashlight's RW light flags (on/off for characters); it does not draw the
beam.

---

## 4. The flashlight

**The object:** `CSpotLight`, created in `0x142130` (PSP `0x4109C`). Same data on both: 30-degree cone (the code
also mentions 45), TorchLight 64x64 texture (plus acid/football/pumpkin/symbol variants for the costume torches),
attribute 7 = 0.3. The code's own defaults before the data is read: cone 1 radian, light radius 200, the torch
camera's near plane 0.25 (never below 0.1) and far plane 200. The data settings (`0x1429C0`): 2 = cone in degrees,
7 = distance behind the lens, 8 = on/off, 5 = the light switch. The torch is projected from just behind the camera
lens: near clip = attr7 / tan(cone). Messages `PlayerTorchOn/Off`, `MsgUiTorchOn/Off`, `TimeTorchOn` turn it on and off.

**Two jobs, done separately:**
1. **Lighting the room**: the light picture of room type 2 (section 3). This is a picture trick, not a real
   light. It is "flat": the PS2 torch pass `0x143430` does not look at which way a wall faces (it uses the
   pre-lit level), so floors and far walls get the same torch texture brightness as walls facing you.
2. **Lighting characters and props**: a real RW light. The PS2 makes a soft spot light (type 0x82, radius 200) plus
   an ambient helper light (type 2) and adds both to the world. Per vertex the PS2 gives
   128 x min(1, 2 x (facing towards the torch)) **(measured from capture packets)**.

**Torch pools on single objects:** `0x1436F0` (called per torch from `0x146BF0`) draws a torch's texture onto one
face of a model's bounding box, clipped to the cone and the screen (a GS fan). It is a per-object extra, not the
room light pass.

**PSP flashlight differences** (PSP `0x42B74`):
- Only the spot, no ambient helper; radius **50**; a PSP-only falloff value **4.0**.
- The room's light buffer is a separate small picture (256x160 at PSP VRAM `0x170000`, or 480x272 when cmd 14 =
  2). The level is replayed into it without textures or fog, then the torch is **added** as
  2 x texture x (two white point lights: one at the torch, one 1.5 m behind it, falloff 1 / (1 + 0.05 d^2)). That
  buffer is then smoothed up to full screen and multiplied over the scene (`0xE74E4`, x1).
- So on PSP the torch does fade with distance and does care which way surfaces face; on PS2 it doesn't.
- PSP rooms carry their own coloured baked light (for example the lobby is greyish, the east corridor warm
  yellow-brown) where the PS2 dark copy is plain grey.

**Where this is in our build:** PC Settings FLASHLIGHT = PS2 / PSP / Enhanced. PS2 copies the PS2 maths, PSP the
PSP maths (`0160`, `0217`, `0218`, `2154`-`2157`), Enhanced = PS2 look with every object casting shadows and the
Shadow Resolution choice. The mirror-spot and glow fixes are `2148`, `2149`, `2170`.

---

## 5. Flashlight shadows

Only in room **type 2** (`0x143268` and `0x146940` both check the room type). The shadow map is made from the
torch's point of view by `0x142E80` (called through `0x143268`), then used in `0x143F48` (depth map only), then the
result scales the torch light in `0x143430`.

### Which kind of shadow map
`0x142E80` makes one of two kinds, chosen by global `0x3384B0` (= CZone cmd 12 "level casts"):

| `0x3384B0` | Kind | What casts | What receives | How it is tested |
|---|---|---|---|---|
| 1 (210 rooms) | **depth map** | the level (world flags 0x32B) **plus** shadow models and floor items (groups 0x18, mask 7) | the dark level only | the receiver's depth step is bigger than the stored one -> shadow |
| 0 (4 rooms, and every cutscene) | **silhouette** | only shadow models and items (groups 1/2 drawn white; level drawn black, depth only) | the dark level | no depth test: anything behind a white silhouette is shadow |

During in-game cutscenes the cutscene's streamed-sound player (`0x187608`, when its cutscene flag `+0x74` is set)
calls `0x1789E0(zone, 1)` as its stream starts, which sets the switch to 0, and `0x1789E0(zone, 0)` when it stops,
which puts the room's cmd 12 value back. So cutscenes with a sound stream use silhouette shadows. (Older notes
said `CIGCTrigger` `0x187758` does this; it doesn't. Seen in capture: the Remnant in sa_2_eastcorridor casts its
silhouette.) In silhouette mode the torch camera's ambient light is on and a white 256x256 quad with the torch
texture is drawn first.

### How the depth map works on PS2
- Picture size from cmd 13: 256x256 in almost every room (8 bits a pixel), 128 or 64 in two rooms.
- Pass 1 draws the level from the torch (its matrix at `spot+0x12C`, moved 0.005 forward) with a 64x1 grey ramp
  texture (`0x338494`) as depth: the colour is the distance, in **64 steps** of z / (z + 1). The map raster is
  `0x33848C`.
- Pass 2 draws the dark level from the camera, projects the map onto it (GS blend "Cd - Cs x As") with a half-step
  bias, and where the receiver is further than the stored step the pixel loses its torch light.
- Edges: the PS2 copies the result to itself with 16 sprite strips at a 2x2 offset (a 1-pixel box blur), so the
  edges are a little soft.
- The torch values on the level are worked out **per corner of each triangle** and blended across it (not per
  pixel). On big triangles this leaves soft dark "chords" under the curve, which is part of the PS2 look
  (copied in `4404`).

### What casts on PS2 and PSP
Same on both (decoded from both games' code):
- **Casters:** the **shadow model** of every fighting character (Travis and monsters; the simple `*_shadow.dff`
  body, not the real model), every **floor item**, and the **level** when cmd 12 is on.
- **Receivers:** the level only. Characters and props never get flashlight shadows on them.
- Characters you see in the shadow are their shadow models, so the shape is simpler than the real body.

### PSP differences
- PSP draws flashlight shadows **only in type-2 rooms** too, so IntroRoad, the town and the motel outside have none
  (the shadows you see there on PSP are ground shadows).
- PSP uses **stencil shadows** (per-torch loop `0x43EFC`, cone `0x4323C`, test `0x43800`); the map itself is made in
  `0x4241C` (= PS2 `0x142E80`) from `0x42984` (= PS2 `0x143268`).
- Edges are hard (nearest steps, no 2x2 blur).

### In our build
`2154`/`2155` copy the PSP/PS2 caster lists and per-room map size; `2156` adds the PS2 2x2 blur; Enhanced (`2151`,
`2165`, `2172`, `2173`) lets every object cast (except Travis) and use Shadow Resolution x1-x4 with soft edges.

---

## 6. Ground shadows (the blob under characters)

**Object:** `CGroundShadow`, set up in `0x165EF0` (made by the enemy constructor `0x11FE88`, kept at char `+0xEAC`),
drawn by `0x166278`, picture pass `0x1673F0`. PSP: setup `0x68480`, draw `0x68B40`.

How it works on PS2:
1. Each character loads its second clump from its file: the **shadow model** (`0x1666F8`), cloned and attached to
   the character's own skeleton, so it moves with the animation.
2. A private mini-world with a white light holds it. A camera 50 units above the character looks straight down
   (`0x166828`, flat projection, clip 0.1-250) and draws the shadow model into its own 128x128 picture (4 bits a
   pixel, black then 15 half-alpha whites). **Only one picture is redrawn per frame** (`0x167358`): the shadow
   whose character has moved the most since its last redraw, and only if that is more than 0.07. A still
   character keeps its old picture. At most 8 ground shadows exist (slots `0x338678`).
3. That picture is pasted on the ground under the character: 8 copies at 45-degree steps, 5 cm out, so the blob is
   soft. GS blend "Cd - Cs x As" (darkens what is there). The blob is render group 0x20, so in type-2 rooms it is
   drawn into the light picture (it darkens the light, not the textured floor directly).
4. Darkness = fade x **room strength (cmd 11)** x 1.4 x 31.875. Default strength 0.125, clamped 0..1.

PSP: all shadows share one camera drawing into 64x64 slots; one centred quad, colour 255 x fade x strength, PSP
reverse-subtract. Net: the PS2 blob is softer and about 4.5 times darker where its 8 copies overlap.

In our build: PSP SHADOWS / "shadow under characters" option (`0159`); `0246` keeps the blob 30 frames because the
game only redraws the shadow model every other frame (it blinked).

---

## 7. Room lighting and character lighting

### Rooms
- **Rooms are not lit by lights.** The level's brightness is baked into its vertex colours ("pre-lit"). The PS2
  sends level colours at exactly half (prelit / 2) and no RW light reaches the level (checked in lobby and Dahlia
  house captures).
- **Darkness is fog**, not lights: the GS fades the room to black by distance (fog colour 0). See section 8.
- In type-2 rooms the flashlight light picture does the rest (section 3).

### Characters and props
- Characters **are** lit by RW lights: ambient, directional and point lights from the level data (`CColorLight`,
  `CBaseLight`, `CFastLightSource` objects), plus the flashlight spot.
- **Light groups:** each light has flag bits (`RpLight +2`), each model piece has a group byte (`RpAtomic +0x62`
  low byte, set by `0x25EC78`). A light only reaches a piece if they share a bit (`0x25FCC0`). Travis's parts are
  group 5; the burning house's fire light is a directional light with flag 4. This is how the game lights Travis
  with the fire glow but not the room.
- **Face animation** is a morph (RpDMorph, plugin 0x122): Travis's head has 12 morph targets (eyes open, blink,
  smile, frown, brow raises and mouth shapes) mixed by weights each frame.

### PS2 vs PSP
- Light data (`CColorLight`, `CBaseLight`, `CBloomCfg`) is the same file data on both, but **33 ambient lights are
  brighter on PSP** and 19 fast light sources, 23 fog settings and the bloom differ (`light_compare.py`).
- PSP has a **Brightness** slider (5 notches, `0x1F1500`) = a gamma pass: gamma = 1 - n/8, also used on movies. PS2
  dropped it. PSP also has a hidden 2x "overbright" pass, off by default; the PS2 hook for it (`0x1E48D8`) is empty.

In our build: BRIGHTNESS PS2 / PSP 1-4 (`0151`), LIGHT COLOURS (was PSP LIGHTING, `0154`), ROOM LIGHTING
PS2/PSP (`2168`).

---

## 8. Fog

There are two kinds of fog, used together.

### Distance fog (darkness)
- GS hardware fog. Each vertex gets F = (far - z) / (far - fog start); the pixel is mixed towards the fog colour by
  F. Camera values: `RwCamera +0x80` near, `+0x84` far, `+0x88` fog start (a hospital room: far 15, fog 0.3).
- Indoors the fog colour is black, which is what makes rooms fade into darkness. Outdoors it is grey (for example
  the road fog colour 0x1F1F1F).
- The level, props and characters use it; the see-through pass (fire, smoke) has it **off**, or black in type-4
  rooms, so fire never takes the room's grey fog colour.

### Fog sheets (`CFogConfig`, the drifting mist)
- `CFogConfig` (`0x15FA68`) places many small camera-facing sprites (RW Im3D "type 7": a centre point plus size)
  with the `fx_fog_alpha` / `fx_fog2_alpha` textures. Fog colour on the sprite, alpha = weight x a config value.
- Two layers: the main layer `0x15FE48` asks for a blend RW can't do on PS2 (ONE / INVSRCALPHA), so RW keeps the
  previous blend instead; the second layer `0x1603F0` and the torch beam (`0x144AE4`, `0x144BE0`) are **added**
  (ONE / ONE). Extra layers are drawn by `0x160468` (outdoor) and `0x1605E0` (see-through pass).
- GS quirk: very close sprites that go far off-screen wrap around (the GS's 4096-pixel coordinate limit), which
  draws them across the top of the screen. That is how the original looks; `0260` copies it.
- PSP: same fog code but cheaper settings in places (burning house: 300 -> 200 sprites, size 0.7 -> 0.6, alpha 75 ->
  35); PSP draws them with Im3D only.

---

## 9. See-through things, fire and smoke

**ClimaxT1 plugin** (Climax's per-model data; offset in `0x33E664`): fade (`+0`, 0xFF = none), cull (`+0xC`) and a
**render mode** (`+0x10`) from the model file (`0x1DD620`).
- Mode 0 models draw at once (`0x1DC240`/`0x1DC350`) unless a material has alpha < 255; then they are deferred.
- Modes 1-6 go on the **alpha list** (`0x33E668`, via `0x1DCC80`).
- The alpha pass (`0x1DC6E8`, from `0x179558`) turns depth writes off, sorts the list back to front by distance
  along the camera's view (`0x1DCAB8`), then draws each with its blend from the table at `0x33E648`:

| Mode | Blend | Used by |
|---|---|---|
| 0, 1 | normal see-through (src alpha / 1 - src alpha) | glass, most effects |
| 2 | src alpha / one (added glow) | fire (`fx_fire_dahlia_b/_h`) |
| 3 | darken ("Cd - Cs x As") | smoke (`fx_smoke_dahlia_b`) |
| 4 | solid (one / zero) | |
| 5 | add with a fixed strength = fade / 2 | |
| 6 | fade-in: depth-only pass, then mix by fade | |

**Fire** = `Effects::CDynamicFire` (`0x1590D0`): a mesh whose vertices are moved every frame by a spring simulation
(`0x159B60`), with scrolling UV animation (`0x1DE3E0`) and MatFX (UV transform, or a second added layer). Flames
are spawned and removed about once a second. The game also fades effects by changing the material colour at run
time (`RpMaterial +4`).

**Heat haze:** `cDistortion::Render` (`0x1EEDF0`, from `0x1EF280`), Im3D, used by the burning house path.

**Particles:** ParticleX dictionaries, pool of 2560 particles, at most 64 per set. Same on PS2 and PSP.

**Back faces:** the game draws all models with culling **off** (both sides of every triangle). Car trunks, coats,
some boxes and stair pieces rely on that (`4401` copies it).

---

## 10. Screen effects

Run by the post-FX manager `0x1E43B0` after the room, in this order. Objects made in `0x1E4230`; switches are words
in RAM.

| Effect | Code | Switch | What it does |
|---|---|---|---|
| **Bloom** | `0x1E55B8` | `0x33E6F4` (= room cmd 18) | copies the bright parts (threshold 0.6 = grey 153), spreads them as 6 light rays (`0x1E5218`, count `0x33E758`, spacing 1.5 `0x33E760`), adds them back tinted. Values per area from `CBloomCfg` (`0x161660`): threshold `0x33E740`, strength `0x33E744` (0.3), tint and intensity `0x33E748-54` |
| **Depth tint A** | `0x1E5F98` | `0x33E6F8` and a table in `0x33E72C` | reads the depth buffer as an 8-bit picture and looks each depth up in a 256-colour table: colour and alpha by distance |
| **Depth tint B** | same | `0x33E704` | the same with a fixed table (`0x6F9B80`), animated by `0x1E4198` (wave table `0x6F9A80`) |
| **Film grain** | `0x1E6C70` | `0x33E700` | a 128x128 random noise picture moved 1/16 pixel a frame; strength `+0x24` (hospital: 0x4A); "static" mode adds a 2x magnified layer. The same pass also draws the film **scratches and specks** (`0x168458` -> `0x167668`, a GS subtract; strength `0x3386A8`, 0.25 in type-3 rooms) and a short grey **flash** (`+0x14`, fades by 0x333 a frame) |
| **Motion blur** | `0x1E6330` | `0x33E6FC` | mixes in the last frame: amount `0x33E708`, mix = min(125, 128 - 128 / (amount + 1)) / 128 |
| **Threat shake** | `0x1E6640` (run inside the grain pass) | render params `+0x10` | near monsters: the picture is squeezed to 224 rows and stretched back with random row offsets (level = threat x 41 / 1024) |
| **Red damage border** | `0x1E5A80` | radius `0x33E70C` (5..90), alpha `0x33E710` | a soft red ring from a 16x16 round texture as a 9-slice border |

Also: the screen's own two-buffer display mix (PMODE) gives a small extra blur on PS2.

**PSP differences:** bloom threshold 0.4, plus a global bloom 0.7 / 0.1, and **bloom settings blend between areas**
by distance (`0x61950`, `0x616B0`); simpler one-pass motion blur (`0xE59D0`); grain has two versions (with and without the always-on grain, see 10.1); red
border 2..28 (smaller screen); a Brightness gamma pass. **Drawn on PSP only:** full-screen rain (`0x64BDC`,
`0x63F88`, `0x64464`), the Blackout effect (`0x57170`, animated sine-wave grid) and the Penance effect (`0x631AC`).
The PS2 has those objects and their settings but never draws them (the PS2 port seems to have dropped them). The
maths for all of these is in 10.1.

In our build: EFFECTS PS2/PSP (`0154`, `0181`, `0182`), screen effects in librw (`0175`, `0178`).

### 10.1 The PSP-only effects, worked out (read from PSP BOOT.BIN, 2026-11-26)

Read from the PSP code only; none of these were watched running. The PSP screen is 480x272. "d" below means
**distance from the screen centre**: d = 2 x sqrt((aspect x (x - 0.5))^2 + (y - 0.5)^2), where x and y go 0..1
across the screen and aspect is 16/9 (or 4/3 when the game's widescreen flag is off). So d = 0 in the middle, 1 at
the middle of the top and bottom edges, and about 2 in the corners.

#### Blackout (`cBlackOutFSE`, draw `0x57170`, settings in its constructor `0x56BDC`)
**What it is:** the screen picture is copied and redrawn over itself through a 30 x 17 grid (510 corners, 2,784
triangle corners drawn with RW Im2D), so the copy can be **twisted and zoomed**, then faded over the real picture.
The grid takes its texture straight from the PSP's current screen buffer (`0xE3620` binds the 512x512 screen VRAM as
the texture). Normal see-through blending, no depth test, both sides drawn.

**Turning on and off:** two messages, one turns it on and one off (`HandleEvents` `0x56F40` -> `Enable` `0x56EB4`).
On: p and q (below) go back to 0. Off: q starts counting. When q reaches 1 the effect switches itself off.
- p ("coming in") grows by 1.0 a second (`+0xA0`, speed `+0x98`).
- q ("going out") grows by 0.5 a second once off is asked for (`+0xA4`, speed `+0x9C`).

**Wobble:** four phases grow by 1.5, 2.0, 2.5 and 3.0 radians a second (`+0x68..+0x74`, speeds `+0x78..+0x84`).
They give four slowly wobbling numbers:
- zoom at the centre Zc = 0.0 - 0.03 x sin(phase 1) (base `+0x58`, amount `+0x88`)
- zoom at the edge Ze = 0.3 + 0.02 x sin(phase 2)
- twist at the centre Tc = 0.1 - 0.01 x sin(phase 3)
- twist at the edge Te = -0.1 + 0.03 x sin(phase 4)

**Per grid corner:**
- envelope E = sin(clamp(2p + 1.5d - 2, 0..pi/2)) x cos(clamp(5q - 1.5d, 0..pi/2)).
  Coming in, the edges reach full strength first (about 1 s) and the middle last (about 1.8 s). Going out, the
  middle clears first (about 0.6 s) and the edges last (about 1.2 s); it is gone after 2 s.
- twist angle = E x (Tc + (Te - Tc) x d) radians, so at most about 6 degrees, turning opposite ways in the middle
  and at the edge.
- zoom: the texture point is pulled towards the centre by (1 - (Zc + (Ze - Zc) x d)), so at the edge
  (d = 1) the picture is taken from 30% closer to the middle, a "tunnel" pull, while the middle stays put.
- the texture point is then rotated by the twist angle and turned back into pixels (x480, x272), clamped to the
  screen.
- see-through amount (alpha) = E x 0.975 (`+0x54`) x 255.
- colour = grey 191 + 64 x sin(clamp(2p - 1.5d - 1.5, 0..pi/2)): 75% grey until the wave has passed, then white.
  **(guess: the texture mode set just before is "replace", which would ignore this grey; not checked.)**

In plain words: the picture slowly twists and pulls inwards from the edges towards the middle, as if Travis is
about to pass out, then lets go from the middle outwards.

#### Penance (`cPenanceFSE`, draw `0x631AC`, constructor `0x62E3C`, called from `0x636AC`)
Same 30 x 17 screen-copy grid and the same wobble code as the blackout, but with **no envelope and no fade in or
out**: drawn every frame while the effect is on (`+0x50`) and a game check (`0xD6770`, probably "not paused"
**(guess)**) says yes.
- All four base values are 0, so only the wobble is left: zoom -0.03 sin(1.5t) at the centre and 0.02 sin(2t) at
  the edge, twist -0.01 sin(2.5t) at the centre and 0.03 sin(3t) at the edge (t in seconds).
- Colour white, alpha 0.78 (`+0x54`) x 255 = 198 everywhere.

In plain words: a constant 78% double image that gently breathes in and out and sways a little, like dizziness.

#### Full-screen rain (`CFullScreenRain`, update `0x63AF8`, draw `0x64BDC`, helpers `0x63F88` and `0x64464`)
Constructor `0x637A8` sets the defaults (all may be changed by the level's settings for the object):

| Field | Default | Used as |
|---|---|---|
| `+0x1D04` | 0.5 | streak half width |
| `+0x1D08` | 1.6 | streak length (m) |
| `+0x1D0C` | 20 | rain box size (half the box width, m) |
| `+0x1D10` | 10 | fall speed |
| `+0x1D14` | 0.6 | streak brightness |
| `+0x1D18` | 0.15 | splash half size (m) |
| `+0x1D1C` | 30 | splash frames a second |
| `+0x1D20` | 0.4 | splash brightness |
| `+0x1D90` | (0, -1, 0) | fall direction |
| `+0x1D38` | | rain texture |

**Drops:** 600 drops at random places in a 0..1 box (`+0x40`, 12 bytes each). Every update the whole set moves by
fall direction x speed x dt / box size (so 0.5 box a second with the defaults), and when drawing also by how far
the camera moved since last frame (divided by the box size). Each drop then wraps round (keeps only the part after
the point), so the box of rain always surrounds the camera and never runs out.
- A drop is only drawn if it is in front of the camera and inside all four sides of the view (the code builds the
  four side planes from the camera's view window).
- Its world place = camera position + (drop - 0.5) x 2 x box size, so drops fill a 40 m cube round the camera.
- It is drawn as a quad that always faces the camera: 1.6 long along the "trail" direction (opposite the drop's
  motion relative to the camera, so streaks lean when you move), and 0.5 wide either side across the view.
- Texture: the left 62.5% of the rain texture (u 0..0.625, v 0..1). Colour grey 0.6 x 255 = 153.

**Splashes:** 8 splash slots (`+0x1C60`, 0x14 bytes each: place, age, on/off).
- A new splash is tried every 1/3 s (divided by a count the finder returns): `GetSplashLocation` (the PS2 map
  names this function under `CGroundShadow`) picks a ground point.
- Age grows 30 frames a second; the splash ends at frame 5 (1/6 s).
- Drawn as a quad standing on the ground, 0.3 wide and 0.3 tall, turned to face the camera around the up axis.
- Texture: the right part of the rain texture (u 0.625..1), five frames stacked down it, each 0.1875 tall (frame
  n uses v from 0.1875n to 0.1875(n+1)). Colour grey 0.4 x 255 = 102.

**Drawing:** all streaks and splashes go into one RW Im3D batch, drawn **added** (source alpha / one), no depth
writes, both sides, smooth texture filtering.

(The PS2 keeps the update half, drops and splash spots, but has no draw code, so the rain on PS2 comes only from the
level's own rain models and sounds.)

#### Film grain on PSP: the two versions (`0xE64D0`, `0xE6824`, chosen by `0xE3F8C`)
`0xE3F8C` runs every frame and calls one of the two with a fixed step of 1/60 s. Byte `0x1F14F2` picks which:
- **On (`0xE64D0`): grain + static.** First the constant grain: a 128x128 noise texture drawn as 15 upright strips,
  each 32 pixels wide and the full 272 tall, each strip starting at a new random spot in the noise (random 0..127 in
  both directions, the next strip 16 texels on), so the noise is shown 2x magnified and jumps every frame. Blend =
  noise x 32/255 + picture x the grain colour (`+0x10`): the picture is dimmed a touch and an eighth of the noise is
  added on top.
- **Off (`0xE6824`): static only.** The constant grain pass is left out.
- **Static burst (both versions):** if the static level (`+0x18`) is above 0, the same strips are drawn again with
  blend = noise x s + picture x (1 - s), where s is the static level (a crossfade to TV snow). The level then falls
  by 0.75 a second (`+0x18 -= 0.75 x dt`), so a full burst fades in about 1.3 s.
- Both versions also run the PSP threat effect (`0xE61A4`, skipped when threat < 0.01, strength = threat x 25) and
  the threat update (`0x6A224`, the PS2's `0x168458`).

So the "second variant" is simply the same effect without the always-on grain. Compared with the PS2 grain (mix
strength = strength / 7, one layer plus a 2x layer in static mode), the PSP adds a fixed 1/8 of the noise instead.

---

## 11. Mirrors

- `CPlayerReflector` (constructor `0x139350`, messages `0x139660`) makes the reflection: it clones model pieces
  (`0x13A328`, at most 32) and puts the clones in render group 0x40 (`0x13A5D8`), drawn with mirrored matrices.
  The mirror rooms draw much of the room twice: these rooms run slowest, GS/VU1 15-16 ms per vsync.
- The mirror glass is not in the dark copy. The rule, read from `0x178FF0`: when a mirror-glass object exists
  (`0x3384C8` set), `0x146498` first draws it as an **alpha-only mask** after the light-picture multiply, then
  group 0x40 is drawn with the GS destination-alpha test (TEST `0x5C002`), so the reflection only shows inside the
  glass. With no such object, group 0x40 is drawn plainly.
- The flashlight is reflected too: the game keeps a second, mirrored torch. The bright spot on the glass comes from
  the torch's light picture shining through (the PS2 torch camera sees through the glass into the mirror room).
- **Using a mirror** (travelling to the Otherworld) plays an in-game cutscene (`CIGCCharacter.TravisMirror`) and
  swaps the room for its `_d` twin.

---

## 12. Textures

- Textures live in RW **texture dictionaries** (TXDs): one per room, one per character, effect dictionaries, and
  `GlobalStream` (shared HUD/menu pictures such as button icons). Read by `0x2233D0` / `0x223658`.
- PS2 formats: mostly **4-bit and 8-bit palette** textures (16 or 256 colours; PSMT4/PSMT8 with a 32-bit palette),
  stored **swizzled** (shuffled into the GS memory layout). Some 32-bit. Example: the stair wood is a 128x32 4-bit
  texture; button icons are 32x32 8-bit.
- **No mipmaps**; textures are smoothed (bilinear) when drawn. At 512x448 small details can vanish (the 1-pixel
  orange rim on ash flakes). That is the original look.
- Colours on the GS use 128 = full brightness (0-255 scaled to 0-128), and texture x vertex colour is doubled, so
  "128" means "as drawn".
- When the game leaves a room it **destroys that room's TXD**, even if an effect still uses one of its textures;
  our librw keeps such textures (`0193`).
- Some screens are pictures the game **builds once in GS memory** and then reuses: the elevator panel, the pill
  puzzle, the Iron Lung, menu highlight bars, inventory pictures. Those don't exist as texture files.
- **PS2 vs PSP textures:** 17,773 same-named textures are identical. About 1,450 differ: 719 smaller on PSP, 25
  bigger, 349 same size but redrawn, 360 nearly the same; some are laid out differently (Travis's face is 256x256 on
  PS2, 128x64 on PSP). PSP TEXTURES option swaps in matching ones (`0183`).

---

## 13. 2D: menus, HUD, text and pictures

### How 2D is drawn
- Menus, HUD and text go through **RW Im2D** (2D drawing calls). The main call is the "primitive" function
  `0x243B20` (a strip of corners per picture or letter); lines `0x242A38`, triangles `0x242C58`, indexed
  `0x2448A0` (overlays like lens flares `0x1459D0` and dust `0x167668`). Each corner is 64 bytes: x, y, z, u, v,
  q, colour.
- These calls do not draw directly: they copy corners behind DMA tags and **VU1 builds the GS commands** (two VU1
  programs, one with fog **(guess)**). Render state copies live near `gp 0x6BB070` (alpha blend copy `0x6B3500`).
- Some 2D is written straight as GS packets by the game (`0x1E73E8` begin, `0x1E7438` add, `0x1E7280` send): the
  screen effects, the noise, the town map (`0x195C18`, sprites `0x1958D0`) and the torch passes.
- Boot screens (memory card text, language choice) are not drawn at all: they are **uploaded** straight into the
  screen buffer as 16x16 tiles.
- The loading-door picture: after the last 3D frame the game pastes the other screen buffer over (a 512x448
  sprite) and adds the loading icon, so the door stays on screen.
- Inventory item pictures and STATUS are small 3D renders made by item cameras into 128x64 pictures, then pasted
  in 2D.
- The screen is 512x448 (NTSC) with a 513x449 clip area. Prompts and pick-up messages are drawn at depth 65535
  with a depth test, so they sit at the camera's near plane (0.2).

### Text
- Fonts are `FontEUR` (137 letters, line height 22) and `FontJAP` (1,285 letters, line height 20) in `SH.ARC`. The
  letters are **not** a texture: they are a KFONT table (code, advance, offsets, size) with each letter packed as
  4-bit alpha. `FontDrawLine` (`0x215088`) draws one strip per letter.
- The `Font_EUR` texture holds only the 16 **button symbols**; text strings put a 0x03 byte plus a number to show a
  button in a line.
- Strings come from `Strings.<lang>`; language word `0x33EAC4` (0 English, 1 French, 2 Italian, 3 German,
  4 Spanish, 5 Japanese). Language is loaded once per run (`0x1F35C0`), together with `LocaleUI<lang>`.
- The main menu words are **pictures** (`main_menu_but_1..4`, 128x32 8-bit, per language in `LocaleUI<lang>`), not
  text.
- Note handwriting is in JPG pictures (decoded with the game's own libjpeg).

### Boot order
Boot step table `0x338500` (12 bytes each: type, name, skip word): language -> aspect -> logo movie -> main menu.
The logo movie step can only be skipped if the skip word `0x33852C` is set, which the disc leaves at 0 (our `2600`
sets it while Start is held).

---

## 14. Sound effects

### Who does what
- **EE side** (game code): `Audio::Manager` (constructor `0x10BCA8`) owns **64 voices** (0x2C bytes each from `+0x20`).
  It finds sounds by name (`GetCueHandle` `0x10F398`), starts, moves,
  pitches and stops them (`Play_10C500`, `MoveSound_10C8C8`, `SetCuePitch_10CA90`, `StopCue_10C690`) and updates
  them each frame (`UpdateVoices_10D1D8`). It also keeps 64 sound position slots (0x1C bytes each, from `+0xB20`)
  and listens for the cutscene start/end messages (`IGCStart` / `IGCEnd`). Master levels: volume `0x10E920`, music `0x10EA00`, speech `0x10EAE0`,
  effects `0x10EBC8` (all 0..1). Sound on/off word `0x3382F4`.
- Under that sits **RenderWare Audio** (RWA, from `0x2D9xxx` to `0x2EFxxx`): banks, voice pools, per-frame voice
  update (`0x2DF7B8`), voice priority order (`0x2DFEF0`), hardware voice allocation (`0x2EAF70`) and reverb
  (`SetReverbProperties` `0x2EAD20`: takes a room-reverb description and picks one of the PS2's reverb modes).
- **IOP side:** `rwa.irx` (the real sound engine, about 560 functions) plays the voices on the **SPU2** sound chip
  through `libsd.irx`. The EE talks to it with SIF commands and DMA, not normal calls. `sdrdrv.irx` gets only a few
  setup calls.
- Sound RAM is 2 MB on PS2. Our 8 MB option (`0152`) is needed for the full PSP sound quality.

### The data
- Each room's `SH.ARC` member has an **audio cue list** (`rwID_AUDIOCUES`: cue name, 12 setting words, wave names)
  and a **wave dictionary** (`rwaID_WAVEDICT`: the sound clips, in PS-ADPCM, the PS2's 4-bit sound format).
- Objects in the room name the cues: `CAudioLocatorBehaviour` (3D sound placed in the room), `CAudioLocator2D` (flat
  sound), characters (Travis and every monster carry cue sets). Footsteps are played by code.
- Travis's own sounds (weapons, footsteps in blood, panting, heartbeat, radio static, pickups) live in one shared
  PS2 bank, `AudioPlayer` (618 KB). Door and area-change sounds are in 40 small shared `do_*` files.
- Radio static and heartbeat follow the monster "threat" level (`cThreatController`, also kept as threat x 1024 at
  `0x3386B4`, probably for the controller rumble **(guess)**).

### PS2 vs PSP
- Same sound format and version (RWA 0x1C020037, PS-ADPCM), so PSP clips play unchanged on PS2.
- PSP has **33 extra clips**, more variations in 21 sounds, **41 ambience loops that are much longer** (the PS2
  cut them to fractions of a second in places), and higher sample rates (PSP 22-32 kHz vs PS2 14.5-18 kHz) on 229
  waves. Full lists: `PSP_DIFFERENCES.md` section 12.
- Two PS2 data bugs: the hospital lobby door cue and the theatre costume store teleport cue name clips that are
  missing from the PS2 disc (fixed by `SH_fixes.pak`).
- PSP mixes with `sceSasCore` on its own sound thread; PS2 uses the IOP.

---

## 15. Music

- Music files are `MUSIC\<letter>\<name>.RWS` on the disc: RenderWare audio streams, PS-ADPCM stereo, about
  44.1 kHz, about 403 kbps. `0x10D908` checks the file exists and queues the name (with a fade-out of the old
  track if asked); `UpdateMusicStream_10DB38` builds the real path `dvd:` + music folder + `/` + first letter +
  `\` + name (upper case) and opens it, retrying up to 10 times on a read failure. Names starting `IStream:` are
  used as they are.
- `MusicTrigger` objects in rooms name the stream to play. The music stream's state machine is
  `UpdateMusicStream_10DB38`. Streams are read from disc while playing (rwa.irx through the RenderWare file server,
  which is why native file reads still pass music to the IOP).
- **Cross-fades:** `CAudioTransitions` (`0x10F140`-`0x10FD38`, message `MsgPlayTransition`, states start, playing,
  fading, stopping) fades from one track to the next. **PS2 only**; PSP has no such class (it just switches).
- PS2 also has `AudioFreezeSFX` / `AudioUnfreezeSFX` messages (pause sound effects, for example in menus).
- PSP music: same tracks and lengths in ATRAC3 (about 132 kbps), so the PS2 music should sound a bit better (not
  compared by ear). `MENU.RWS` and `SCN01.RWS` exist only on PS2. Decision: keep PS2 music.

---

## 16. Movies and cutscenes

### Two kinds of cutscene
1. **In-game cutscenes (IGC):** real-time, using the room's models. `CIGCTrigger` (`0x187758`) starts them;
   their animation and sound (`.ads` files) come from `IGC.ARC`. Flashlight shadows switch to silhouette mode while
   the cutscene's sound stream plays (`0x187608`, section 5). They can be skipped with Start (mask 0x100, in `0x16B4B8` / `0x16B658`).
2. **Movies (FMV):** `MOVIES\<letter>\*.PSS` files. Boot ones: `BACKN` (behind the language/aspect screens),
   `LOGOW` (the logos), `MENUW` (main menu background). Each movie has two copies: `N` = 4:3 (sides cut) and `W` =
   16:9; the game picks by the widescreen setting.

### How a movie plays on PS2
- `.PSS` = MPEG-2 video 512x448 (picture area 512x380), 2.0-2.7 Mb/s, with 48 kHz 16-bit stereo sound.
- `OpenMovie_1807D8` builds the path and opens it (returns at once if `0x338A30` is set), `StartMovie_1821A0`
  allocates the decoder buffers, `StartMovie_182568` plays frames.
- The file is **streamed** off the disc into a ring buffer by `cdvdstm.irx`; `FeedIpuDma_181FE0` keeps feeding
  blocks to the **IPU** (the PS2's MPEG decoder chip). Sony's libmpeg in the game (`0x2F8D10` and on) reads the
  headers, decodes slices and motion vectors, and the IPU turns them into RGBA pictures (`0x2FA7E8`). The movie
  sound is sent to the SPU2.
- `RestartMovieStream_182870`: stops the IOP stream, resets the decoder and starts again (used for looping the menu
  background; a restart on a live stream is a known trouble spot).
- The movie picture is uploaded into the screen buffer as a background; menu 2D is drawn over it.

### PSP
- `.PMF` = H.264 480x272 (picture 480x232), about 1 Mb/s, ATRAC3plus sound. Same story cut; PSP movie sound
  carries the cutscene audio itself.
- PSP ending picture clips are longer (24 s vs 10-12 s on PS2) with more animation; a few PSP-only movies (Konami,
  legal, "the end"). PS2 picture quality is better. PSP CUTSCENES option converts the PSP ending clips (`0163`).

### On PC
PS2Recomp plays the `.PSS` with FFmpeg (`MPEG.cpp`, `sceMpegGetPicture`). Our `2805` always uses the 16:9 copy and
shows it centred with the red side panels; `2600` lets Start skip the logos.

---

## 17. Files, loading and streaming

- Main archives: `SH.ARC` (rooms, characters, fonts, menus, sounds; checksum 0x1d46633c on the disc),
  `IGC.ARC` (cutscenes), `MUSIC\`, `MOVIES\`.
- **Reading files:** the game's RW file device (`0x2742F8`, `0x273A90`, `0x273C90`, `0x274118`) asks the IOP's
  `rtfssiop.irx` (RPC server 0x525446, "RTF") to open/seek/read; the IOP reads the disc with background threads and
  a ring buffer, then DMAs the data to the EE, and a SIF message tells the game's handler `0x274A80`. Over a normal
  session about 400 calls, almost all reads. (Our `3101` answers these on the PC directly; music still goes to the
  IOP.)
- **Loading a room:** the room's `SH.ARC` member is read as an RW stream (`RwStreamRead` `0x24D518`, chunk headers
  `0x249AA8`), building the level, the dark copy, textures, sounds and the game objects (entity attributes are read
  between `0x1FC14C` and `0x1FC260`). The previous room's TXD is destroyed.
- **Load timing:** loading is paced by the IOP's simulated disc speed (about 0.37 ms per sector) and by vsync waits.
  Instant reads can lock up the sound and file threads, so our FAST LOADING (`0261`, `0270`) runs the whole
  machine fast during loads instead of making reads instant (about 20 s faster on New Game).
- **Streaming while playing:** music and movies stream continuously (`cdvdstm.irx`, EE and audio stream modes,
  retries on read errors).
- **Saving:** PS2 uses the memory card driver `mc2_d.irx` (loaded only when the save menu opens). Our build saves to
  `N.sav` files instead (`2400`s).

---

## 18. PS2 vs PSP: quick table

| System | PS2 | PSP |
|---|---|---|
| Room types and settings | as section 2 | same, 6 rooms differ |
| Flashlight on room | flat projected texture, x2 cap, multiply | added with distance falloff, 2 point lights, light buffer |
| Flashlight on characters | spot (radius 200) + ambient helper | spot only (radius 50, falloff 4) |
| Flashlight outdoors | never (global `0x3384B8` blocks it) | IntroRoad yes |
| Flashlight shadows | depth map or silhouette, 2x2 soft edges | stencil shadows, hard edges |
| Ground shadows | 8 soft copies, 128x128, darker | one quad, 64x64 |
| Room colours | grey dark copy | coloured baked light |
| Fog | full | cheaper in places |
| Bloom | 0.6, per area | 0.4 + global, blends between areas |
| Brightness slider | no | yes (gamma) |
| Rain / Blackout / Penance screen effects | not drawn | drawn |
| Sound clips | fewer, shorter loops, lower rates | more, full loops, higher rates |
| Music | RWS ADPCM, cross-fades | ATRAC3, no cross-fades |
| Movies | MPEG-2 512x448, better | H.264 480x272 |
| Stick dead zone | 0.45 (can change per level) | 0.35 |
| Textures | ~1,450 differ | |
| World detail | more triangles (2.2M) | fewer (0.89M), but extra props in 95 rooms |

---

## 19. Still unknown

- CZone commands 16 and 17 ("c1", "c4"): stored at CZone `+0xD8` / `+0xDC`, but nothing found that reads them.
  (15 = softening and 18 = bloom are now known, section 2.)
- Which kinds of room object carry the render setting 1 (group 0x04) or 3 (group 0x02); that is in the room data.
- PSP effects (now written out in 10.1): which messages turn the blackout and penance on, which level settings
  change the rain defaults, what `0xD6770` checks, and whether the blackout's grey colour is really used.
- What each `rwa.irx` command from the EE means (needed before the IOP can be replaced by native sound code).
- Cue setting word 9 (0 on PS2, 1 on PSP for the background voice loops).
- The film scratches and specks (`0x167668`, texture `fx_noise_scratches`, a GS subtract) are already drawn by librw from the game's 2D list (checked 11-26 on F9 07: an OVER-3D draw in game_2d_list, the same dark scratch line in both pictures). Nothing missing there.

---

## What the 11-26 check changed

Second pass, every claim checked against the decomp source (and the PSP code where it says PSP):
- **Render groups table** was wrong: 0x01 is the default for everything, 0x04 is room objects lit like walls (not
  Travis), 0x10 holds shadow models and floor items (there is no 0x11), 0x20 is the ground-shadow blobs (it was
  listed as empty / PSP), 0x40 is the mirror copies.
- **Type 2 order**: ground shadows are drawn into the light picture, group 0x04 is drawn before the multiply (so it
  gets darkened), groups 0x01 + 0x02 after it, then mirror copies. Group numbers now written as masks everywhere.
- **Type 3 vs 4**: there is no flag. Type 3 only makes the film specks 4x fainter; type 4 only adds black fog to
  the see-through pass. Outdoor draw order corrected.
- **Room commands**: cmd 14 does nothing on PS2 (PSP only, now confirmed), cmd 15 = softening on/off, cmd 18 =
  bloom on/off per room. 16 and 17 still unknown.
- **Cutscene silhouette shadows** are switched by the cutscene's sound-stream player `0x187608`, not `CIGCTrigger`.
- **Ground shadows**: only one picture is redrawn per frame (the one that moved most, over 0.07), max 8 shadows.
- **Frame steps**: `0x1D8458` is the pause handler, not Render; the main loop is `0x1F5DD0`; the vsync handler is
  `0x1F0B90`; `0x145418` is torch flare visibility, not the beam; `0x1436F0` is a per-object torch pool.
- Flashlight code defaults added (cone 1 radian, radius 200, near 0.25, far 200). Bloom "radius 6.0" was really
  6 rays. Grain pass also draws the specks, a flash and the threat shake. Mirror rule confirmed from code (no
  longer a guess). Music path is built in `0x10DB38`, not `0x10D908`.
