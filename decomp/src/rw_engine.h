// sho decomp 0704 (second decomp thread): where RenderWare keeps things in RwEngineInstance (the RwGlobals block at
// 0x730FC8) in this game, for the hand-written RenderWare functions.
#pragma once
#include <cstdint>

namespace rw_engine
{
    const uint32_t kGlobals = 0x730FC8u;
    // stdFunc[]: the device's standard functions (RwStandardFunc order), 0x731010..
    const uint32_t kStdFunc = kGlobals + 0x48;
    enum StdFunc : uint32_t
    {
        kRasterDestroy = 5,
        kImageGetRaster = 6,
        kRasterSetImage = 7,
        kSetRasterContext = 11,
        kRasterUnlock = 16,
        kRasterRenderFast = 19,
        kRasterShowRaster = 20,
        kCameraClear = 21,
        kRasterLockPalette = 23,
        kRasterUnlockPalette = 24,
        kRasterGetMipLevels = 28
    };
    inline uint32_t stdFunc(uint32_t index) { return kStdFunc + index * 4; }
    // memoryFuncs: malloc / free / realloc / calloc, then the free-list alloc / free
    const uint32_t kMalloc = kGlobals + 0x108, kFree = kGlobals + 0x10C;
    const uint32_t kFreeListAlloc = kGlobals + 0x118, kFreeListFree = kGlobals + 0x11C;
    const uint32_t kStrlen = kGlobals + 0xF4; // stringFuncs.rwstrlen
}
