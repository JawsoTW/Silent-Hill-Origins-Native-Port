/* port 11700 (12-24: "add ambient occlusion"; built on what his Silent Hill: Homecoming fix learned): AMBIENT
   OCCLUSION, OFF / LOW / HIGH in PC SETTINGS > Graphics (OFF by default, never locked, never set by GRAPHICS MODE).
   Soft shading where surfaces meet (room corners, under furniture, where a character stands) worked out from the 3D
   picture's depth, once a frame, between the solid meshes and the see-through ones, so lights, glows, smoke, the
   torch's beam and the 2D drawn after it are never darkened.

   It darkens only the AMBIENT part of each pixel (the level's baked light and the game's ambient lights), never the
   flashlight or the other lights, and only as much as the fog lets the surface show: the lit shader writes, in the
   picture's alpha, how much of the finished pixel that ambient part is (1 = none of it, the old 1.0), and this pass
   takes the occlusion off that share only, then (port 11710: the scene effects base) the alpha goes back to 1. (Homecoming's last and best version did the
   same inside its materials: the glow outlines, dark lines through fog and flashlight corners went away.)

   The passes (plain GLSL 330 through the game's OpenGL front end, so OPENGL, VULKAN and DIRECTX 9 all get the same):
     1 normals: the depth made into distance (from the frame's own projection) and a view-space normal per pixel,
       from the nearer neighbour on each side (no halos along object edges)
     2 occlusion: GTAO after Intel's XeGTAO (MIT licence, Copyright (C) 2016-2021 Intel Corporation): per pixel a few
       directions on the screen, both ways, the highest point that blocks the sky above the surface; normals smoothed
       over gentle folds and a crease allowance so the low-poly models' panels don't show; LOW: half size, 2 x 4
       samples; HIGH: full size, 3 x 6
     3 put in: an edge-aware 4 x 4 blur, then each pixel's ambient share darkened, alpha back to 1
   Not on PS Vita / 3DS builds (always OFF there).
   PS2X_11700_OFF=1: never runs (the line still shows). PS2X_11700_DEBUG=1: the left half of the 3D shows the
   occlusion in grey, the right half the distance. Log lines "[librw] port 11700:". Plain C. */
#ifndef PS2X_AO_11700_H
#define PS2X_AO_11700_H

#ifdef __cplusplus
extern "C" {
#endif

/* the option: 0 OFF, 1 LOW, 2 HIGH (ini ambient_occlusion=off|low|high) */
int ps2xAo11700Level(void);
void ps2xAo11700SetLevel(int level);
/* "off" / "low" / "high" (also OFF / LOW / HIGH, 0 / 1 / 2) -> 0..2 */
int ps2xAo11700Parse(const char *text);
const char *ps2xAo11700IniName(int level); /* "off" / "low" / "high" */
const char *ps2xAo11700MenuName(int level); /* "OFF" / "LOW" / "HIGH" */
/* 1 = this build and run may draw it (0 on PS Vita / 3DS, or PS2X_11700_OFF=1) */
int ps2xAo11700Available(void);
/* 1 = the lit shader should write its ambient share this frame (the option on, available, and not given up) */
int ps2xAo11700Wanted(void);

/* port 11710: the pass, run by the scene effects base inside ps2xSfx11710Run (its frame, normals and copy).
   Keeps the picture's alpha (the base puts it back to 1 after the last pass). Returns 1 when it drew */
int ps2xAo11700Pass(void);

#ifdef __cplusplus
}
#endif

#endif
