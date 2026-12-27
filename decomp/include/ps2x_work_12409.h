// port 12409 (scratchpad step 1c): the collision code's 16 KB work block. It used the scratchpad (0x70000000) for
// two jobs, one after the other on the game thread: PackAndPlace (0x2A59A8) packs the items into four 0x1000-byte
// pages there and FeedRowsToVu0Programs (0x2A4DB8) reads them back, and CopyPairToWorkBlock (0x2D4BE8) copies two
// colliding shapes there. Now both use one 16 KB block of game memory (the game's memalign, 0x315168), taken the first
// time PackAndPlace or CopyPairToWorkBlock needs it and kept for the run: the same bytes at the same offsets, only
// not in the scratchpad. FeedRowsToVu0Programs only reads where PackAndPlace packed.
// The world's work buffers (LayOutWorkBuffers, 0x2C49B0) no longer get the scratchpad as their bump top
// (StartWorldScratchTop, 0x2D56E0, leaves it 0): ScratchAlloc / FrameAlloc then take them from the game's heap, as
// they already did the first time, and FreeMeshBuffers frees them again.
// PS2X_12409_OFF=1: the scratchpad as before.
#pragma once
#include "ps2x_decomp.h"
#include <cstdio>
#include <cstdlib>

namespace ps2x_work_12409
{
    constexpr uint32_t kScratchpad = 0x70000000u;
    inline uint32_t &blockRef()
    {
        static uint32_t block = kScratchpad;
        return block;
    }
    inline bool wanted()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12409_OFF");
            return !(e && e[0] == '1');
        }();
        return on;
    }
    // where the collision work block is now (0x70000000 until it is set up, or with PS2X_12409_OFF=1)
    inline uint32_t collisionWorkBlock() { return blockRef(); }
    // from a function that may call the game: the block, set up the first time
    inline uint32_t setUpCollisionWorkBlock(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (!wanted() || blockRef() != kScratchpad)
            return blockRef();
        const uint32_t block = ps2x_decomp::call(rdram, ctx, runtime, 0x315168u, {0x40u, 0x4000u}); // memalign
        if (block != 0u)
        {
            blockRef() = block;
            std::fprintf(stderr, "[collision] port 12409: the collision work block is in game memory at 0x%x (no scratchpad)\n", block);
        }
        else
            std::fprintf(stderr, "[collision] port 12409: no game memory for the collision work block: the scratchpad as before\n");
        return blockRef();
    }
    // StartWorldScratchTop: the scratchpad as the world buffers' bump top, or 0 (the heap)
    inline uint32_t worldScratchTop() { return wanted() ? 0u : kScratchpad; }
}
