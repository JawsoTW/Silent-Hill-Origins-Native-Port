// port 2804: the menu backdrops in librw's picture. Port 2807 (11-25: no art upscaled from the game's own
// pictures in the base game): HD MENU BACKGROUNDS is gone -- no HD picture is drawn, nothing is read from
// hd_fonts/backdrops, and the menus' backgrounds are always the game's own. What stays is knowing which 2D draw is a
// menu backdrop, so that on a screen wider than 16:9 librw's picture gives it 2804's sides (the PC SETTINGS stained
// red surface beside it, its edges fading in over 6%, the top / bottom vignette; ps2xWideSidesPresent in
// ps2_runtime.cpp, PS2X_WIDE_SIDES=0: off). The switches the PC SETTINGS code still names do nothing (the mode is
// always 0, and an old sho_pc.ini's hd_backgrounds=... is read and ignored).
//
// The backdrops are JPEG files kept in the UiData<PW|NW|P4|N4> packs (RenderWare 0x716 asset chunks):
// sho_opt_bd_, sho_inv_bd_, sho_loadsave_bd_, sho_notes_bd_, sho_con_, sho_tips_bd_ + pw / nw / p4 / n4 + .jpg (the
// menus' XML names them "sho_opt_bd_**.jpg"; ResolvePicture 0x1B9528 puts the set in for the stars). PW / P4 are
// 512 x 512, NW / N4 512 x 448; each is drawn stretched over the whole screen. The game reads one by name
// (Load_1B42C0(table, name) from its packs, else LoadModel_1B4390(name, ...) from a loose file), decodes it into a
// 32-bit RwImage (DecodeJpegToRaster 0x206A58) and makes it a raster (RwRasterSetFromImage 0x228198(raster, image)).
// ps2_runtime.cpp hands those calls over (reads only): the name says which backdrop and which set, and the decoded
// pixels give a signature (every texel's colour, and a coarse 16 x 14 grid of averages) by which the GS texture is
// known again when the 2D list is recorded, whatever its key. Nothing is written to EE RAM or GS memory.
#pragma once
#include <cstdint>

struct Ps2xUi2DTexture;

int ps2xHdBgMode();             // always 0 (there is no HD picture)
void ps2xHdBgSetMode(int mode); // ignored
// a backdrop has been loaded (cheap: any thread)
bool ps2xHdBgWanted();

// game thread, as dispatchGuestBranch sees the calls (reads only):
//  0x1B42C0 Load_1B42C0(table, name) -> a1, 0x1B4390 LoadModel_1B4390(name, ...) -> a0: the name of what is loaded
void ps2xHdBgOnLoadName(const uint8_t *rdram, uint32_t ramSize, uint32_t name);
//  0x228198 RwRasterSetFromImage(raster, image) -> a1: the decoded image (RwImage: +4 w, +8 h, +0xC depth,
//  +0x10 stride, +0x14 pixels)
void ps2xHdBgOnRasterFromImage(const uint8_t *rdram, uint32_t ramSize, uint32_t image);

// GS thread (ps2x_ui2d.cpp, as a textured 2D draw is recorded): tex = the texture as decoded (GS values), bits = 8 /
// 4 for palette textures, 0 otherwise. True: it is one of the backdrops loaded; the draw is marked hdKind 3 (no
// hdKey: the game's own texture is drawn) for librw's picture's wide screen sides.
bool ps2xHdBgIsBackdrop(const Ps2xUi2DTexture &tex, int bits);
