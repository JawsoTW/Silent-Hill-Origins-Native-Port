// sho-decomp-clean port 5302: how much video memory the game uses, for the FPS counter (11-28 1:55 AM CT: "how
// much vram does this game use?"). On Windows: the driver's own count of THIS program's video memory, through DXGI
// (IDXGIAdapter3::QueryVideoMemoryInfo: dedicated = the GPU's own memory, or an APU's carve-out; shared = system memory
// the GPU uses for us), for every vendor (NVIDIA, AMD incl. the Ally X's APU, Intel) and for everything the game holds
// there (librw, the GS renderer's buffers, raylib, the driver's own). The GPU drawing the most for us is the one shown.
// Elsewhere (Linux, or no DXGI): the whole GPU's use from GL_NVX_gpu_memory_info / GL_ATI_meminfo, marked as such.
// Asked only while the counter is shown, twice a second. Nothing in the game reads it.
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dxgi1_4.h>
#endif

#include "platform/ps2x_gl_window.h" // port 6601: OpenGL addresses through ps2x::glw (SDL3 or GLFW)

struct Ps2xVram5302 // (the same as in ps2_runtime.cpp)
{
    double dedicatedMb = -1.0, sharedMb = -1.0, totalMb = -1.0, freeMb = -1.0;
    bool wholeGpu = false;
};

namespace
{
#if defined(_WIN32)
    bool dxgiQuery(Ps2xVram5302 &out)
    {
        static IDXGIFactory1 *s_factory = nullptr;
        static bool s_tried = false;
        if (!s_tried)
        {
            s_tried = true;
            // (asked from dxgi.dll at run time: nothing new to link; there since Windows 7, QueryVideoMemoryInfo since 10)
            if (HMODULE dll = LoadLibraryW(L"dxgi.dll"))
            {
                using Create = HRESULT(WINAPI *)(REFIID, void **);
                if (auto create = reinterpret_cast<Create>(reinterpret_cast<void *>(GetProcAddress(dll, "CreateDXGIFactory1"))))
                    create(__uuidof(IDXGIFactory1), reinterpret_cast<void **>(&s_factory));
            }
            std::fprintf(stderr, "[pc] port 5302: video memory for the FPS counter %s\n",
                         s_factory ? "read through DXGI (this program's own use)" : "not readable through DXGI: the GL figure for the whole GPU");
        }
        if (!s_factory)
            return false;
        bool any = false;
        double best = -1.0;
        IDXGIAdapter1 *adapter = nullptr;
        for (UINT i = 0; s_factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i)
        {
            DXGI_ADAPTER_DESC1 desc{};
            adapter->GetDesc1(&desc);
            IDXGIAdapter3 *a3 = nullptr;
            if (!(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) &&
                SUCCEEDED(adapter->QueryInterface(__uuidof(IDXGIAdapter3), reinterpret_cast<void **>(&a3))) && a3)
            {
                DXGI_QUERY_VIDEO_MEMORY_INFO local{}, shared{};
                if (SUCCEEDED(a3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &local)) &&
                    SUCCEEDED(a3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &shared)))
                {
                    const double l = local.CurrentUsage / 1048576.0, s = shared.CurrentUsage / 1048576.0;
                    if (l + s > best) // the GPU we use the most (a laptop's other GPU only shows the window)
                    {
                        best = l + s;
                        out.dedicatedMb = l;
                        out.sharedMb = s;
                        out.totalMb = desc.DedicatedVideoMemory / 1048576.0;
                        out.wholeGpu = false;
                        any = true;
                    }
                }
                a3->Release();
            }
            adapter->Release();
        }
        return any;
    }
#endif

    // GL: the whole GPU's (NVIDIA's NVX_gpu_memory_info, AMD's ATI_meminfo); the window's context must be current
    bool glQuery(Ps2xVram5302 &out)
    {
        using GetIntegerv = void(
#if defined(_WIN32)
            __stdcall
#endif
                *)(unsigned, int *);
        using GetError = unsigned(
#if defined(_WIN32)
            __stdcall
#endif
                *)();
        static GetIntegerv getiv = reinterpret_cast<GetIntegerv>(ps2x::glw::proc("glGetIntegerv"));
        static GetError geterr = reinterpret_cast<GetError>(ps2x::glw::proc("glGetError"));
        if (!getiv || !geterr)
            return false;
        while (geterr() != 0u) // (errors from before kept out of the test)
        {
        }
        int total = -1, avail = -1;
        getiv(0x9047u, &total); // GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX (KB)
        getiv(0x9049u, &avail); // GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX (KB)
        const bool nvx = geterr() == 0u && total > 0 && avail >= 0;
        if (nvx)
        {
            out.totalMb = total / 1024.0;
            out.dedicatedMb = (total - avail) / 1024.0;
            out.wholeGpu = true;
            return true;
        }
        int ati[4] = {-1, -1, -1, -1};
        getiv(0x87FCu, ati); // TEXTURE_FREE_MEMORY_ATI: [0] = free KB in the pool
        const bool atiOk = geterr() == 0u && ati[0] >= 0;
        while (geterr() != 0u)
        {
        }
        if (atiOk)
        {
            out.freeMb = ati[0] / 1024.0; // (only what's free is known)
            out.wholeGpu = true;
            return true;
        }
        return false;
    }
}

// the last reading, asked again every half second (window thread, the window's GL context current)
bool ps2xVramQuery5302(Ps2xVram5302 &out)
{
    static Ps2xVram5302 s_last;
    static bool s_ok = false;
    static std::chrono::steady_clock::time_point s_at{};
    const auto now = std::chrono::steady_clock::now();
    if (s_at.time_since_epoch().count() == 0 || now - s_at >= std::chrono::milliseconds(500))
    {
        s_at = now;
        Ps2xVram5302 v;
        bool ok = false;
#if defined(_WIN32)
        ok = dxgiQuery(v);
#endif
        if (!ok)
            ok = glQuery(v);
        s_last = v;
        s_ok = ok;
    }
    out = s_last;
    return s_ok;
}
