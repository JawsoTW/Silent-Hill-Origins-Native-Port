// port 11001: automatic test runs (ps2x_sweep.cpp's shot / select / waitfocus / waitroom) -- what they read elsewhere
#pragma once
#include <string>

std::string ps2xLibrwPreviewZone6004(); // ps2x_librw_bridge.cpp (port 6004): the room the main camera last drew, lower case
bool ps2xCutsceneNow11011();            // ps2_runtime.cpp (port 11011): a cutscene or movie is playing now
std::string ps2xMenuFocus11001();       // ps2x_mouse_menu.cpp: the menu's highlighted item's name ("" when no menu shows)
std::string ps2xMenuScreen11017();      // ps2x_mouse_menu.cpp (port 11017): the shown screen's name, a menu or not ("" when none)
#include <vector>
std::vector<std::string> ps2xMenuItems11009();
void ps2xMousePanelSet11020(float x, float y); // ps2x_mouse_menu.cpp (port 11020): the game's panel pointer to x, y (PS2 512 x 448) // ps2x_mouse_menu.cpp (port 11009): that menu's items, top to bottom ([] when none)
extern bool (*g_ps2xShotHook11001)(std::string &path); // ps2x_app_sdl3.cpp: asked after each shown frame (set by the sweep)
bool ps2xSweepShot11001(std::string &path);   // ps2x_sweep.cpp: a window shot the script asked for
bool ps2xSweepGsShot11001(std::string &name); // ps2x_sweep.cpp: a GS reference picture the script asked for

inline std::string autotestRoom11001() { return ps2xLibrwPreviewZone6004(); }
inline std::string autotestMenuFocus11001() { return ps2xMenuFocus11001(); }
