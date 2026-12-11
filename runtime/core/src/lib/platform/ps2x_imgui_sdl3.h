// port 6613: Dear ImGui on the game's own window (ps2x_app_sdl3.cpp) through imgui's SDL3 + OpenGL 3 backends, for
// the launcher and the F1 debug panel. Replaces rlImGui (raylib) call for call:
//   rlImGuiSetup(dark)                              -> ps2x::imgui::setup(dark)
//   rlImGuiBeginInitImGui / rlImGuiEndInitImGui     -> ps2x::imgui::beginInit / endInit
//   rlImGuiBegin / rlImGuiEnd / rlImGuiShutdown     -> ps2x::imgui::begin / end / shutdown
// Call after app::InitWindow, on the window's thread, between BeginDrawing and EndDrawing (as rlImGui's).
#pragma once

namespace ps2x::imgui
{
void beginInit();      // the ImGui context and its default font (13 px times the screen's scale, as rlImGui's)
bool endInit();        // the SDL3 + OpenGL 3 backends on the game window; false if they could not start
bool setup(bool dark); // beginInit, the dark (or light) colours, endInit
void begin();          // a new ImGui frame (keys, mouse, controller and the window size from SDL3)
void end();            // ImGui's frame drawn over what the drawing layer drew so far
void shutdown();
} // namespace ps2x::imgui
