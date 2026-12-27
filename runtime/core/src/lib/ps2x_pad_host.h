// sho-decomp-clean port 6503: the controllers the game reads (ps2_pad.cpp, Pad.cpp, ps2x_controls.cpp) go through
// these, with raylib's button and axis numbers. On Windows (and macOS) they are raylib's own functions, as before.
// On Linux they read the controllers through SDL3 (already in the game for its sound, patch 5200): SDL3 knows far
// more controllers than raylib's GLFW, reads the Steam Deck / Steam Input virtual controller, and, when Steam starts
// the game, leaves out the real controllers Steam stands in for (Steam's SDL_GAMECONTROLLER_IGNORE_DEVICES).
// PS2X_PADS_RAYLIB=1 at run time: raylib's controllers on Linux too, as before 6503.
// Port 6601: with the window on SDL3 (PS2X_SDL3_WINDOW, the default) Windows reads them through SDL3 the same way;
// PS2X_PADS_RAYLIB=1 there: raylib's (on SDL3 too since 6601).
#pragma once

bool ps2xPadAvailable(int pad);
const char *ps2xPadName(int pad);
bool ps2xPadButtonDown(int pad, int raylibButton);
float ps2xPadAxis(int pad, int raylibAxis);
// port 7910: what kind of controller is in this slot, for BUTTON ICONS = AUTO: 0 none, 1 PlayStation (SDL3's PS3 / PS4 /
// PS5 types; through Steam Input too, which reports the real pad), 2 Xbox or anything else (generic pads, Switch, ...)
int ps2xPadKind(int pad);
// port 11200: vibrate a Steam Controller that SDL3 reads itself (no Steam): small / large motor 0-255 as the game's
// DualShock 2 motors after VIBRATION STRENGTH. Called by PadRumble.cpp's worker; other controllers: nothing happens
void ps2xPadRumbleSdl11200(unsigned small, unsigned large);
