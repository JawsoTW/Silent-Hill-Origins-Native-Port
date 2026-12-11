#pragma once

// sho patch 0064: a per-pixel flashlight with screen-space shadows, drawn into the frame on the GS side.
//
// The game's flashlight (CSpotLight) has a position, a direction and a 30 degree cone, but the PS2 lights the
// world with it per vertex at most (its RpLight isn't even flagged to light anything): no pool of light, no
// shadows. Here the game thread publishes, once per frame (when the main camera's RwCameraBeginUpdate runs),
// the camera and the lit flashlights read from EE RAM. The GS frontend watches the frame being drawn: after the
// screen clear, once the opaque world has been drawn (z writes) and the first draw that doesn't write z comes
// (shadows, particles, glows, the HUD...), it has the backend light the frame buffer from the depth buffer:
// each pixel's world position comes from its depth and the camera, then the cone, distance falloff, the angle
// to the surface (normal from neighbouring depths) and a march towards the light through the depth buffer for
// shadows. So only what's in the depth buffer gets lit, and what's drawn after it (transparent things, the
// HUD, menus) isn't.

#include <cstdint>

struct GSFlashlightLight
{
    float pos[3] = {};
    float dir[3] = {0.0f, 0.0f, 1.0f};
    float cosOuter = 0.866f; // cos of the cone's half-angle
    float color[3] = {1.0f, 1.0f, 1.0f};
};

struct GSFlashlightParams
{
    bool valid = false;
    // the camera the world is drawn with (RwCamera: frame LTM, viewWindow, zScale/zShift)
    float camRight[3] = {}, camUp[3] = {}, camAt[3] = {}, camPos[3] = {};
    float viewWindow[2] = {1.0f, 1.0f};
    float zScale = 1.0f, zShift = 0.0f;
    uint32_t screenWidth = 0, screenHeight = 0; // the camera's raster (the frame buffer it draws into)
    static constexpr int kMaxLights = 2;
    int lightCount = 0;
    GSFlashlightLight lights[kMaxLights];
    uint64_t sequence = 0;
    // sho patch 0160: for FLASHLIGHT = PSP. The torch's texture is projected from a point behind the lens:
    // apexBack (CSpotLight +0x180, the camera's near distance) behind the torch, with tan of the cone's half-angle
    // (+0x174); lightScale is the PSP's light colour, white when the game's flashlight-lighting switch
    // (D_00338474, set by func_00176F08 by the area's mode) is on, else 0x20/0xFF.
    float apexBack[kMaxLights] = {};
    float tanHalf[kMaxLights] = {};
    float lightScale = 1.0f;
};

// what the backend needs to light one frame
struct GSFlashlightPass
{
    GSFlashlightParams params;
    uint32_t fbBlock = 0, fbw = 0, fpsm = 0; // frame buffer: base block, width in 64s, PSM
    uint32_t zBlock = 0, zpsm = 0;           // depth buffer
    uint32_t width = 0, height = 0;          // the screen (the camera's raster)
    float strength = 1.0f;                   // overall brightness (PC settings)
    bool psp = false;                        // sho patch 0160: FLASHLIGHT = PSP (the PSP version's light)
};

// game thread -> GS thread: the latest camera and lights
void GSFlashlightPublish(const GSFlashlightParams &params);
bool GSFlashlightLatest(GSFlashlightParams &out);
// on/off and strength (PC settings; PS2X_FLASHLIGHT=0 turns it off)
void GSFlashlightSetEnabled(bool enabled);
bool GSFlashlightEnabled();
void GSFlashlightSetStrength(float strength);
float GSFlashlightStrength();
// sho patch 0160: FLASHLIGHT = PSP
void GSFlashlightSetPsp(bool psp);
bool GSFlashlightPsp();
