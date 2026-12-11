// port 6613: see ps2x_imgui_sdl3.h.
#include "ps2x_imgui_sdl3.h"
#include "ps2x_app.h"
#include "ps2x_app_sdl3.h"
#include "../gfx/ps2x_gfx.h"

#include "imgui.h"
#include "backends/imgui_impl_opengl3.h"
#include "backends/imgui_impl_sdl3.h"
#include <SDL3/SDL.h>
#include <cmath>

namespace
{
bool g_backends = false;
void onEvent(const void *e) // every SDL event the window layer takes, before it reads it (keys, mouse, text, pads)
{
    if (g_backends)
        ImGui_ImplSDL3_ProcessEvent(static_cast<const SDL_Event *>(e));
}
} // namespace

void ps2x::imgui::beginInit()
{
    if (!ImGui::GetCurrentContext())
        ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    ImFontConfig cfg;
    // (rlImGui: 13 px, times the screen's scale unless the window is high-DPI, sharpened by the same scale)
    const float scale = app::GetWindowScaleDPI().y;
    cfg.SizePixels = 13.0f;
    if (!app::IsWindowState(app::FLAG_WINDOW_HIGHDPI))
        cfg.SizePixels = std::ceil(cfg.SizePixels * scale);
    cfg.RasterizerMultiply = scale;
    cfg.PixelSnapH = true;
    io.Fonts->AddFontDefault(&cfg);
}

bool ps2x::imgui::endInit()
{
    if (g_backends)
        return true;
    SDL_Window *win = static_cast<SDL_Window *>(app::sdlWindow());
    if (!app::sdlGlContext()) // port 6622: no OpenGL context (RENDERER VULKAN / DIRECTX 12): no ImGui yet
        return false;
    if (!win || !ImGui_ImplSDL3_InitForOpenGL(win, app::sdlGlContext()))
        return false;
    if (!ImGui_ImplOpenGL3_Init("#version 330"))
    {
        ImGui_ImplSDL3_Shutdown();
        return false;
    }
    g_backends = true;
    app::setEventHook(onEvent);
    return true;
}

bool ps2x::imgui::setup(bool dark)
{
    beginInit();
    if (dark)
        ImGui::StyleColorsDark();
    else
        ImGui::StyleColorsLight();
    return endInit();
}

void ps2x::imgui::begin()
{
    if (!g_backends)
        return;
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void ps2x::imgui::end()
{
    if (!g_backends)
        return;
    ImGui::Render();
    gfx::rlDrawRenderBatchActive(); // (what was drawn before the panel goes first: rlImGui drew through the same batch)
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); // (it puts back every piece of OpenGL state it changes)
}

void ps2x::imgui::shutdown()
{
    if (g_backends)
    {
        app::setEventHook(nullptr);
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        g_backends = false;
    }
    if (ImGui::GetCurrentContext())
        ImGui::DestroyContext();
}
