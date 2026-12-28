// Hand-written game functions 0x1ECA40 to 0x1F0B78 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1ECA40 ReserveStreamBlocks
//   0x1ECB90 InitBlockPool33E7A8
//   0x1ECC40 NewInstance54
//   0x1ECCF8 InitTiming_1ECCF8
//   0x1ECD58 Release1ECDA0AndVcall
//   0x1ECDA0 FreeAllNodes
//   0x1ECDF8 GetChunkItem
//   0x1ECE68 LoadEffectSet_1ECE68
//   0x1ECFE8 BindTreeTextures
//   0x1ED0F8 OpenSlotRpc33E7BC
//   0x1ED1F8 BindSlotTextures33E7BC
//   0x1ED330 GetAtBase33E7BC
//   0x1ED348 TreeSetFloat_1E8098
//   0x1ED3E0 TreeClear_1E7EC8
//   0x1ED478 UpdateTree_1ED478
//   0x1ED508 DtorVcallOf24CB50
//   0x1ED558 MarkAllTrees
//   0x1ED5C0 ClearAllTrees
//   0x1ED628 ClearAllTreesFull
//   0x1ED700 Advance_1ED700
//   0x1ED828 Advance_1ED828
//   0x1ED958 SetBlendTime
//   0x1EDA48 ReadPairArray_1EDA48
//   0x1EDCE8 RegisterMovieRpc
//   0x1EDDD0 InitSlot33E7BC
//   0x1EDE08 Call1EC1D0OnSlot33E7BC
//   0x1EDE50 CopySlot33E7BC
//   0x1EDE80 ReadWordToSlot33E7BC
//   0x1EDEE8 Read4ToSlot33E7BC
//   0x1EDF28 Return4_1EDF28
//   0x1EDF40 IncWord0ReturnA0
//   0x1EDF58 ReleaseRefOrFree1EC150
//   0x1EDF98 Addr6A1EB0
//   0x1EDFA8 PairArraySize
//   0x1EE028 ReturnA0_1EE028
//   0x1EE030 Start33E7D0Timer
//   0x1EE0A0 Call2EE858With33E7D0
//   0x1EE0D0 GetSlotAt33E7C0
//   0x1EE0F0 DrawBillboards
//   0x1EE828 SetModes730FE8_A5_B6
//   0x1EE870 SetModes730FE8_A5_B2
//   0x1EE8B8 SetModes730FE8Then2312A8
//   0x1EE910 DrawBillboardTree
//   0x1EE978 FreeNodeTree_1EE978
//   0x1EE9F0 BuildDiscMesh
//   0x1EECF8 Construct_1EECF8
//   0x1EEDF0 DrawLensFlare
//   0x1EF2D8 DtorSlotOwner
//   0x1EF340 New18_1EECF8
//   0x1EF368 Advance0C_1EF368
//   0x1EF3A0 Call226760Field4
//   0x1EF3C0 SetFloat10_1EF3C0
//   0x1EF3C8 SetFloat14_1EF3C8
//   0x1EF3D0 StepWindow_1EF3D0
//   0x1EF500 DrawFadeQuad
//   0x1EF8A0 Create6B4120
//   0x1EF8E0 HasNonZero10_6B4120
//   0x1EF940 Nothing_1EF940
//   0x1EF948 Ctor6A1F70
//   0x1EFA28 Init6A1F70
//   0x1EFAA8 StepWindowIfCurrent_1EFAA8
//   0x1EFB30 AddClamp01_1C
//   0x1EFB90 ResetSend6BF8C0
//   0x1EFC08 ResetState1C
//   0x1EFC20 IsOne1C
//   0x1EFC50 OpenWindow_1EFC50
//   0x1EFD78 CloseWindow_1EFD78
//   0x1EFE98 SetRwStates730FE8
//   0x1EFF10 SetModes730FE8_15_6_8
//   0x1EFF68 Call1F0B78
//   0x1EFF88 Call1F0C28
//   0x1EFFA8 SetDisplayFieldBuffers
//   0x1F0158 DrawNoiseOverlay
//   0x1F0668 CreateNoiseOverlay
//   0x1F0B78 SetGlobal33E858_1F0B78

// ===== 0x1ECA40 ReserveStreamBlocks (was 001eca40_ReserveStreamBlocks.cpp) =====
// 0x1ECA40 ReserveStreamBlocks(buf, want): makes room for `want` bytes in a stream buffer (read pos +8, end +0xC,
// first block +0x20, write block +0x14). While there is less than `want` (end - pos) and end < 0x40, a block is taken
// from the free list at 0x33E7A8 (cleared at +0 and +0x20C, the in-use count 0x33E7AC and its peak 0x33E7B0 go up), end
// grows by 8 and the block is appended (the first one also becomes the write block, +0x10 into it; later ones go on
// the last block's +0 link with +0x20C = block + 0x10). With no free block left it stops. Then n = min(want, room)
// is stored at +0x1C, 0x1ECDF8(buf, pos, room, n) fills it (result at +0x18), pos += n and n is returned.
#include "ps2x_decomp.h"
namespace fn_001eca40 {
PS2X_DECOMP(0x1ECA40, ReserveStreamBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0);
    const int64_t want = static_cast<int64_t>(reg64(ctx, 5)); // slt compares the whole register
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 16, buf);
    const auto room = [&](uint32_t end) {
        return static_cast<int64_t>(static_cast<int32_t>(end - g.ld32(buf + 8u)));
    };
    uint32_t end = g.ld32(buf + 0xCu);
    int64_t avail = room(end);
    setReg(ctx, 3, avail < want ? 1u : 0u);
    uint64_t n = static_cast<uint64_t>(want);
    bool decided = false; // n already set by the loop (want fits, or no free block)
    if (avail < want)
    {
        setReg(ctx, 9, 0x340000u);
        if (static_cast<int32_t>(end) < 0x40)
        {
            setReg(ctx, 8, 0x340000u);
            uint32_t blk = g.ld32(0x33E7A8u);
            for (;;)
            {
                if (blk == 0)
                {
                    n = static_cast<uint64_t>(avail);
                    decided = true;
                    break;
                }
                g.st32(0x33E7A8u, g.ld32(blk));
                g.st32(blk, 0);
                g.st32(blk + 0x20Cu, 0);
                const uint32_t used = g.ld32(0x33E7ACu) + 1u;
                g.st32(0x33E7ACu, used);
                if (static_cast<int32_t>(g.ld32(0x33E7B0u)) < static_cast<int32_t>(used))
                    g.st32(0x33E7B0u, used);
                end = g.ld32(buf + 0xCu) + 8u;
                const uint32_t pos = g.ld32(buf + 8u);
                setReg(ctx, 3, pos);
                const uint32_t first = g.ld32(buf + 0x20u);
                avail = static_cast<int64_t>(static_cast<int32_t>(end - pos));
                g.st32(buf + 0xCu, end);
                if (first == 0)
                {
                    g.st32(buf + 0x20u, blk);
                    g.st32(buf + 0x14u, blk + 0x10u);
                }
                else
                {
                    uint32_t last = first;
                    while (g.ld32(last) != 0)
                        last = g.ld32(last);
                    setReg(ctx, 3, last);
                    g.st32(last + 0x20Cu, blk + 0x10u);
                    g.st32(last, blk);
                }
                if (!(avail < want))
                {
                    decided = true;
                    break;
                }
                if (static_cast<int32_t>(g.ld32(buf + 0xCu)) >= 0x40)
                    break;
                blk = g.ld32(0x33E7A8u);
            }
        }
    }
    const bool less = avail < want;
    setReg(ctx, 2, !decided && less ? 1u : 0u);
    if (!decided && less)
        n = static_cast<uint64_t>(avail);
    g.st32(buf + 0x1Cu, static_cast<uint32_t>(n));
    setReg64(ctx, 7, n);
    setReg64(ctx, 6, static_cast<uint64_t>(avail));
    setReg(ctx, 5, g.ld32(buf + 8u));
    setReg(ctx, 4, buf);
    call(rdram, ctx, runtime, 0x1ECDF8u);
    const uint32_t res = reg(ctx, 2);
    const uint32_t pos = g.ld32(buf + 8u), got = g.ld32(buf + 0x1Cu);
    g.st32(buf + 0x18u, res);
    setReg(ctx, 3, pos + got);
    g.st32(buf + 8u, pos + got);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    ret(ctx, got);
}
} // namespace fn_001eca40

// ===== 0x1ECB90 InitBlockPool33E7A8 (was 001ecb90_InitBlockPool33E7A8.cpp) =====
// 0x1ECB90 InitBlockPool33E7A8(): takes 0x29400 bytes from the allocator returned by 0x24CB50() (its first function,
// fn(0x29400, 0)) and clears them (0x3124F4(m, 0, 0x29400)); they become 320 blocks of 0x210 bytes pushed on the free
// list at 0x33E7A8 (next at +0). In each block the words at +0x4C, +0x8C, ... +0x1CC point 4 bytes on (at the next
// 0x40-byte item) and +0x20C is 0. Returns the head before the last push.
#include "ps2x_decomp.h"
namespace fn_001ecb90 {
PS2X_DECOMP(0x1ECB90, InitBlockPool33E7A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x29400u, 0u});
    uint32_t block = reg(ctx, 2);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x29400u);
    call(rdram, ctx, runtime, 0x3124F4u);
    uint32_t head = 0;
    for (uint32_t i = 0; i < 320; ++i)
    {
        const uint32_t next = block + 0x210u;
        for (uint32_t k = 0; k < 8; ++k)
            g.st32(block + 0x20Cu - k * 0x40u, next - k * 0x40u);
        g.st32(block + 0x20Cu, 0);
        head = g.ld32(0x33E7A8u);
        g.st32(block, head);
        g.st32(0x33E7A8u, block);
        block = next;
    }
    ret(ctx, head);
}
} // namespace fn_001ecb90

// ===== 0x1ECC40 NewInstance54 (was 001ecc40_NewInstance54.cpp) =====
// 0x1ECC40 NewInstance54(src): m = 0x54 cleared bytes from the allocator returned by 0x24CB50() (its first function,
// fn(0x54, 0), then 0x3124F4(m, 0, 0x54)); m+0 = src; 0x1ECCF8(m); 0x1E7EC8(table[src+8], table[src+0xC], m, 0) with
// table = the word at +8 of the object at src+4. The live count at 0x33E7B4 goes up by 1 (the peak at 0x33E7B8
// follows it). Returns m.
#include "ps2x_decomp.h"
namespace fn_001ecc40 {
PS2X_DECOMP(0x1ECC40, NewInstance54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x54u, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x54u);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(m, src);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, 0x1ECCF8u);
    const uint32_t table = g.ld32(g.ld32(src + 4u) + 8u);
    const uint32_t pb = (g.ld32(src + 0xCu) << 2) + table;
    const uint32_t pa = (g.ld32(src + 8u) << 2) + table;
    setReg(ctx, 2, pa);
    setReg(ctx, 3, pb);
    setReg(ctx, 4, g.ld32(pa));
    setReg(ctx, 5, g.ld32(pb));
    setReg64(ctx, 6, m64);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x1E7EC8u);
    const uint32_t live = g.ld32(0x33E7B4u) + 1u;
    const bool peak = static_cast<int32_t>(g.ld32(0x33E7B8u)) < static_cast<int32_t>(live);
    g.st32(0x33E7B4u, live);
    if (peak)
        g.st32(0x33E7B8u, live);
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_001ecc40

// ===== 0x1ECCF8 InitTiming_1ECCF8 (was 001eccf8_InitTiming_1ECCF8.cpp) =====
// 0x1ECCF8 InitTiming_1ECCF8(obj): 0x1ECDA0(obj), then floats +0x3C = 1.0, +0x30 = 1/24, +0x44 = 10.0 and words +4,
// +0x40, +0x34, +0x4C, +0x48 = 0.
#include "ps2x_decomp.h"
namespace fn_001eccf8 {
PS2X_DECOMP(0x1ECCF8, InitTiming_1ECCF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1ECDA0u);
    ctx->f[0] = 1.0f;
    const uint32_t k24 = 0x3D2AAAABu;
    std::memcpy(&ctx->f[1], &k24, 4);
    ctx->f[2] = 10.0f;
    g.stf(obj + 0x3Cu, 1.0f);
    g.st32(obj + 0x30u, k24);
    g.stf(obj + 0x44u, 10.0f);
    g.st32(obj + 4u, 0);
    g.st32(obj + 0x40u, 0);
    g.st32(obj + 0x34u, 0);
    g.st32(obj + 0x4Cu, 0);
    g.st32(obj + 0x48u, 0);
    retVoid(ctx);
}
} // namespace fn_001eccf8

// ===== 0x1ECD58 Release1ECDA0AndVcall (was 001ecd58_Release1ECDA0AndVcall.cpp) =====
// 0x1ECD58 Release1ECDA0AndVcall(obj, ...): 0x1ECDA0(obj, ...); the count at 0x33E7B4 -= 1; t = 0x24CB50 (with the
// registers as the first call left them); then the function at t+4 is called with obj.
#include "ps2x_decomp.h"
namespace fn_001ecd58 {
PS2X_DECOMP(0x1ECD58, Release1ECDA0AndVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1ECDA0u);
    const uint32_t n = g.ld32(0x33E7B4u) - 1u;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, n);
    g.st32(0x33E7B4u, n);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001ecd58

// ===== 0x1ECDA0 FreeAllNodes (was 001ecda0_FreeAllNodes.cpp) =====
// 0x1ECDA0 FreeAllNodes(list): clears list->+8 / +0xC, moves every node of the chain at list->+0x20 (next at +0) onto
// the global free list at 0x33E7A8, counting 0x33E7AC down once per node, then clears list->+0x14. Returns the last
// count (or 0 if the chain was empty).
#include "ps2x_decomp.h"
namespace fn_001ecda0 {
PS2X_DECOMP(0x1ECDA0, FreeAllNodes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    uint32_t v0 = g.ld32(list + 0x20);
    g.st32(list + 0xC, 0);
    g.st32(list + 8, 0);
    while (g.ld32(list + 0x20) != 0)
    {
        const uint32_t n = g.ld32(list + 0x20);
        g.st32(list + 0x20, g.ld32(n));
        g.st32(n, g.ld32(0x33E7A8u));
        g.st32(0x33E7A8u, n);
        v0 = g.ld32(0x33E7ACu) - 1;
        g.st32(0x33E7ACu, v0);
    }
    g.st32(list + 0x14, 0);
    ret(ctx, v0);
}
} // namespace fn_001ecda0

// ===== 0x1ECDF8 GetChunkItem (was 001ecdf8_GetChunkItem.cpp) =====
// 0x1ECDF8 GetChunkItem(list, index): items are kept 8 to a chunk (chunks chained from list->+0x20, next at +0; items
// of 64 bytes from chunk+0x10). Returns item index's address, or 0 if the chain is too short.
#include "ps2x_decomp.h"
namespace fn_001ecdf8 {
PS2X_DECOMP(0x1ECDF8, GetChunkItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t index = static_cast<int32_t>(arg(ctx, 1));
    uint32_t chunk = g.ld32(arg(ctx, 0) + 0x20);
    const int32_t q = index / 8, rem = index - q * 8;
    if (chunk == 0)
        return ret(ctx, 0);
    for (int32_t i = q; i > 0; --i)
        if ((chunk = g.ld32(chunk)) == 0)
            return ret(ctx, 0);
    ret(ctx, chunk + static_cast<uint32_t>(rem) * 64 + 0x10);
}
} // namespace fn_001ecdf8

// ===== 0x1ECE68 LoadEffectSet_1ECE68 (was 001ece68_LoadEffectSet_1ECE68.cpp) =====
// 0x1ECE68 LoadEffectSet_1ECE68(obj, name): with both, finds the set 0x2EEB08(name, 0x6A1E98) and allocates two
// arrays of its count (+4) words (the allocator of 0x24CB50; the second cleared with 0x3124F4), clears the first
// and walks obj twice with 0x255168(obj, 0x1ED0F8 / 0x1ED1F8, &{first, name, second, found}); the result is a new
// 12-byte node {obj, found, second} (0x2023C0). The first array is freed again. Returns the node, or 0.
#include "ps2x_decomp.h"
namespace fn_001ece68 {
PS2X_DECOMP(0x1ECE68, LoadEffectSet_1ECE68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (reg64(ctx, 4) == 0 || reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    Frame f(ctx, 0x80);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x255168 sees next to the block
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t at[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2EEB08u, {name, 0x6A1E98u});
    if (set == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t first = call(rdram, ctx, runtime, g.ld32(heap), {g.ld32(set + 4u) << 2, 0});
    if (first == 0)
    {
        ret(ctx, 0);
        return;
    }
    heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t second = call(rdram, ctx, runtime, g.ld32(heap), {g.ld32(set + 4u) << 2, 0});
    call(rdram, ctx, runtime, 0x3124F4u, {second, 0, g.ld32(set + 4u) << 2});
    uint32_t node = 0;
    if (second != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(set + 4u));
        for (int32_t k = 0; k < n; ++k)
            g.st32(first + static_cast<uint32_t>(k) * 4u, 0);
        const uint32_t block = f.at(0);
        g.st32(block + 4u, name);
        g.st32(block, first);
        g.st32(block + 0xCu, 0);
        g.st32(block + 8u, second);
        call(rdram, ctx, runtime, 0x255168u, {obj, 0x1ED0F8u, block});
        call(rdram, ctx, runtime, 0x255168u, {obj, 0x1ED1F8u, block});
        node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
        const uint32_t found = g.ld32(block + 0xCu);
        g.st32(node, obj);
        g.st32(node + 8u, second);
        g.st32(node + 4u, found);
    }
    heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    call(rdram, ctx, runtime, g.ld32(heap + 4u), {first});
    ret(ctx, node);
}
} // namespace fn_001ece68

// ===== 0x1ECFE8 BindTreeTextures (was 001ecfe8_BindTreeTextures.cpp) =====
// 0x1ECFE8 BindTreeTextures(node, table): recursively for the children +0x10 and +0x14 first. Then, for a node that
// is used (+4) and not yet bound (+0x1C, +0x20 and +0 all 0): +0x1C = table[+8], +0x20 = table[+0xC],
// 0x1E9D90(node, table, +0x1C), +0 = 0x1ECC40(node); when that worked and +0x20 is set, copies (0x312FA8, 0xFF bytes)
// into node+0x2C the name at +0x10 of the item 0x1EC0B8(node) points at, or 0x6A1E90 when there is none.
// 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"
namespace fn_001ecfe8 {
PS2X_DECOMP(0x1ECFE8, BindTreeTextures, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), table64 = reg64(ctx, 5);
    const uint32_t node = static_cast<uint32_t>(node64), table = static_cast<uint32_t>(table64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, node64);
    setReg64(ctx, 17, table64);
    const auto done = [&]
    {
        std::memcpy(&ctx->r[16], s, 32);
        retVoid(ctx);
    };
    const uint32_t left = g.ld32(node + 0x10u);
    setReg(ctx, 4, left);
    if (left != 0)
        call(rdram, ctx, runtime, 0x1ECFE8u);
    const uint32_t right = g.ld32(node + 0x14u);
    setReg(ctx, 4, right);
    if (right != 0)
    {
        setReg64(ctx, 5, table64);
        call(rdram, ctx, runtime, 0x1ECFE8u);
    }
    for (const uint32_t off : {4u, 0x1Cu, 0x20u, 0u})
    {
        const uint32_t v = g.ld32(node + off);
        setReg(ctx, 2, v);
        if ((off == 4u) == (v == 0))
            return done();
    }
    const uint32_t a = g.ld32((g.ld32(node + 8u) << 2) + table);
    g.st32(node + 0x1Cu, a);
    const uint32_t bAt = (g.ld32(node + 0xCu) << 2) + table;
    setReg(ctx, 3, bAt);
    const uint32_t b = g.ld32(bAt);
    g.st32(node + 0x20u, b);
    setReg(ctx, 2, b);
    setReg64(ctx, 4, node64);
    setReg64(ctx, 5, table64);
    setReg(ctx, 6, a);
    call(rdram, ctx, runtime, 0x1E9D90u);
    setReg64(ctx, 4, node64);
    call(rdram, ctx, runtime, 0x1ECC40u);
    const uint64_t bound = reg64(ctx, 2);
    g.st32(node, static_cast<uint32_t>(bound));
    if (bound == 0)
        return done();
    const uint32_t tex = g.ld32(node + 0x20u);
    setReg(ctx, 2, tex);
    setReg64(ctx, 4, node64);
    if (tex == 0)
        return done();
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x1EC0B8u);
    uint32_t item = 0;
    if (reg64(ctx, 2) != 0)
        item = g.ld32(reg(ctx, 2));
    setReg(ctx, 17, item);
    setReg(ctx, 4, node + 0x2Cu);
    setReg(ctx, 6, 0xFFu);
    setReg(ctx, 5, item != 0 ? item + 0x10u : 0x6A1E90u);
    call(rdram, ctx, runtime, 0x312FA8u);
    done();
}
} // namespace fn_001ecfe8

// ===== 0x1ED0F8 OpenSlotRpc33E7BC (was 001ed0f8_OpenSlotRpc33E7BC.cpp) =====
// 0x1ED0F8 OpenSlotRpc33E7BC(obj, list): nothing when list is 0. When obj's slot id (obj + word at 0x33E7BC) is >= 0,
// slot+4 = h = 0x1EC378(id, obj, list+4, list+0) and, when h is set, 0x1DCE38(obj); when no h came back and the id
// is >= 0, obj's draw function (+0x48) = 0x1DCE30. A set h is added to list's table (+8, 8-byte records {obj, h},
// count +0xC). Returns obj (whole register). 0x50-byte frame: return address at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"
namespace fn_001ed0f8 {
PS2X_DECOMP(0x1ED0F8, OpenSlotRpc33E7BC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, list64);
    if (list64 != 0)
    {
        setReg(ctx, 18, 0x340000u);
        setReg(ctx, 19, 0);
        uint64_t h = 0;
        const uint32_t id = g.ld32(obj + g.ld32(0x33E7BCu));
        setReg(ctx, 4, id);
        setReg(ctx, 6, g.ld32(list + 4u));
        setReg(ctx, 7, g.ld32(list));
        if (static_cast<int32_t>(id) >= 0)
        {
            setReg64(ctx, 5, obj64);
            call(rdram, ctx, runtime, 0x1EC378u);
            h = reg64(ctx, 2);
            setReg64(ctx, 19, h);
            g.st32(obj + g.ld32(0x33E7BCu) + 4u, static_cast<uint32_t>(h));
        }
        if (h != 0)
        {
            setReg64(ctx, 4, obj64);
            call(rdram, ctx, runtime, 0x1DCE38u);
            const uint32_t table = g.ld32(list + 8u);
            g.st32((g.ld32(list + 0xCu) << 3) + table + 4u, static_cast<uint32_t>(h));
            g.st32((g.ld32(list + 0xCu) << 3) + g.ld32(list + 8u), obj);
            const uint32_t n = g.ld32(list + 0xCu) + 1u;
            setReg(ctx, 3, (g.ld32(list + 0xCu) << 3) + g.ld32(list + 8u));
            g.st32(list + 0xCu, n);
        }
        else
        {
            const uint32_t slotId = g.ld32(obj + g.ld32(0x33E7BCu));
            setReg(ctx, 3, slotId);
            if (static_cast<int32_t>(slotId) >= 0)
                g.st32(obj + 0x48u, 0x1DCE30u);
        }
    }
    std::memcpy(&ctx->r[16], s, 64);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001ed0f8

// ===== 0x1ED1F8 BindSlotTextures33E7BC (was 001ed1f8_BindSlotTextures33E7BC.cpp) =====
// 0x1ED1F8 BindSlotTextures33E7BC(obj, list): when list is set and obj's slot (obj + word at 0x33E7BC) has a root
// node (+4), does for that root what BindTreeTextures (0x1ECFE8) does, with list's first word as the table: the
// children (+0x10, +0x14) through 0x1ECFE8, then binds the root itself when it is used and not yet bound (+0x1C,
// +0x20 = table entries, 0x1E9D90, +0 = 0x1ECC40, name copied into +0x2C). Returns obj (whole register). 0x40-byte
// frame: return address at +0, s2 at +0x10, s1 at +0x20, s0 at +0x30.
#include "ps2x_decomp.h"
namespace fn_001ed1f8 {
PS2X_DECOMP(0x1ED1F8, BindSlotTextures33E7BC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64), list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 18, obj64);
    const auto done = [&]
    {
        std::memcpy(&ctx->r[16], s, 48);
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
    };
    if (list64 == 0)
        return done();
    setReg(ctx, 3, 0x340000u);
    const uint32_t root = g.ld32(obj + g.ld32(0x33E7BCu) + 4u);
    const uint32_t table = g.ld32(list);
    setReg(ctx, 16, root);
    setReg(ctx, 17, table);
    if (root == 0)
        return done();
    for (const uint32_t off : {0x10u, 0x14u})
    {
        const uint32_t child = g.ld32(root + off);
        setReg(ctx, 4, child);
        if (child != 0)
        {
            setReg(ctx, 5, table);
            call(rdram, ctx, runtime, 0x1ECFE8u);
        }
    }
    for (const uint32_t off : {4u, 0x1Cu, 0x20u, 0u})
    {
        const uint32_t v = g.ld32(root + off);
        if ((off == 4u) == (v == 0))
            return done();
    }
    const uint32_t a = g.ld32((g.ld32(root + 8u) << 2) + table);
    g.st32(root + 0x1Cu, a);
    const uint32_t bAt = (g.ld32(root + 0xCu) << 2) + table;
    setReg(ctx, 3, bAt);
    const uint32_t b = g.ld32(bAt);
    g.st32(root + 0x20u, b);
    setReg(ctx, 2, b);
    setReg(ctx, 4, root);
    setReg(ctx, 5, table);
    setReg(ctx, 6, a);
    call(rdram, ctx, runtime, 0x1E9D90u);
    setReg(ctx, 4, root);
    call(rdram, ctx, runtime, 0x1ECC40u);
    const uint64_t bound = reg64(ctx, 2);
    g.st32(root, static_cast<uint32_t>(bound));
    if (bound == 0)
        return done();
    setReg(ctx, 4, root);
    if (g.ld32(root + 0x20u) == 0)
        return done();
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x1EC0B8u);
    uint32_t item = 0;
    if (reg64(ctx, 2) != 0)
        item = g.ld32(reg(ctx, 2));
    setReg(ctx, 17, item);
    setReg(ctx, 4, root + 0x2Cu);
    setReg(ctx, 6, 0xFFu);
    setReg(ctx, 5, item != 0 ? item + 0x10u : 0x6A1E90u);
    call(rdram, ctx, runtime, 0x312FA8u);
    done();
}
} // namespace fn_001ed1f8

// ===== 0x1ED330 GetAtBase33E7BC (was 001ed330_GetAtBase33E7BC.cpp) =====
// 0x1ED330 GetAtBase33E7BC(value): the word at off + the base held at 0x33E7BC.
#include "ps2x_decomp.h"
namespace fn_001ed330 {
PS2X_DECOMP(0x1ED330, GetAtBase33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E7BCu)));
}
} // namespace fn_001ed330

// ===== 0x1ED348 TreeSetFloat_1E8098 (was 001ed348_TreeSetFloat_1E8098.cpp) =====
// 0x1ED348 TreeSetFloat_1E8098(node, f12): if node+0 is set: (node+0)+4 = node+0x12C = f12 and 0x1E8098(table[i],
// table[j], node+0) with table = (node+4)+8, i = node+8, j = node+0xC; then the same for the children at +0x14
// and +0x10.
#include "ps2x_decomp.h"
namespace fn_001ed348 {
PS2X_DECOMP(0x1ED348, TreeSetFloat_1E8098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    const float v = ctx->f[12];
    const uint32_t p = g.ld32(n);
    setReg(ctx, 6, p);
    if (p != 0)
    {
        const uint32_t a1 = g.ld32(n + 4u);
        uint32_t i = g.ld32(n + 8u);
        uint32_t j = g.ld32(n + 0xCu);
        const uint32_t tab = g.ld32(a1 + 8u);
        j = (j << 2) + tab;
        i = (i << 2) + tab;
        setReg(ctx, 2, i);
        setReg(ctx, 4, g.ld32(i));
        setReg(ctx, 5, g.ld32(j));
        g.stf(p + 4u, v);
        g.stf(n + 0x12Cu, v);
        setReg(ctx, 6, g.ld32(n));
        call(rdram, ctx, runtime, 0x1E8098u);
    }
    uint32_t c = g.ld32(n + 0x14u);
    setReg(ctx, 4, c);
    if (c != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1ED348u);
    }
    c = g.ld32(n + 0x10u);
    setReg(ctx, 4, c);
    if (c != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1ED348u);
    }
    retVoid(ctx);
}
} // namespace fn_001ed348

// ===== 0x1ED3E0 TreeClear_1E7EC8 (was 001ed3e0_TreeClear_1E7EC8.cpp) =====
// 0x1ED3E0 TreeClear_1E7EC8(node): node+0x12C = 0; if node+0 is set and table[i], table[j] are both set (table =
// (node+4)+8, i = node+8, j = node+0xC): 0x1E7EC8(table[i], table[j], node+0, 0); then the same for the children at
// +0x14 and +0x10.
#include "ps2x_decomp.h"
namespace fn_001ed3e0 {
PS2X_DECOMP(0x1ED3E0, TreeClear_1E7EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    g.st32(n + 0x12Cu, 0);
    const uint32_t p = g.ld32(n);
    setReg(ctx, 6, p);
    if (p != 0)
    {
        const uint32_t a0 = g.ld32(n + 4u);
        uint32_t i = g.ld32(n + 8u);
        const uint32_t tab = g.ld32(a0 + 8u);
        uint32_t j = g.ld32(n + 0xCu);
        i = (i << 2) + tab;
        const uint32_t x = g.ld32(i);
        j = (j << 2) + tab;
        const uint32_t y = g.ld32(j);
        setReg(ctx, 2, i);
        setReg(ctx, 4, x);
        setReg(ctx, 5, y);
        if (x != 0 && y != 0)
        {
            setReg(ctx, 7, 0);
            call(rdram, ctx, runtime, 0x1E7EC8u);
        }
    }
    uint32_t c = g.ld32(n + 0x14u);
    setReg(ctx, 4, c);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1ED3E0u);
    c = g.ld32(n + 0x10u);
    setReg(ctx, 4, c);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1ED3E0u);
    retVoid(ctx);
}
} // namespace fn_001ed3e0

// ===== 0x1ED478 UpdateTree_1ED478 (was 001ed478_UpdateTree_1ED478.cpp) =====
// 0x1ED478 UpdateTree_1ED478(node, dt*): node+0x12C += *dt, 0x1EC6F8(node[0], dt) when node[0] is set, then the same
// for the +0x14 and +0x10 subtrees.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ed478 {
PS2X_DECOMP(0x1ED478, UpdateTree_1ED478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), dt = arg(ctx, 1);
    ctx->f[1] = g.ldf(dt);
    ctx->f[0] = FPU_ADD_S(g.ldf(node + 0x12Cu), ctx->f[1]);
    g.stf(node + 0x12Cu, ctx->f[0]);
    if (const uint32_t m = g.ld32(node))
        call(rdram, ctx, runtime, 0x1EC6F8u, {m, dt});
    if (const uint32_t l = g.ld32(node + 0x14u))
        call(rdram, ctx, runtime, 0x1ED478u, {l, dt});
    if (const uint32_t r = g.ld32(node + 0x10u))
        call(rdram, ctx, runtime, 0x1ED478u, {r, dt});
    retVoid(ctx);
}
} // namespace fn_001ed478

// ===== 0x1ED508 DtorVcallOf24CB50 (was 001ed508_DtorVcallOf24CB50.cpp) =====
// 0x1ED508 DtorVcallOf24CB50(obj, flags, ...): t = 0x24CB50(obj, flags, ...); the function at t+4 is called with the
// word at obj+8; then if flags bit 0 is set, 0x2022E0(obj) (frees it).
#include "ps2x_decomp.h"
namespace fn_001ed508 {
PS2X_DECOMP(0x1ED508, DtorVcallOf24CB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(obj) + 8u));
    call(rdram, ctx, runtime, fn);
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
} // namespace fn_001ed508

// ===== 0x1ED558 MarkAllTrees (was 001ed558_MarkAllTrees.cpp) =====
// 0x1ED558 MarkAllTrees(set): for each of the count (set+4) pairs at (word at set+8), 8 bytes each:
// 0x1EBF70(pair.second) (TreeMarkAll50). Returns 0 (the count when it is <= 0).
#include "ps2x_decomp.h"
namespace fn_001ed558 {
PS2X_DECOMP(0x1ED558, MarkAllTrees, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const uint32_t n0 = g.ld32(set + 4u);
    uint32_t p = g.ld32(set + 8u);
    if (static_cast<int32_t>(n0) <= 0)
        return ret(ctx, n0);
    int32_t k = 0;
    bool more;
    do
    {
        const uint32_t t = g.ld32(p + 4u);
        ++k;
        p += 8u;
        call(rdram, ctx, runtime, 0x1EBF70u, {t});
        more = k < static_cast<int32_t>(g.ld32(set + 4u));
    } while (more);
    ret(ctx, 0);
}
} // namespace fn_001ed558

// ===== 0x1ED5C0 ClearAllTrees (was 001ed5c0_ClearAllTrees.cpp) =====
// 0x1ED5C0 ClearAllTrees(set): as 0x1ED558 with 0x1EBFC8 (TreeClearAll50).
#include "ps2x_decomp.h"
namespace fn_001ed5c0 {
PS2X_DECOMP(0x1ED5C0, ClearAllTrees, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const uint32_t n0 = g.ld32(set + 4u);
    uint32_t p = g.ld32(set + 8u);
    if (static_cast<int32_t>(n0) <= 0)
        return ret(ctx, n0);
    int32_t k = 0;
    bool more;
    do
    {
        const uint32_t t = g.ld32(p + 4u);
        ++k;
        p += 8u;
        call(rdram, ctx, runtime, 0x1EBFC8u, {t});
        more = k < static_cast<int32_t>(g.ld32(set + 4u));
    } while (more);
    ret(ctx, 0);
}
} // namespace fn_001ed5c0

// ===== 0x1ED628 ClearAllTreesFull (was 001ed628_ClearAllTreesFull.cpp) =====
// 0x1ED628 ClearAllTreesFull(set): for each of the count (set+4) pairs at (set+8), 8 bytes each: the tree at
// pair.second gets what TreeClear_1E7EC8 (0x1ED3E0) does, written out here for the root (node+0x12C = 0; 0x1E7EC8
// when node+0 and both table entries are set) with 0x1ED3E0 for its two children. Returns 0 (the count when <= 0).
#include "ps2x_decomp.h"
namespace fn_001ed628 {
PS2X_DECOMP(0x1ED628, ClearAllTreesFull, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCount = 0x4, kPairs = 0x8;
    const uint32_t set = arg(ctx, 0);
    uint32_t pair = g.ld32(set + kPairs);
    int32_t n = static_cast<int32_t>(g.ld32(set + kCount));
    if (n <= 0)
        return ret(ctx, static_cast<uint32_t>(n));
    for (int32_t i = 0; i < n; pair += 8u)
    {
        const uint32_t node = g.ld32(pair + 4u);
        const uint32_t owner = g.ld32(node);
        g.st32(node + 0x12Cu, 0);
        setReg(ctx, 6, owner);
        if (owner != 0)
        {
            const uint32_t tab = g.ld32(g.ld32(node + 4u) + 8u);
            const uint32_t ia = (g.ld32(node + 8u) << 2) + tab;
            const uint32_t ib = (g.ld32(node + 0xCu) << 2) + tab;
            const uint32_t a = g.ld32(ia), b = g.ld32(ib);
            setReg(ctx, 2, ia);
            setReg(ctx, 4, a);
            setReg(ctx, 5, b);
            if (a != 0 && b != 0)
            {
                setReg(ctx, 7, 0);
                call(rdram, ctx, runtime, 0x1E7EC8u);
            }
        }
        uint32_t child = g.ld32(node + 0x14u);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1ED3E0u);
        child = g.ld32(node + 0x10u);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1ED3E0u);
        ++i;
        n = static_cast<int32_t>(g.ld32(set + kCount));
    }
    ret(ctx, 0);
}
} // namespace fn_001ed628

// ===== 0x1ED700 Advance_1ED700 (was 001ed700_Advance_1ED700.cpp) =====
// 0x1ED700 Advance_1ED700(set, f12 = dt, f13 = dt2): each step outside 0..10 becomes 0.02; for each of the set's
// entries (count +4, 8-byte entries at *(+8) with the node at +4) the node's time +0x12C grows by dt, then its own
// object (+0) gets 0x1EC6F8(obj, &steps) and the children +0x14 and +0x10 get 0x1ED478(child, &steps).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ed700 {
PS2X_DECOMP(0x1ED700, Advance_1ED700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]); // the prologue's saves, which the callees see next to the steps
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const float kBad = asFloat(0x3CA3D70Au);
    float dt = ctx->f[12], dt2 = ctx->f[13];
    if (FPU_C_OLT_S(dt, 0.0f) || FPU_C_OLT_S(10.0f, dt))
        dt = kBad;
    ctx->f[0] = 0.0f;
    if (FPU_C_OLT_S(dt2, 0.0f))
        dt2 = kBad;
    else
    {
        ctx->f[0] = 10.0f;
        if (FPU_C_OLT_S(10.0f, dt2))
            dt2 = kBad;
    }
    ctx->f[12] = dt;
    ctx->f[13] = dt2;
    const uint32_t steps = f.at(0);
    g.stf(steps + 4u, dt2);
    g.stf(steps, dt);
    uint32_t entry = g.ld32(set + 8u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set + 4u)); ++i, entry += 8u)
    {
        const uint32_t node = g.ld32(entry + 4u);
        const float time = FPU_ADD_S(g.ldf(node + 0x12Cu), g.ldf(steps));
        ctx->f[0] = time;
        const uint32_t own = g.ld32(node);
        g.stf(node + 0x12Cu, time);
        if (own != 0)
            call(rdram, ctx, runtime, 0x1EC6F8u, {own, steps});
        if (g.ld32(node + 0x14u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x14u), steps});
        if (g.ld32(node + 0x10u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x10u), steps});
    }
    ret(ctx, 0);
}
} // namespace fn_001ed700

// ===== 0x1ED828 Advance_1ED828 (was 001ed828_Advance_1ED828.cpp) =====
// 0x1ED828 Advance_1ED828(set, f12 = dt): 0x1ED700 with one step for both (outside 0..10 it becomes 0.02): each
// entry's node time +0x12C grows by dt, its object gets 0x1EC6F8(obj, &steps) and the children +0x14 and +0x10
// 0x1ED478(child, &steps).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ed828 {
PS2X_DECOMP(0x1ED828, Advance_1ED828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q[0]); // the prologue's saves, which the callees see next to the steps
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), q[6]);
        g.st64(f.at(0x28u), q[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const float kBad = asFloat(0x3CA3D70Au);
    float dt = ctx->f[12], dt2 = ctx->f[12];
    if (FPU_C_OLT_S(dt, 0.0f) || FPU_C_OLT_S(10.0f, dt))
        dt = kBad;
    ctx->f[0] = 0.0f;
    if (FPU_C_OLT_S(dt2, 0.0f))
        dt2 = kBad;
    else
    {
        ctx->f[0] = 10.0f;
        if (FPU_C_OLT_S(10.0f, dt2))
            dt2 = kBad;
    }
    ctx->f[12] = dt;
    ctx->f[1] = dt2;
    const uint32_t steps = f.at(0);
    g.stf(steps + 4u, dt2);
    g.stf(steps, dt);
    uint32_t entry = g.ld32(set + 8u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set + 4u)); ++i, entry += 8u)
    {
        const uint32_t node = g.ld32(entry + 4u);
        const float time = FPU_ADD_S(g.ldf(node + 0x12Cu), g.ldf(steps));
        ctx->f[0] = time;
        const uint32_t own = g.ld32(node);
        g.stf(node + 0x12Cu, time);
        if (own != 0)
            call(rdram, ctx, runtime, 0x1EC6F8u, {own, steps});
        if (g.ld32(node + 0x14u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x14u), steps});
        if (g.ld32(node + 0x10u) != 0)
            call(rdram, ctx, runtime, 0x1ED478u, {g.ld32(node + 0x10u), steps});
    }
    ret(ctx, 0);
}
} // namespace fn_001ed828

// ===== 0x1ED958 SetBlendTime (was 001ed958_SetBlendTime.cpp) =====
// 0x1ED958 SetBlendTime(set, time in f12): for each of set's entries (+4 count, +8 array, 8 bytes each, the item at
// +4): when the item's +0 (a target) is set, stores time at target+4 and item+0x12C and calls 0x1E8098(key a, key b,
// target) with the keys taken from the table at +8 of item+4 by the indexes item+8 and item+0xC; then 0x1ED348(child,
// time) for item+0x14 and item+0x10 when set. 0x60-byte frame: return address at +0, s3..s0 at +0x10..+0x40, f20 at
// +0x50.
#include "ps2x_decomp.h"
namespace fn_001ed958 {
PS2X_DECOMP(0x1ED958, SetBlendTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const float time = ctx->f[12];
    Frame f(ctx, 0x60);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0), reg64(ctx, 31));
    ctx->f[20] = time;
    setReg64(ctx, 19, set64);
    int32_t count = static_cast<int32_t>(g.ld32(set + 4u));
    uint32_t entry = g.ld32(set + 8u);
    setReg(ctx, 2, static_cast<uint32_t>(count));
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            setReg(ctx, 17, entry);
            setReg(ctx, 18, static_cast<uint32_t>(i));
            const uint32_t item = g.ld32(entry + 4u);
            setReg(ctx, 16, item);
            const uint32_t target = g.ld32(item);
            setReg(ctx, 6, target);
            if (target != 0)
            {
                const uint32_t keys = g.ld32(g.ld32(item + 4u) + 8u);
                const uint32_t pa = (g.ld32(item + 8u) << 2) + keys, pb = (g.ld32(item + 0xCu) << 2) + keys;
                setReg(ctx, 2, pa);
                setReg(ctx, 3, pb);
                setReg(ctx, 4, g.ld32(pa));
                setReg(ctx, 5, g.ld32(pb));
                g.stf(target + 4u, time);
                g.stf(item + 0x12Cu, time);
                setReg(ctx, 6, g.ld32(item));
                call(rdram, ctx, runtime, 0x1E8098u);
            }
            for (const uint32_t off : {0x14u, 0x10u})
            {
                const uint32_t child = g.ld32(item + off);
                setReg(ctx, 4, child);
                if (child != 0)
                {
                    ctx->f[12] = time;
                    call(rdram, ctx, runtime, 0x1ED348u);
                }
            }
            count = static_cast<int32_t>(g.ld32(set + 4u));
            setReg(ctx, 2, static_cast<uint32_t>(count));
            ++i;
            entry += 8u;
        } while (i < count);
        setReg(ctx, 2, 0); // slt's result
    }
    std::memcpy(&ctx->r[16], s, 64);
    ctx->f[20] = f20;
    retVoid(ctx);
}
} // namespace fn_001ed958

// ===== 0x1EDA48 ReadPairArray_1EDA48 (was 001eda48_ReadPairArray_1EDA48.cpp) =====
// 0x1EDA48 ReadPairArray_1EDA48(stream): reads an array of pair entries (the reader for PairArraySize 0x1EDFA8).
// Reads the count (0x249EF8 RwStreamReadInt32(stream, &count, 4)); allocates the array (0x1EC0D8 NewArrayHeader)
// and marks it (+0 = 1). Then for each entry: reads its two tables (0x1E3880 ReadTable, twice; a missing one
// returns 0 at once), takes its kind from the first table (0x1E3B80 OffsetTableEntry8(first, 1)), allocates the
// entry from the allocator (0x24CB50, its first function) with the kind's size (0x2C for kinds 0-2 and 4, 0x38 for
// 3 and 5, 0x18 for 6 and 7, 0x10 otherwise), clears it and stores {kind, first, second} at +0 / +4 / +8.
// Next each entry is set up by its kind (0x1EC668, 0x1EB6C0, 0x1EB808, 0x1EB9C8, 0x1EC6B8, 0x1EA3B0, 0x1EBB00,
// 0x1EBB00; the game goes through the jump tables at 0x6A1EC0 and 0x6A1EE0); entries of kind 0-3 get +0x28 =
// 0x1EC4E8(i, array); finally both tables of every entry are released (0x1E3A40) and cleared. Returns the array.
// Starts past four dead instructions of the 0x1EDA38 entry. 0xB0-byte frame: count +0, stream +4, ra +0x10,
// fp +0x20, s7 .. s0 +0x30 .. +0xA0 (128-bit saves).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001eda48 {
PS2X_DECOMP(0x1EDA48, ReadPairArray_1EDA48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    for (int k = 0; k < 8; ++k)
        sq(16 + k, sp + 0xA0u - k * 0x10u); // s0 +0xA0 .. s7 +0x30
    sq(30, sp + 0x20u);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int k = 0; k < 8; ++k)
            lq(16 + k, sp + 0xA0u - k * 0x10u);
        lq(30, sp + 0x20u);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    g.st32(sp + 4u, arg(ctx, 0));
    g.st32(sp + 0u, 0u);
    setReg(ctx, 6, 4u);
    setReg(ctx, 5, sp);
    if (call(rdram, ctx, runtime, 0x249EF8u) == 0) // RwStreamReadInt32(stream, &count, 4)
        return finish(0);
    setReg(ctx, 4, g.ld32(sp));
    const uint32_t array = call(rdram, ctx, runtime, 0x1EC0D8u); // NewArrayHeader(count)
    setReg64(ctx, 30, reg64(ctx, 2));
    if (array == 0)
        return finish(reg64(ctx, 30));
    uint32_t slots = g.ld32(array + 8u);
    g.st32(array, 1u);
    const int32_t count = static_cast<int32_t>(g.ld32(sp));
    setReg(ctx, 22, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < count; ++i)
    {
        setReg(ctx, 4, g.ld32(sp + 4u));
        const uint32_t first = call(rdram, ctx, runtime, 0x1E3880u); // ReadTable(stream)
        setReg64(ctx, 21, reg64(ctx, 2));
        if (first == 0)
            return finish(0);
        setReg(ctx, 4, g.ld32(sp + 4u));
        const uint32_t second = call(rdram, ctx, runtime, 0x1E3880u);
        setReg64(ctx, 23, reg64(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 21));
        if (second == 0)
            return finish(0);
        setReg(ctx, 5, 1u);
        const uint32_t kind = call(rdram, ctx, runtime, 0x1E3B80u); // OffsetTableEntry8(first, 1)
        setReg64(ctx, 20, reg64(ctx, 2));
        uint32_t size = 0x10u;
        if (kind < 8u)
        {
            static constexpr uint32_t kCase[8] = {0x1EDB1Cu, 0x1EDB1Cu, 0x1EDB1Cu, 0x1EDB24u,
                                                  0x1EDB1Cu, 0x1EDB24u, 0x1EDB2Cu, 0x1EDB2Cu};
            static constexpr uint32_t kSize[8] = {0x2Cu, 0x2Cu, 0x2Cu, 0x38u, 0x2Cu, 0x38u, 0x18u, 0x18u};
            setReg(ctx, 3, 0x6A1EC0u + kind * 4u);
            setReg(ctx, 4, kCase[kind]); // the jump table's case address
            size = kSize[kind];
        }
        setReg(ctx, 17, size);
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
        const uint32_t allocator = call(rdram, ctx, runtime, 0x24CB50u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 4, size);
        const uint32_t entry = call(rdram, ctx, runtime, g.ld32(allocator)); // allocator->alloc(size, 0)
        setReg64(ctx, 16, reg64(ctx, 2));
        setReg(ctx, 6, size);
        setReg(ctx, 5, 0u);
        setReg64(ctx, 4, reg64(ctx, 16));
        call(rdram, ctx, runtime, 0x3124F4u); // memset(entry, 0, size)
        g.st32(entry + 4u, first);
        g.st32(entry + 8u, second);
        g.st32(entry + 0u, kind);
        g.st32(slots, entry);
        slots += 4u;
        setReg(ctx, 19, slots);
    }
    // set each entry up by its kind
    slots = g.ld32(array + 8u);
    setReg(ctx, 19, slots);
    for (int32_t i = 0; i < count; ++i, slots += 4u)
    {
        static constexpr uint32_t kSetup[8] = {0x1EC668u, 0x1EB6C0u, 0x1EB808u, 0x1EB9C8u,
                                               0x1EC6B8u, 0x1EA3B0u, 0x1EBB00u, 0x1EBB00u};
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 5, entry);
        const uint32_t kind = g.ld32(entry);
        setReg(ctx, 3, kind);
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
        setReg(ctx, 19, slots + 4u);
        if (kind >= 8u)
            continue;
        setReg(ctx, 2, 0x6A1EE0u);
        setReg(ctx, 3, 0x6A1EE0u + kind * 4u);
        setReg(ctx, 4, entry);
        call(rdram, ctx, runtime, kSetup[kind]);
    }
    slots = g.ld32(array + 8u);
    for (int32_t i = 0; i < count; ++i, slots += 4u)
    {
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 16, entry);
        setReg(ctx, 4, static_cast<uint32_t>(i));
        setReg(ctx, 19, slots + 4u);
        if (g.ld32(entry) < 4u)
        {
            setReg(ctx, 5, array);
            g.st32(entry + 0x28u, call(rdram, ctx, runtime, 0x1EC4E8u)); // Run1EA090IfBelow4(i, array)
        }
        setReg(ctx, 18, static_cast<uint32_t>(i + 1));
    }
    slots = g.ld32(array + 8u);
    setReg(ctx, 19, slots);
    for (int32_t left = count; left > 0;)
    {
        const uint32_t entry = g.ld32(slots);
        setReg(ctx, 16, entry);
        --left;
        setReg(ctx, 18, static_cast<uint32_t>(left));
        slots += 4u;
        setReg(ctx, 19, slots);
        setReg(ctx, 4, g.ld32(entry + 4u));
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(entry + 4u, 0u);
        setReg(ctx, 4, g.ld32(entry + 8u));
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(entry + 8u, 0u);
    }
    finish(reg64(ctx, 30));
}
} // namespace fn_001eda48

// ===== 0x1EDCE8 RegisterMovieRpc (was 001edce8_RegisterMovieRpc.cpp) =====
// 0x1EDCE8 RegisterMovieRpc(): makes sure two handlers are registered. Handler 0xA07 (id in the word at 0x33E7BC):
// 0x255F90(0xA07) finds it; when it is missing it is made with 0x255E78(12, 0xA07, 0x1EDDD0, 0x1EDE08, 0x1EDE50)
// (failure: return 0) and must then be the one 0x255F08(0xA07, 0x1EDE80, 0x1EDEE8, 0x1EDF28) gives (else return 0).
// Handler 0xA0A (id in the word at 0x33E7C0): 0x2257D8(0xA0A), or when missing 0x225798(4, 0xA0A, 0x1EE030,
// 0x1EE0A0). Returns 1 when both are there (the last as id >= 0). 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"
namespace fn_001edce8 {
PS2X_DECOMP(0x1EDCE8, RegisterMovieRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 16, 0x340000u);
    const auto done = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], s0, 16);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, 0x255F90u, {0xA07u});
    g.st32(0x33E7BCu, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x255E78u, {0xCu, 0xA07u, 0x1EDDD0u, 0x1EDE08u, 0x1EDE50u});
        g.st32(0x33E7BCu, reg(ctx, 2));
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            setReg(ctx, 4, 0xA0Au);
            return done(0);
        }
        call(rdram, ctx, runtime, 0x255F08u, {0xA07u, 0x1EDE80u, 0x1EDEE8u, 0x1EDF28u});
        const uint32_t id = g.ld32(0x33E7BCu);
        setReg(ctx, 3, id);
        setReg(ctx, 4, 0xA0Au);
        if (reg64(ctx, 2) != sext(id))
            return done(0);
    }
    call(rdram, ctx, runtime, 0x2257D8u, {0xA0Au});
    g.st32(0x33E7C0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
        return done(1);
    call(rdram, ctx, runtime, 0x225798u, {4u, 0xA0Au, 0x1EE030u, 0x1EE0A0u});
    const int64_t id = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(0x33E7C0u, reg(ctx, 2));
    setReg64(ctx, 3, ~0ull);
    done(id > -1 ? 1 : 0);
}
} // namespace fn_001edce8

// ===== 0x1EDDD0 InitSlot33E7BC (was 001eddd0_InitSlot33E7BC.cpp) =====
// 0x1EDDD0 InitSlot33E7BC(obj): with offset = the word at 0x33E7BC (read again before each store): obj+offset = -1,
// obj+offset+4 = 0, obj+offset+8 = 0. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001eddd0 {
PS2X_DECOMP(0x1EDDD0, InitSlot33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + g.ld32(0x33E7BCu), 0xFFFFFFFFu);
    g.st32(obj + g.ld32(0x33E7BCu) + 4u, 0);
    g.st32(obj + g.ld32(0x33E7BCu) + 8u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001eddd0

// ===== 0x1EDE08 Call1EC1D0OnSlot33E7BC (was 001ede08_Call1EC1D0OnSlot33E7BC.cpp) =====
// 0x1EDE08 Call1EC1D0OnSlot33E7BC(obj): if the word at obj + (offset at 0x33E7BC) + 4 is set, 0x1EC1D0(it). Returns
// obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001ede08 {
PS2X_DECOMP(0x1EDE08, Call1EC1D0OnSlot33E7BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t item = g.ld32(static_cast<uint32_t>(obj) + g.ld32(0x33E7BCu) + 4u);
    setReg(ctx, 4, item);
    if (item != 0)
    {
        setReg64(ctx, 2, obj);
        call(rdram, ctx, runtime, 0x1EC1D0u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ede08

// ===== 0x1EDE50 CopySlot33E7BC (was 001ede50_CopySlot33E7BC.cpp) =====
// 0x1EDE50 CopySlot33E7BC(dst, src): with offset = the word at 0x33E7BC: the word at dst + offset = the word at
// src + offset, then (offset read again) the word at dst + offset + 4 = 0. Returns dst (whole register).
#include "ps2x_decomp.h"
namespace fn_001ede50 {
PS2X_DECOMP(0x1EDE50, CopySlot33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t offset = g.ld32(0x33E7BCu);
    g.st32(dst + offset, g.ld32(src + offset));
    g.st32(dst + g.ld32(0x33E7BCu) + 4u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001ede50

// ===== 0x1EDE80 ReadWordToSlot33E7BC (was 001ede80_ReadWordToSlot33E7BC.cpp) =====
// 0x1EDE80 ReadWordToSlot33E7BC(stream, ?, obj): 0x249EF8(stream, obj + (offset at 0x33E7BC), 4) (reads 4 bytes); if
// that returned 0 returns 0; else if the word at 0x33E7C8 is 0 it becomes the word at obj+0x48, and returns stream
// (whole register).
#include "ps2x_decomp.h"
namespace fn_001ede80 {
PS2X_DECOMP(0x1EDE80, ReadWordToSlot33E7BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    setReg(ctx, 5, obj + g.ld32(0x33E7BCu));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg(ctx, 3, 0x340000u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(0x33E7C8u) == 0)
        g.st32(0x33E7C8u, g.ld32(obj + 0x48u));
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001ede80

// ===== 0x1EDEE8 Read4ToSlot33E7BC (was 001edee8_Read4ToSlot33E7BC.cpp) =====
// 0x1EDEE8 Read4ToSlot33E7BC(stream, ?, obj): 0x249E08(stream, obj + (offset at 0x33E7BC), 4) (reads 4 bytes);
// returns stream (whole register), or 0 when the read returned 0 (whole register).
#include "ps2x_decomp.h"
namespace fn_001edee8 {
PS2X_DECOMP(0x1EDEE8, Read4ToSlot33E7BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    setReg(ctx, 5, arg(ctx, 2) + g.ld32(0x33E7BCu));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0u : stream);
    retVoid(ctx);
}
} // namespace fn_001edee8

// ===== 0x1EDF28 Return4_1EDF28 (was 001edf28_Return4_1EDF28.cpp) =====
// 0x1EDF28 Return4_1EDF28(): returns 4.
#include "ps2x_decomp.h"
namespace fn_001edf28 {
PS2X_DECOMP(0x1EDF28, Return4_1EDF28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 4u);
}
} // namespace fn_001edf28

// ===== 0x1EDF40 IncWord0ReturnA0 (was 001edf40_IncWord0ReturnA0.cpp) =====
// 0x1EDF40 IncWord0ReturnA0(obj): obj+0 += 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_001edf40 {
PS2X_DECOMP(0x1EDF40, IncWord0ReturnA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj) + 1u;
    setReg(ctx, 3, n);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(obj, n);
    retVoid(ctx);
}
} // namespace fn_001edf40

// ===== 0x1EDF58 ReleaseRefOrFree1EC150 (was 001edf58_ReleaseRefOrFree1EC150.cpp) =====
// 0x1EDF58 ReleaseRefOrFree1EC150(obj): if the count at obj+0 is < 2, 0x1EC150(obj, ...); else count -= 1. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001edf58 {
PS2X_DECOMP(0x1EDF58, ReleaseRefOrFree1EC150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(obj));
    if (count < 2)
    {
        setReg(ctx, 3, static_cast<uint32_t>(count));
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x1EC150u);
    }
    else
        g.st32(obj, static_cast<uint32_t>(count - 1));
    ret(ctx, 1);
}
} // namespace fn_001edf58

// ===== 0x1EDF98 Addr6A1EB0 (was 001edf98_Addr6A1EB0.cpp) =====
// 0x1EDF98 Addr6A1EB0(): returns the address 0x6A1EB0 (a global).
#include "ps2x_decomp.h"
namespace fn_001edf98 {
PS2X_DECOMP(0x1EDF98, Addr6A1EB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1EB0u);
}
} // namespace fn_001edf98

// ===== 0x1EDFA8 PairArraySize (was 001edfa8_PairArraySize.cpp) =====
// 0x1EDFA8 PairArraySize(arr): arr = {?, count +4, items +8}: 4 plus, for every item that is set, 0x1E3A70 of its
// word at +4 and of its word at +8 (sizes of the two parts). Returns the total.
#include "ps2x_decomp.h"
namespace fn_001edfa8 {
PS2X_DECOMP(0x1EDFA8, PairArraySize, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0);
    uint32_t total = 4;
    const uint32_t count = g.ld32(arr + 4u);
    setReg(ctx, 2, count);
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t item = g.ld32(arr + 8u);
        for (uint32_t left = count; left != 0; --left, item += 4u)
        {
            const uint32_t pair = g.ld32(item);
            if (pair == 0)
                continue;
            call(rdram, ctx, runtime, 0x1E3A70u, {g.ld32(pair + 4u)});
            total += reg(ctx, 2);
            setReg(ctx, 4, g.ld32(pair + 8u));
            call(rdram, ctx, runtime, 0x1E3A70u);
            total += reg(ctx, 2);
        }
    }
    ret(ctx, total);
}
} // namespace fn_001edfa8

// ===== 0x1EE028 ReturnA0_1EE028 (was 001ee028_ReturnA0_1EE028.cpp) =====
// 0x1EE028 ReturnA0_1EE028(a0): returns a0 (the whole register).
#include "ps2x_decomp.h"
namespace fn_001ee028 {
PS2X_DECOMP(0x1EE028, ReturnA0_1EE028, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001ee028

// ===== 0x1EE030 Start33E7D0Timer (was 001ee030_Start33E7D0Timer.cpp) =====
// 0x1EE030 Start33E7D0Timer(obj): r = 0x2EE808(0x33E7D0); the word at 0x730FC8 + (offset at 0x33E7C0) = r; then
// 0x24A378(word at 0x33E7E0, 0x3C, word at 0x33E7D4, that address) and the word at (word at 0x33E7E0)+4 = 0. Returns
// obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001ee030 {
PS2X_DECOMP(0x1EE030, Start33E7D0Timer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t r = call(rdram, ctx, runtime, 0x2EE808u, {0x33E7D0u});
    const uint32_t slot = g.ld32(0x33E7C0u) + 0x730FC8u;
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 4, g.ld32(0x33E7E0u));
    setReg(ctx, 5, 0x3C);
    setReg(ctx, 7, slot);
    setReg(ctx, 6, g.ld32(0x33E7D4u));
    g.st32(slot, r);
    call(rdram, ctx, runtime, 0x24A378u);
    g.st32(g.ld32(0x33E7E0u) + 4u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ee030

// ===== 0x1EE0A0 Call2EE858With33E7D0 (was 001ee0a0_Call2EE858With33E7D0.cpp) =====
// 0x1EE0A0 Call2EE858With33E7D0(obj): 0x2EE858(0x33E7D0); returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001ee0a0 {
PS2X_DECOMP(0x1EE0A0, Call2EE858With33E7D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2EE858u, {0x33E7D0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001ee0a0

// ===== 0x1EE0D0 GetSlotAt33E7C0 (was 001ee0d0_GetSlotAt33E7C0.cpp) =====
// 0x1EE0D0 GetSlotAt33E7C0(): the word of the slot block at 0x730FC8 at the offset held at 0x33E7C0.
#include "ps2x_decomp.h"
namespace fn_001ee0d0 {
PS2X_DECOMP(0x1EE0D0, GetSlotAt33E7C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FC8u + g.ld32(0x33E7C0u)));
}
} // namespace fn_001ee0d0

// ===== 0x1EE0F0 DrawBillboards (was 001ee0f0_DrawBillboards.cpp) =====
// 0x1EE0F0 DrawBillboards(state): draws an emitter's particles as camera-facing textured quads.
// emitter = state+0, frame set = (state+4)+8[state+0xC] (+0x14 local flag, +0x1C columns, +0x20 / +0x24 tile
// v / u size, +0x28 tiles, +0x2C frames, +0x34 frame table). Camera = (device [0x730FC8])+4: its right / up rows
// (+0x10 / +0x20) as they are, or, with the local flag, turned by 0x24EC28 into the state+0x24 matrix (nothing is
// drawn and 0 returned when that matrix's +0x50 is 0; v0 = 0x1EC080(state) then). Per particle (emitter+0x14, next
// +0x3C, emitter+8 of them): frame = table[(int)+0x24] (the last when out of range), skipped when its alpha byte
// +3 < 8; cell = (int)(frame+0x10 + p+0x28) % tiles, u = (cell % columns) * tile u, v = (cell / columns) * tile v;
// half sizes p+0xC * frame+8 / +0xC rotated by p+0x2C + frame+4 degrees (sine table 0x339E30) give four corners
// p + right * a + up * b, 0x24-byte vertices at sp+0x20 (xyz, colour bytes = the frame's, uv at +0x1C).
// Then texture 0x1EC0B8(state) (+0 -> +0 handle), states 0xC = 1, 1 = texture, 0x14 = 1, 9 = 2, blend from the
// table at 0x33E818 [0x1E0450(texture) when below 3] (else states 0xA = 5, 0xB = 2), 0x247FA8(vertices, 4n,
// local, 0x19) and, when it succeeds, quad indices at sp+0x2440, 0x2480A8(3, them, 6n) and 0x248058(); a blend
// that returned non-zero is undone with 0x2312A8(2, 0x44). 0x27F0-byte frame: ra at +0x2750, fp +0x2760,
// s7..s0 at +0x2770..+0x27E0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001ee0f0 {
PS2X_DECOMP(0x1EE0F0, DrawBillboards, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x730FD8u, kSin = 0x339E30u;
    const uint32_t state = arg(ctx, 0);
    Frame f(ctx, 0x27F0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x27E0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x27E8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x2760u), fpSave[0]);
    g.st64(f.at(0x2768u), fpSave[1]);
    g.st64(f.at(0x2750u), reg64(ctx, 31));
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, g.ldu64(f.at(0x2750u)));
        retVoid(ctx);
    };
    const uint32_t anims = g.ld32(g.ld32(state + 4u) + 8u);
    const uint32_t emitter = g.ld32(state);
    const uint32_t set = g.ld32((g.ld32(state + 0xCu) << 2) + anims);
    const uint32_t cam = g.ld32(g.ld32(0x730FC8u) + 4u);
    setReg64(ctx, 19, state);
    uint32_t local = 0;
    if (g.ld32(set + 0x14u) != 0)
    {
        call(rdram, ctx, runtime, 0x1EC080u, {state, 0x730000u});
        local = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t m = g.ld32(state + 0x24u);
        if (g.ld32(m + 0x50u) == 0)
        {
            setReg(ctx, 2, 0);
            setReg(ctx, 6, m + 0x10u);
            finish();
            return;
        }
        call(rdram, ctx, runtime, 0x24EC28u, {sp, cam + 0x10u, m + 0x10u});
        call(rdram, ctx, runtime, 0x24EC28u, {f.at(0x10u), cam + 0x20u, g.ld32(state + 0x24u) + 0x10u});
    }
    else
    {
        setReg64(ctx, 2, g.ldu64(cam + 0x10u));
        g.st64(sp, g.ldu64(cam + 0x10u));
        g.st32(sp + 8u, g.ld32(cam + 0x18u));
        g.st64(f.at(0x10u), g.ldu64(cam + 0x20u));
        g.st32(f.at(0x18u), g.ld32(cam + 0x28u));
    }
    const int32_t count = static_cast<int32_t>(g.ld32(emitter + 8u));
    uint32_t p = g.ld32(emitter + 0x14u);
    const int32_t columns = static_cast<int32_t>(g.ld32(set + 0x1Cu)), tiles = static_cast<int32_t>(g.ld32(set + 0x28u));
    const float tileV = g.ldf(set + 0x20u), tileU = g.ldf(set + 0x24u);
    ctx->f[15] = tileU;
    int32_t quads = 0;
    uint32_t vtx = f.at(0x20u);
    if (count > 0)
    {
        const float rad = fbits(0x3C8E8A72u), toIndex = fbits(0x4222F983u);
        const uint32_t pos = f.at(0x2420u), colour = f.at(0x2430u), tmp = f.at(0x2740u);
        for (int32_t left = count; left != 0; --left, p = g.ld32(p + 0x3Cu))
        {
            ctx->f[0] = g.ldf(p + 0x24u);
            int32_t index = cvtws(ctx->f[0]);
            const int32_t frames = static_cast<int32_t>(g.ld32(set + 0x2Cu));
            if (index < 0 || frames - 1 < index)
                index = frames - 1;
            const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(set + 0x34u));
            for (uint32_t b = 0; b < 4u; ++b)
                g.st8(colour + b, g.ld8(frame + b));
            if (g.ld8(colour + 3u) < 8u)
            {
                setReg(ctx, 2, 1);
                continue;
            }
            ++quads;
            const int32_t tile = cvtws(add_s(g.ldf(frame + 0x10u), g.ldf(p + 0x28u)));
            const float angle = add_s(g.ldf(p + 0x2Cu), mul_s(g.ldf(frame + 4u), rad));
            const float w = mul_s(g.ldf(p + 0xCu), g.ldf(frame + 8u));
            const float h = mul_s(g.ldf(p + 0xCu), g.ldf(frame + 0xCu));
            const int32_t a = cvtws(mul_s(abs_s(angle), toIndex));
            const float sn = g.ldf(kSin + (static_cast<uint32_t>(a) & 0xFFu) * 4u);
            const float cs = g.ldf(kSin + (static_cast<uint32_t>(a + 0xC0) & 0xFFu) * 4u);
            const float sh = mul_s(sn, h), cw = mul_s(cs, w), sw = mul_s(sn, w), ch = mul_s(cs, h);
            const float k11 = sub_s(cw, sh), k8 = add_s(cw, sh), k10 = add_s(sw, ch), k7 = sub_s(sw, ch);
            const int32_t cell = tile % tiles;
            const float u0 = mul_s(cvtsw(cell % columns), tileU), v0 = mul_s(cvtsw(cell / columns), tileV);
            const float u1 = add_s(u0, tileU), v1 = add_s(v0, tileV);
            const auto corner = [&](float ka, float kb, float u, float v) {
                g.st64(pos, g.ldu64(p));
                g.st32(pos + 8u, g.ld32(p + 8u));
                for (uint32_t c = 0; c < 3u; ++c)
                {
                    const float x = add_s(add_s(g.ldf(pos + 4u * c), mul_s(g.ldf(sp + 4u * c), ka)),
                                          mul_s(g.ldf(f.at(0x10u) + 4u * c), kb));
                    g.stf(pos + 4u * c, x);
                    g.stf(tmp + 4u * c, x);
                }
                g.st64(vtx, g.ldu64(tmp));
                g.st32(vtx + 8u, g.ld32(tmp + 8u));
                g.stf(vtx + 0x1Cu, u);
                g.stf(vtx + 0x20u, v);
                for (uint32_t b = 0; b < 4u; ++b)
                    g.st8(vtx + 0xCu + b, g.ld8(colour + b));
                vtx += 0x24u;
            };
            corner(neg_s(k10), neg_s(k11), u0, v0);
            corner(k7, k8, u1, v0);
            corner(k10, k11, u1, v1);
            corner(neg_s(k7), neg_s(k8), u0, v1);
            ctx->f[0] = mul_s(g.ldf(f.at(0x10u)), neg_s(k8));
            ctx->f[12] = u0;
            ctx->f[13] = u1;
            ctx->f[14] = v1;
            setReg(ctx, 2, g.ld8(colour + 2u));
        }
    }
    if (quads <= 0)
    {
        finish();
        return;
    }
    setReg(ctx, 5, vtx + 0xCu);
    setReg(ctx, 6, p);
    setReg(ctx, 7, static_cast<uint32_t>(columns));
    setReg(ctx, 8, static_cast<uint32_t>(tiles));
    setReg(ctx, 9, 0);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, kSin);
    call(rdram, ctx, runtime, 0x1EC0B8u, {state});
    const uint64_t texture64 = reg64(ctx, 2);
    const uint32_t texture = static_cast<uint32_t>(texture64);
    // the texture pointer can be anything here; read it as lw does, wrapping at the end of the 32 MB of RAM
    const auto lw = [&](uint32_t a) {
        if (PS2Runtime::isSpecialAddress(a))
            return g.ld32(a);
        uint32_t v = 0;
        for (uint32_t b = 0; b < 4u; ++b)
            v |= static_cast<uint32_t>(g.ld8((ps2xRamOff9711(a)) + b)) << (8u * b);
        return v;
    };
    uint32_t handle = 0;
    if (texture64 != 0 && lw(texture) != 0)
        handle = lw(lw(texture));
    const auto stateFn = [&](uint32_t which, uint32_t value) {
        const uint32_t fn = g.ld32(kTable + 0x10u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {which, value});
    };
    setReg64(ctx, 16, texture64);
    setReg64(ctx, 17, kTable);
    stateFn(0xCu, 1u);
    stateFn(1u, handle);
    stateFn(0x14u, 1u);
    stateFn(9u, 2u);
    uint32_t undo = 0;
    if (texture64 != 0)
    {
        setReg64(ctx, 4, texture64);
        call(rdram, ctx, runtime, 0x1E0450u, {});
        uint32_t blend = static_cast<uint32_t>(reg64(ctx, 2));
        const bool known = blend < 3u;
        if (!known)
            blend = 0;
        setReg(ctx, 3, 0x33E818u);
        const uint32_t fn = g.ld32(0x33E818u + blend * 4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {known ? 1u : 0u});
        undo = static_cast<uint32_t>(reg64(ctx, 2));
    }
    else
    {
        stateFn(0xAu, 5u);
        stateFn(0xBu, 2u);
    }
    call(rdram, ctx, runtime, 0x247FA8u, {f.at(0x20u), static_cast<uint32_t>(quads) * 4u, local, 0x19u});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t idx = f.at(0x2440u), n = static_cast<uint32_t>(quads) * 6u;
        uint32_t base = 0, out = idx, done = 0;
        while (true)
        {
            g.st16(out + 2u, static_cast<uint16_t>(base + 1u));
            g.st16(out, static_cast<uint16_t>(base));
            done += 6u;
            g.st16(out + 0xAu, static_cast<uint16_t>(base));
            g.st16(out + 6u, static_cast<uint16_t>(base + 2u));
            g.st16(out + 8u, static_cast<uint16_t>(base + 3u));
            g.st16(out + 4u, static_cast<uint16_t>(base + 2u));
            base += 4u;
            out += 0xCu;
            if (!(static_cast<int32_t>(done) < static_cast<int32_t>(n)))
                break;
        }
        setReg(ctx, 7, out);
        setReg(ctx, 8, base);
        setReg(ctx, 9, done);
        call(rdram, ctx, runtime, 0x2480A8u, {3u, idx, n});
        call(rdram, ctx, runtime, 0x248058u, {});
    }
    else
        setReg(ctx, 2, 6u);
    if (undo != 0)
        call(rdram, ctx, runtime, 0x2312A8u, {2u, 0x44u});
    finish();
}
} // namespace fn_001ee0f0

// ===== 0x1EE828 SetModes730FE8_A5_B6 (was 001ee828_SetModes730FE8_A5_B6.cpp) =====
// 0x1EE828 SetModes730FE8_A5_B6(): through the function at 0x730FE8 (read again for each call): f(0xA, 5), f(0xB, 6).
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_001ee828 {
PS2X_DECOMP(0x1EE828, SetModes730FE8_A5_B6, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xAu, 5u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xBu, 6u});
    ret(ctx, 0);
}
} // namespace fn_001ee828

// ===== 0x1EE870 SetModes730FE8_A5_B2 (was 001ee870_SetModes730FE8_A5_B2.cpp) =====
// 0x1EE870 SetModes730FE8_A5_B2(): through the function at 0x730FE8 (read again for each call): f(0xA, 5), f(0xB, 2).
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_001ee870 {
PS2X_DECOMP(0x1EE870, SetModes730FE8_A5_B2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xAu, 5u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xBu, 2u});
    ret(ctx, 0);
}
} // namespace fn_001ee870

// ===== 0x1EE8B8 SetModes730FE8Then2312A8 (was 001ee8b8_SetModes730FE8Then2312A8.cpp) =====
// 0x1EE8B8 SetModes730FE8Then2312A8(): through the function at 0x730FE8 (read again for each call): f(0xA, 5),
// f(0xB, 2); then 0x2312A8(2, word at 0x33E80C). Returns 1.
#include "ps2x_decomp.h"
namespace fn_001ee8b8 {
PS2X_DECOMP(0x1EE8B8, SetModes730FE8Then2312A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xAu, 5u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0xBu, 2u});
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(0x33E80Cu)});
    ret(ctx, 1);
}
} // namespace fn_001ee8b8

// ===== 0x1EE910 DrawBillboardTree (was 001ee910_DrawBillboardTree.cpp) =====
// 0x1EE910 DrawBillboardTree(node): walks a binary tree of billboard nodes. For each node whose object (+0) has
// something to draw (its word +8 is set), 0x1EE0F0(node) draws it; then the child at +0x14 and the one at +0x10 are
// walked the same way (recursively). 0x20-byte frame: ra at +0, s0 at +0x10.
#include "ps2x_decomp.h"
namespace fn_001ee910 {
PS2X_DECOMP(0x1EE910, DrawBillboardTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 16, node64);
    if (node != 0)
    {
        const uint32_t obj = g.ld32(node);
        setReg(ctx, 2, obj);
        const uint32_t draws = g.ld32(obj + 8u);
        setReg(ctx, 3, draws);
        if (draws != 0)
            call(rdram, ctx, runtime, 0x1EE0F0u);
        const uint32_t right = g.ld32(node + 0x14u);
        setReg(ctx, 4, right);
        if (right != 0)
            call(rdram, ctx, runtime, 0x1EE910u);
        const uint32_t left = g.ld32(node + 0x10u);
        setReg(ctx, 4, left);
        if (left != 0)
        {
            std::memcpy(&ctx->r[16], s0, 16); // the original restores s0 before this last call
            call(rdram, ctx, runtime, 0x1EE910u);
        }
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_001ee910

// ===== 0x1EE978 FreeNodeTree_1EE978 (was 001ee978_FreeNodeTree_1EE978.cpp) =====
// 0x1EE978 FreeNodeTree_1EE978(node): t = the tree at node + *0x33E7BC + 4; when set: 0x1EE0F0(t) if t's type
// (+0) has +8 set, then 0x1EE910 on t's +0x14 and +0x10 subtrees.
#include "ps2x_decomp.h"
namespace fn_001ee978 {
PS2X_DECOMP(0x1EE978, FreeNodeTree_1EE978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t at = node + g.ld32(0x33E7BCu);
    setReg(ctx, 2, at);
    const uint32_t t = g.ld32(at + 4u);
    if (t == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(t));
    if (g.ld32(g.ld32(t) + 8u) != 0)
        call(rdram, ctx, runtime, 0x1EE0F0u, {t});
    if (const uint32_t l = g.ld32(t + 0x14u))
        call(rdram, ctx, runtime, 0x1EE910u, {l});
    if (const uint32_t r = g.ld32(t + 0x10u))
        call(rdram, ctx, runtime, 0x1EE910u, {r});
    retVoid(ctx);
}
} // namespace fn_001ee978

// ===== 0x1EE9F0 BuildDiscMesh (was 001ee9f0_BuildDiscMesh.cpp) =====
// 0x1EE9F0 BuildDiscMesh(): fills the static disc mesh: 25 vertices at 0x6FFD40 (x, y, z floats; the centre at 0,
// then three rings of 8 at radius (ring + 1) / 3, x = sin, y = cos of 2π k / 8 via 0x26C590 / 0x26C3A0, z = 0),
// their uv at 0x6FFE70 (u = 0x100, 0 on the outer ring; v = ring / 3 as a float; the centre 0x100, 0) and the
// triangle list at 0x6FFF38 (three halves each): the 8-triangle fan around the centre, then two triangles per
// segment between rings 1-2 and 2-3. The triangle count is kept at sp+0 (8: the ring triangles are not counted).
// v0 = 0, f0 = the last vertex's y. 0xF0-byte frame: count at +0, return address +0x10, fp +0x20, s7 +0x30,
// s6..s4 +0x40..+0x60, s3..s0 +0x70..+0xA0, f20..f26 at +0xB0..+0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001ee9f0 {
PS2X_DECOMP(0x1EE9F0, BuildDiscMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kVtx = 0x6FFD40u, kUv = 0x6FFE70u, kTri = 0x6FFF38u;
    Frame f(ctx, 0xF0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const uint32_t slotOff[8] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x20), s[16]);
    g.st64(f.at(0x28), s[17]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    for (int i = 0; i < 7; ++i)
        g.stf(f.at(0xB0u + 8u * i), ctx->f[20 + i]);

    g.st32(kVtx, 0u);
    g.st32(kUv, 0x100u);
    g.st32(f.at(0), 0u);
    g.st32(kVtx + 4u, 0u);
    g.st32(kVtx + 8u, 0u);
    g.st32(kUv + 4u, 0u);
    const float three = fbits(0x40400000u), eighth = fbits(0x3E000000u), pi = fbits(0x40490FDAu);
    const float one = fbits(0x3F800000u);
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 6, kUv);
    uint32_t vert = 1;
    for (int32_t ring = 0; ring < 3; ++ring)
    {
        const float fr = cvtsw(ring);
        const float radius = div_s(add_s(fr, one), three);
        setReg(ctx, 4, kUv);
        for (int32_t k = 0; k < 8; ++k, ++vert)
        {
            float angle = mul_s(mul_s(cvtsw(k), eighth), pi);
            angle = add_s(angle, angle);
            const uint32_t v = kVtx + vert * 0xCu, uv = kUv + vert * 8u;
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            g.stf(v, mul_s(ctx->f[0], radius));
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C3A0u);
            const float vcoord = div_s(fr, three);
            g.st32(v + 8u, 0u);
            const float y = mul_s(ctx->f[0], radius);
            ctx->f[0] = y;
            setReg(ctx, 4, 2u);
            g.stf(v + 4u, y);
            g.stf(uv + 4u, vcoord);
            g.st32(uv, ring == 2 ? 0u : 0x100u);
        }
    }

    // the fan around the centre
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t t = kTri + g.ld32(f.at(0)) * 6u;
        g.st16(t + 2u, static_cast<uint16_t>(((k + 1u) & 7u) + 1u));
        g.st16(t, 0u);
        g.st16(t + 4u, static_cast<uint16_t>((k & 7u) + 1u));
        g.st32(f.at(0), g.ld32(f.at(0)) + 1u);
    }
    // two triangles per segment between neighbouring rings (not added to the count)
    uint32_t off = g.ld32(f.at(0)) * 6u;
    uint32_t base = 1;
    for (int32_t ring = 1; ring < 3; ++ring, base += 8u)
    {
        uint32_t t = off + kTri;
        for (uint32_t k = 0; k < 8; ++k)
        {
            const uint32_t b = ((k + 1u) & 7u) + base, a = (k & 7u) + base;
            g.st16(t + 4u, static_cast<uint16_t>(b));
            g.st16(t, static_cast<uint16_t>(a));
            g.st16(t + 2u, static_cast<uint16_t>(b + 8u));
            off += 0xCu;
            t += 6u;
            g.st16(t + 2u, static_cast<uint16_t>(a + 8u));
            g.st16(t + 4u, static_cast<uint16_t>(b + 8u));
            g.st16(t, static_cast<uint16_t>(a));
            t += 6u;
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 7; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xB0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, 0u);
}
} // namespace fn_001ee9f0

// ===== 0x1EECF8 Construct_1EECF8 (was 001eecf8_Construct_1EECF8.cpp) =====
// 0x1EECF8 Construct_1EECF8(obj): 0x1EE9F0(obj); +0 = 0x2552E0(), +4 = 0x226248(), 0x255FC0(+0, +4); +8 = (+4)+0x10 is
// set to the identity rotation (no translation) and its flags +0xC |= 0x20003; 0x17B9D8(*0x33870C, +0,
// (*0x33870C)+0xC), 0x1DCE70(+0, obj); +0xC = 0, +0x10 = 5, +0x14 = 1. Returns obj.
#include "ps2x_decomp.h"
namespace fn_001eecf8 {
PS2X_DECOMP(0x1EECF8, Construct_1EECF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1EE9F0u, {obj});
    const uint32_t model = call(rdram, ctx, runtime, 0x2552E0u, {});
    g.st32(obj, model);
    const uint32_t frame = call(rdram, ctx, runtime, 0x226248u, {});
    g.st32(obj + 4u, frame);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj), frame});
    const uint32_t base = g.ld32(obj + 4u);
    g.st32(obj + 8u, base + 0x10u);
    g.stf(base + 0x10u + 0x14u, 1.0f);
    g.stf(base + 0x10u + 0x28u, 1.0f);
    g.stf(base + 0x10u, 1.0f);
    uint32_t mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x4u, 0x10u, 0x8u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x18u, 0x24u, 0x20u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    for (uint32_t off : {0x30u, 0x38u, 0x34u})
        g.stf(mtx + off, 0.0f);
    mtx = g.ld32(obj + 8u);
    g.st32(mtx + 0xCu, g.ld32(mtx + 0xCu) | 0x20003u);
    const uint32_t view = g.ld32(0x33870Cu);
    call(rdram, ctx, runtime, 0x17B9D8u, {view, g.ld32(obj), g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x1DCE70u, {g.ld32(obj), obj});
    ctx->f[0] = 5.0f;
    g.stf(obj + 0xCu, 0.0f);
    g.stf(obj + 0x14u, 1.0f);
    g.stf(obj + 0x10u, 5.0f);
    ret(ctx, obj);
}
} // namespace fn_001eecf8

// ===== 0x1EEDF0 DrawLensFlare (was 001eedf0_DrawLensFlare.cpp) =====
// 0x1EEDF0 DrawLensFlare(obj): draws a 25-vertex glow fan around obj while 0x1D7550(obj) is set and obj+0xC < 1.
// Device = [0x730FC8], render function table 0x730FD8 (+0x10 set state). States 0xA = 5, 0xB = 6. Matrix = the
// camera's (device+4)+0x10 rows, position replaced by (obj+8)+0x30, the three axes scaled by obj+0xC * obj+0x10;
// the 25 points at 0x6FFD40 go through it (0x24EBE8) into sp+0x390 and then through the device+0x20 matrix into
// sp+0x4C0. Per vertex (0x24 bytes at sp): xyz = the first transform, rgb = byte 0x33E830, a = (entry+0 *
// alpha) >> 8 with alpha = (int)(0x33E828 * fade), fade = 1 - (obj+0xC - 0.75) * 4 past 0.75; u / v = the centre's
// screen spot (both from its x, w / 1024 and h / 512) moved towards the vertex by 0x33E82C * entry+4, kept within
// 0.01 .. (size - 1) / 1024 / 512 (entries: 8 bytes at 0x6FFE70). Then texture 0x23AAD0, states 0xC = 1,
// 1 = texture, 0x14 = 1, 9 = 2; 0x247FA8(vertices, 25, 0, 25) and, when it returns non-zero, 0x2480A8(3,
// 0x6FFF38, 0x78) and 0x248058(). 0x740-byte frame: ra at +0x6C0, s3..s0 at +0x6D0..+0x700, f20..f24 +0x710..+0x730.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001eedf0 {
PS2X_DECOMP(0x1EEDF0, DrawLensFlare, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kDevice = 0x730FC8u, kTable = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x740);
    const uint32_t sp = f.at(0);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x700u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x708u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x6C0u), reg64(ctx, 31));
    for (int i = 0; i < 5; ++i)
        g.stf(f.at(0x710u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, obj);
    call(rdram, ctx, runtime, 0x1D7550u, {obj});
    const float one = fbits(0x3F800000u);
    if (reg64(ctx, 2) != 0)
        ctx->f[0] = g.ldf(obj + 0xCu);
    if (reg64(ctx, 2) != 0 && !le_s(one, ctx->f[0]))
    {
        const auto state = [&](uint32_t which, uint32_t value) {
            const uint32_t fn = g.ld32(kTable + 0x10u);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {which, value});
        };
        const uint32_t screen = g.ld32(g.ld32(kDevice) + 0x60u);
        const float h = cvtsw(static_cast<int32_t>(g.ld32(screen + 0x10u)));
        const float w = cvtsw(static_cast<int32_t>(g.ld32(screen + 0xCu)));
        const float k512 = fbits(0x3B000000u), k1024 = fbits(0x3A800000u);
        const float vScale = mul_s(h, k512), uScale = mul_s(w, k1024);
        const float uMax = mul_s(sub_s(w, one), k1024), vMax = mul_s(sub_s(h, one), k512);
        state(0xAu, 5u);
        state(0xBu, 6u);
        const uint32_t dev = g.ld32(kDevice);
        const uint32_t cam = g.ld32(dev + 4u), pos = g.ld32(obj + 8u);
        const float scale = mul_s(g.ldf(obj + 0xCu), g.ldf(obj + 0x10u));
        for (uint32_t o = 0; o < 0x40u; o += 8u)
            g.st64(f.at(0x5F0u + o), g.ldu64(cam + 0x10u + o));
        g.st64(f.at(0x620u), g.ldu64(pos + 0x30u));
        const uint32_t posZ = g.ld32(pos + 0x38u);
        g.st32(f.at(0x628u), posZ);
        for (uint32_t o = 0; o < 0x40u; o += 8u)
            g.st64(f.at(0x670u + o), g.ldu64(dev + 0x20u + o));
        for (uint32_t row : {0x610u, 0x600u, 0x5F0u})
            for (uint32_t c = 0; c < 3; ++c)
                g.stf(f.at(row + 4u * c), mul_s(g.ldf(f.at(row + 4u * c)), scale));
        const uint32_t world = f.at(0x390u), view = f.at(0x4C0u);
        setReg64(ctx, 8, g.ldu64(dev + 0x50u));
        setReg64(ctx, 10, g.ldu64(dev + 0x58u));
        setReg(ctx, 11, posZ);
        call(rdram, ctx, runtime, 0x24EBE8u, {world, 0x6FFD40u, 0x19u, f.at(0x5F0u)});
        call(rdram, ctx, runtime, 0x24EBE8u, {view, world, 0x19u, dev + 0x20u});

        const float inv = div_s(one, g.ldf(view + 8u));
        const float cx = mul_s(g.ldf(view), inv);
        const float fade0 = g.ldf(obj + 0xCu);
        const float three4 = fbits(0x3F400000u);
        const float cv = mul_s(cx, vScale), cu = mul_s(cx, uScale);
        float fade = one;
        if (lt_s(three4, fade0))
            fade = sub_s(one, mul_s(sub_s(fade0, three4), fbits(0x40800000u)));
        const float minUv = fbits(0x3C23D70Au);
        const int32_t alpha = cvtws(mul_s(cvtsw(static_cast<int32_t>(g.ld32(0x33E828u))), fade));
        uint32_t entry = 0x6FFE70u;
        for (uint32_t k = 0; k < 25u; ++k, entry += 8u)
        {
            const uint32_t vtx = sp + k * 0x24u, a = world + k * 0xCu, b = view + k * 0xCu;
            g.stf(f.at(0x6B0u), g.ldf(a));
            g.stf(f.at(0x6B4u), g.ldf(a + 4u));
            g.stf(f.at(0x6B8u), g.ldf(a + 8u));
            g.st64(vtx, g.ldu64(f.at(0x6B0u)));
            g.st32(vtx + 8u, g.ld32(f.at(0x6B8u)));
            const float bx = mul_s(g.ldf(b), inv), by = mul_s(g.ldf(b + 4u), inv);
            const float pull = mul_s(g.ldf(0x33E82Cu), g.ldf(entry + 4u));
            const float pu = mul_s(bx, uScale), pv = mul_s(by, vScale);
            float u = add_s(pu, mul_s(sub_s(cu, pu), pull));
            float v = add_s(pv, mul_s(sub_s(cv, pv), pull));
            if (lt_s(u, minUv))
                u = minUv;
            if (lt_s(v, minUv))
                v = minUv;
            if (lt_s(uMax, u))
                u = uMax;
            if (lt_s(vMax, v))
                v = vMax;
            g.stf(vtx + 0x1Cu, u);
            g.stf(vtx + 0x20u, v);
            const uint8_t grey = g.ld8(0x33E830u);
            const int32_t weight = static_cast<int32_t>(g.ld32(entry));
            g.st8(vtx + 0xEu, grey);
            g.st8(vtx + 0xCu, grey);
            g.st8(vtx + 0xDu, grey);
            g.st8(vtx + 0xFu, static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(weight) * static_cast<uint32_t>(alpha)) >> 8));
        }
        setReg(ctx, 6, static_cast<uint32_t>(alpha));
        setReg(ctx, 7, 0xFFFFFFFFu);
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 9, 0x340000u);
        call(rdram, ctx, runtime, 0x23AAD0u, {sp + 0x390u, 0x6FFF38u});
        const uint32_t texture = static_cast<uint32_t>(reg64(ctx, 2));
        setReg64(ctx, 16, kTable);
        setReg64(ctx, 17, reg64(ctx, 2));
        state(0xCu, 1u);
        state(1u, texture);
        state(0x14u, 1u);
        state(9u, 2u);
        call(rdram, ctx, runtime, 0x247FA8u, {sp, 0x19u, 0u, 0x19u});
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x2480A8u, {3u, 0x6FFF38u, 0x78u});
            call(rdram, ctx, runtime, 0x248058u, {});
        }
        else
            setReg(ctx, 5, 0x700000u);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x6C0u)));
    for (int i = 0; i < 5; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x710u + 8u * i));
    retVoid(ctx);
}
} // namespace fn_001eedf0

// ===== 0x1EF2D8 DtorSlotOwner (was 001ef2d8_DtorSlotOwner.cpp) =====
// 0x1EF2D8 DtorSlotOwner(obj, flags): o = word at obj+0: 0x255FC0(o, 0), 0x1DCE70(o, 0), 0x226348(word at obj+4),
// 0x2554D0(o) (o read again for each); then if flags bit 0 is set, 0x2022E0(obj) (frees it).
#include "ps2x_decomp.h"
namespace fn_001ef2d8 {
PS2X_DECOMP(0x1EF2D8, DtorSlotOwner, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj), 0u});
    call(rdram, ctx, runtime, 0x1DCE70u, {g.ld32(obj), 0u});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj)});
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
} // namespace fn_001ef2d8

// ===== 0x1EF340 New18_1EECF8 (was 001ef340_New18_1EECF8.cpp) =====
// 0x1EF340 New18_1EECF8(): p = 0x2023C0(0x18, 2) (allocates 0x18 bytes), then returns 0x1EECF8(p) (the constructor).
#include "ps2x_decomp.h"
namespace fn_001ef340 {
PS2X_DECOMP(0x1EF340, New18_1EECF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2023C0u, {0x18u, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1EECF8u);
    retVoid(ctx);
}
} // namespace fn_001ef340

// ===== 0x1EF368 Advance0C_1EF368 (was 001ef368_Advance0C_1EF368.cpp) =====
// 0x1EF368 Advance0C_1EF368(obj, dt f12): float obj+0xC += dt * float obj+0x14; returns 1 while it is still below
// 1.0, 0 once it reaches 1.0.
// PS2RECOMP-QUIRK: float results round to nearest and the compare follows IEEE rules, as PS2Recomp's FPU macros do;
// the EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ef368 {
PS2X_DECOMP(0x1EF368, Advance0C_1EF368, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float rate = g.ldf(obj + 0x14u);
    const float step = FPU_MUL_S(ctx->f[12], rate);
    const float t = FPU_ADD_S(g.ldf(obj + 0xCu), step);
    const float one = asFloat(0x3F800000u);
    g.stf(obj + 0xCu, t);
    ctx->f[1] = rate;
    ctx->f[12] = step;
    ctx->f[2] = one;
    ctx->f[0] = t;
    ret(ctx, FPU_C_OLE_S(one, t) ? 0u : 1u);
}
} // namespace fn_001ef368

// ===== 0x1EF3A0 Call226760Field4 (was 001ef3a0_Call226760Field4.cpp) =====
// 0x1EF3A0 Call226760Field4(obj, x): 0x226760(word at obj+4, x, 0).
#include "ps2x_decomp.h"
namespace fn_001ef3a0 {
PS2X_DECOMP(0x1EF3A0, Call226760Field4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(arg(ctx, 0) + 4u), arg(ctx, 1), 0u});
    retVoid(ctx);
}
} // namespace fn_001ef3a0

// ===== 0x1EF3C0 SetFloat10_1EF3C0 (was 001ef3c0_SetFloat10_1EF3C0.cpp) =====
// 0x1EF3C0 SetFloat10_1EF3C0(obj, f12): the float at +0x10 of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_001ef3c0 {
PS2X_DECOMP(0x1EF3C0, SetFloat10_1EF3C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x10, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001ef3c0

// ===== 0x1EF3C8 SetFloat14_1EF3C8 (was 001ef3c8_SetFloat14_1EF3C8.cpp) =====
// 0x1EF3C8 SetFloat14_1EF3C8(obj, f12): the float at +0x14 of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_001ef3c8 {
PS2X_DECOMP(0x1EF3C8, SetFloat14_1EF3C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x14, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001ef3c8

// ===== 0x1EF3D0 StepWindow_1EF3D0 (was 001ef3d0_StepWindow_1EF3D0.cpp) =====
// 0x1EF3D0 StepWindow_1EF3D0(win, f12 = dt): unless windows are frozen (*0x33E850): a new window (+0x18 clear) is
// started (0x1EFE98) and marked; once ready (+0x4C, or 0x1D7550()) the open amount +0x1C moves by the speed +0x10 *
// dt, stopping at 1.0 (speed cleared; an open window, +0x48, plays the sound *0x6BF8C0 through 0x1FF460 unless it
// is already playing or empty, and is no longer open) or at 0.0 (both cleared). Without a pending close (+0x14) it
// draws (0x1EF500 with f12 = the amount), and a marked window gets 0x1EFF10(win) with the mark cleared.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ef3d0 {
PS2X_DECOMP(0x1EF3D0, StepWindow_1EF3D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x40);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    if (g.ld32(0x33E850u) != 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    if (g.ld32(win + 0x18u) == 0)
    {
        g.st32(win + 0x18u, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x1EFE98u, {});
    }
    bool ready = g.ld32(win + 0x4Cu) != 0;
    if (!ready)
        ready = call(rdram, ctx, runtime, 0x1D7550u, {}) != 0;
    if (ready)
    {
        const float amount = FPU_ADD_S(g.ldf(win + 0x1Cu), FPU_MUL_S(dt, g.ldf(win + 0x10u)));
        ctx->f[0] = amount;
        g.stf(win + 0x1Cu, amount);
        if (FPU_C_OLE_S(1.0f, amount))
        {
            const uint32_t open = g.ld32(win + 0x48u);
            g.stf(win + 0x1Cu, 1.0f);
            g.st32(win + 0x10u, 0);
            if (open != 0)
            {
                const uint32_t sound = g.ld32(0x6BF8C0u), playing = g.ld32(0x701A70u);
                setReg(ctx, 2, 0x6C0000u);
                setReg(ctx, 3, playing);
                setReg(ctx, 4, 0x700000u);
                setReg(ctx, 5, sound);
                if (sound != playing)
                {
                    setReg(ctx, 2, g.ld32(sound));
                    setReg(ctx, 4, f.at(0));
                }
                if (sound != playing && g.ld32(sound) != 0)
                {
                    g.st32(f.at(0), sound);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
                }
                g.st32(win + 0x48u, 0);
            }
        }
        else if (FPU_C_OLE_S(amount, 0.0f))
        {
            g.stf(win + 0x10u, 0.0f);
            g.stf(win + 0x1Cu, 0.0f);
        }
    }
    if (g.ld32(win + 0x14u) == 0)
    {
        ctx->f[12] = g.ldf(win + 0x1Cu);
        call(rdram, ctx, runtime, 0x1EF500u, {win});
    }
    const uint32_t marked = g.ld32(win + 0x18u);
    setReg(ctx, 2, marked);
    if (marked != 0)
    {
        g.st32(win + 0x18u, 0);
        call(rdram, ctx, runtime, 0x1EFF10u, {win});
    }
    retVoid(ctx);
}
} // namespace fn_001ef3d0

// ===== 0x1EF500 DrawFadeQuad (was 001ef500_DrawFadeQuad.cpp) =====
// 0x1EF500 DrawFadeQuad(rect, alpha in f12): draws a black quad over the screen through the render function table at
// 0x730FD8 (+0x10 set state, +0x20 draw). alpha is clamped to 0..1 and scaled to a byte (at least 1); the four
// 0x40-byte vertices on the stack (sp+0x10, +0x50, +0x90, +0xD0) take x / y / z from 0x33E840 / 44 / 48 (x + rect
// width +0x20, y + rect height +0x24 for the far corners, the sizes being ints), u / v from 0x33E838 / 3C (or
// width * 2^-9 / height / 448), w = 1 and colour (0, 0, 0, alpha) as floats. States 0x15, 6, 8 off, 9 = 2, 2 = 3,
// 0x14 = 1, 0xA = 1, 0xB = 5, 1 off; draw(4, vertices, 4); then 0x15, 6, 8 on, 0xA = 5, 0xB = 6. v0 is the last
// call's. 0x140-byte frame: colour bytes at +0, vertices +0x10..+0x10F, return address +0x110, s1 +0x120, s0 +0x130.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001ef500 {
PS2X_DECOMP(0x1EF500, DrawFadeQuad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x730FD8u;
    const uint32_t rect = arg(ctx, 0);
    Frame f(ctx, 0x140);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x130), s[0]);
    g.st64(f.at(0x138), s[1]);
    g.st64(f.at(0x120), s[2]);
    g.st64(f.at(0x128), s[3]);
    g.st64(f.at(0x110), reg64(ctx, 31));

    const float one = fbits(0x3F800000u);
    const float h = cvtsw(static_cast<int32_t>(g.ld32(rect + 0x24u)));
    const float w = cvtsw(static_cast<int32_t>(g.ld32(rect + 0x20u)));
    g.st8(f.at(2), 0);
    const float vScale = div_s(h, fbits(0x43E00000u));
    g.st8(f.at(1), 0);
    const float uScale = mul_s(w, fbits(0x3B000000u));
    g.st8(f.at(0), 0);
    float alpha = ctx->f[12];
    if (lt_s(alpha, 0.0f))
        alpha = 0.0f;
    if (lt_s(one, alpha))
        alpha = one;
    ctx->f[12] = alpha;
    const int32_t a = cvtws(mul_s(alpha, fbits(0x437F0000u)));
    g.st8(f.at(3), static_cast<uint8_t>(a));
    if ((a & 0xFF) == 0)
        g.st8(f.at(3), 1);

    const float x = g.ldf(0x33E840u), y = g.ldf(0x33E844u), z = g.ldf(0x33E848u);
    const float u = g.ldf(0x33E838u), v = g.ldf(0x33E83Cu);
    const auto colour = [&](uint32_t vtx)
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.stf(vtx + 0x20u + 4u * i, cvtsw(g.ld8(f.at(i))));
    };
    const uint32_t v0 = f.at(0x10), v1 = f.at(0x50), v2 = f.at(0x90), v3 = f.at(0xD0);
    g.stf(v0, x);
    g.stf(v0 + 4u, y);
    g.stf(v0 + 8u, z);
    g.stf(v0 + 0x18u, one);
    g.stf(v0 + 0x10u, u);
    g.stf(v0 + 0x14u, v);
    colour(v0);
    const float y2 = add_s(y, h);
    g.stf(v1, x);
    g.stf(v1 + 0x10u, u);
    g.stf(v1 + 8u, z);
    g.stf(v1 + 4u, y2);
    g.stf(v1 + 0x18u, one);
    g.stf(v1 + 0x14u, vScale);
    colour(v1);
    const float x2 = add_s(x, w);
    g.stf(v2, x2);
    g.stf(v2 + 4u, y);
    g.stf(v2 + 0x14u, v);
    g.stf(v2 + 8u, z);
    g.stf(v2 + 0x18u, one);
    g.stf(v2 + 0x10u, uScale);
    colour(v2);
    g.stf(v3, x2);
    g.stf(v3 + 4u, y2);
    g.stf(v3 + 8u, z);
    g.stf(v3 + 0x18u, one);
    g.stf(v3 + 0x10u, uScale);
    g.stf(v3 + 0x14u, vScale);
    colour(v3);

    setReg64(ctx, 16, kTable);
    setReg64(ctx, 17, v0);
    const auto state = [&](uint32_t which, uint32_t value)
    {
        const uint32_t fn = g.ld32(kTable + 0x10u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {which, value});
    };
    state(0x15u, 0u);
    state(6u, 0u);
    state(8u, 0u);
    state(9u, 2u);
    state(2u, 3u);
    state(0x14u, 1u);
    state(0xAu, 1u);
    state(0xBu, 5u);
    state(1u, 0u);
    const uint32_t draw = g.ld32(kTable + 0x20u);
    setReg(ctx, 2, draw);
    call(rdram, ctx, runtime, draw, {4u, v0, 4u});
    state(0x15u, 1u);
    state(6u, 1u);
    state(8u, 1u);
    state(0xAu, 5u);
    state(0xBu, 6u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x110)));
    retVoid(ctx);
}
} // namespace fn_001ef500

// ===== 0x1EF8A0 Create6B4120 (was 001ef8a0_Create6B4120.cpp) =====
// 0x1EF8A0 Create6B4120(): obj = 0x1EF948(0x2023C0(0x50, 2)) (allocates 0x50 bytes and builds the object), stored
// at 0x6B4120; then 0x1F0B88().
#include "ps2x_decomp.h"
namespace fn_001ef8a0 {
PS2X_DECOMP(0x1EF8A0, Create6B4120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2023C0u, {0x50u, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    const uint32_t obj = call(rdram, ctx, runtime, 0x1EF948u);
    g.st32(0x6B4120u, obj);
    call(rdram, ctx, runtime, 0x1F0B88u);
    retVoid(ctx);
}
} // namespace fn_001ef8a0

// ===== 0x1EF8E0 HasNonZero10_6B4120 (was 001ef8e0_HasNonZero10_6B4120.cpp) =====
// 0x1EF8E0 HasNonZero10_6B4120(): 0 when the word at 0x33E850 is set, when there is no object at 0x6B4120, or when
// (word at 0x33830C)+0xC is 0; otherwise 1 when the object's float +0x10 is not 0.0.
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ef8e0 {
PS2X_DECOMP(0x1EF8E0, HasNonZero10_6B4120, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33E850u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = g.ld32(0x6B4120u);
    if (obj == 0 || g.ld32(g.ld32(0x33830Cu) + 0xCu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float v = g.ldf(obj + 0x10u);
    ctx->f[1] = v;
    ctx->f[0] = 0.0f;
    ret(ctx, FPU_C_EQ_S(v, 0.0f) ? 0u : 1u);
}
} // namespace fn_001ef8e0

// ===== 0x1EF940 Nothing_1EF940 (was 001ef940_Nothing_1EF940.cpp) =====
// 0x1EF940 Nothing_1EF940(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001ef940 {
PS2X_DECOMP(0x1EF940, Nothing_1EF940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001ef940

// ===== 0x1EF948 Ctor6A1F70 (was 001ef948_Ctor6A1F70.cpp) =====
// 0x1EF948 Ctor6A1F70(obj): +0 = 1, +4 = 0x6A35D0, 0x1E4928(obj+8) (a member), then +4 = 0x6A1F70 (its table),
// +0x1C = 1.0f, +0x20 = 0x200, +0x24 = 0x1C0, +0x48 = +0x4C = 1, +0x10, +0x14, +0x18, +0x28, +0x2C, +0x30 = 0;
// 0x1FF260(obj, 0x6F8918, 0, halfword at 0x33E834); 0x1FE690(0x6BF8B8, 0x6A1F40, 0) and 0x1FE690(0x6BF8C0, 0x6A1F58,
// 0). Returns obj (whole register). 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"
namespace fn_001ef948 {
PS2X_DECOMP(0x1EF948, Ctor6A1F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg(ctx, 17, 1);
    g.st32(obj, 1);
    g.st32(obj + 4u, 0x6A35D0u);
    setReg(ctx, 2, 0x6A35D0u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 8u});
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x1Cu, 1.0f);
    g.st32(obj + 0x20u, 0x200u);
    g.st32(obj + 4u, 0x6A1F70u);
    g.st32(obj + 0x4Cu, 1);
    g.st32(obj + 0x24u, 0x1C0u);
    g.st32(obj + 0x48u, 1);
    for (const uint32_t off : {0x10u, 0x14u, 0x18u, 0x28u, 0x2Cu, 0x30u})
        g.st32(obj + off, 0);
    setReg(ctx, 1, 0x3F800000u);
    setReg(ctx, 2, 0x200u);
    setReg(ctx, 3, 0x340000u);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 0x6F8918u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, g.ld16(0x33E834u));
    call(rdram, ctx, runtime, 0x1FF260u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF8B8u, 0x6A1F40u, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF8C0u, 0x6A1F58u, 0u});
    std::memcpy(&ctx->r[16], s, 32);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001ef948

// ===== 0x1EFA28 Init6A1F70 (was 001efa28_Init6A1F70.cpp) =====
// 0x1EFA28 Init6A1F70(obj, owner): obj+4 = 0x6A1F70 (its table); 0x1FEC30(obj, 0x6F8918); 0x1FEB08(0x6BF8B8);
// 0x1FEB08(0x6BF8C0); 0x1E4930(obj+8, 0); then 0x1FF188(obj, owner).
#include "ps2x_decomp.h"
namespace fn_001efa28 {
PS2X_DECOMP(0x1EFA28, Init6A1F70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), owner = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A1F70u);
    g.st32(obj + 4u, 0x6A1F70u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u);
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF8B8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF8C0u});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 8u, 0u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_001efa28

// ===== 0x1EFAA8 StepWindowIfCurrent_1EFAA8 (was 001efaa8_StepWindowIfCurrent_1EFAA8.cpp) =====
// 0x1EFAA8 StepWindowIfCurrent_1EFAA8(win, ref): only when ref's handle (+0) is the current one (word 0x6F8918):
// unless the window is fully open (+0x1C at 1.0 or more) and its target (+0x10) is 0.0, calls 0x1EF3D0
// (StepWindow)(win, params+0xC) with the speed f12 = params+4 (params = ref+4), or 0.02 when there are no params
// (the game still reads +0xC of address 0 then). Returns what that gives, else ref's handle word.
// Starts past two dead instructions of the 0x1EFAA0 entry. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
#include <bit>
namespace fn_001efaa8 {
PS2X_DECOMP(0x1EFAA8, StepWindowIfCurrent_1EFAA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t win = arg(ctx, 0), ref = arg(ctx, 1);
    const uint32_t current = g.ld32(0x6F8918u);
    setReg(ctx, 3, current);
    const uint32_t handle = g.ld32(ref);
    setReg(ctx, 2, handle);
    setReg64(ctx, 31, g.ld64(sp));
    if (handle != current)
        return retVoid(ctx);
    const float open = g.ldf(win + 0x1Cu);
    ctx->f[1] = open;
    ctx->f[0] = 1.0f;
    if (!(open < 1.0f))
    {
        const float target = g.ldf(win + 0x10u);
        ctx->f[1] = target;
        ctx->f[0] = 0.0f;
        if (target == 0.0f)
            return retVoid(ctx);
    }
    const uint32_t params = g.ld32(ref + 4u);
    setReg(ctx, 2, params);
    ctx->f[12] = params != 0 ? g.ldf(params + 4u) : std::bit_cast<float>(0x3CA3D70Au); // 0.02
    setReg(ctx, 5, g.ld32(params + 0xCu));
    call(rdram, ctx, runtime, 0x1EF3D0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_001efaa8

// ===== 0x1EFB30 AddClamp01_1C (was 001efb30_AddClamp01_1C.cpp) =====
// 0x1EFB30 AddClamp01_1C(obj): float +0x1C += +0x10 * 10, clamped to 0..1 (>= 1 -> 1, <= 0 -> 0); then +0x10 = 0 and
// word +0x4C = 1. Returns 1; f0 is left as +0x1C before the clamp to 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001efb30 {
PS2X_DECOMP(0x1EFB30, AddClamp01_1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float speed = g.ldf(obj + 0x10u);
    const float v = FPU_ADD_S(g.ldf(obj + 0x1Cu), FPU_MUL_S(speed, 10.0f));
    g.stf(obj + 0x1Cu, v);
    if (FPU_C_OLE_S(1.0f, v))
        g.stf(obj + 0x1Cu, 1.0f);
    const float w = g.ldf(obj + 0x1Cu);
    if (FPU_C_OLE_S(w, 0.0f))
        g.stf(obj + 0x1Cu, 0.0f);
    g.stf(obj + 0x10u, 0.0f);
    g.st32(obj + 0x4Cu, 1);
    ctx->f[0] = w;
    ret(ctx, 1);
}
} // namespace fn_001efb30

// ===== 0x1EFB90 ResetSend6BF8C0 (was 001efb90_ResetSend6BF8C0.cpp) =====
// 0x1EFB90 ResetSend6BF8C0(obj): if obj+0x48 is set: when the object at 0x6BF8C0 is not the one at 0x701A70 and its
// first word is set, 0x1FF460(&{it, 0}, it) with the record on the stack (0x30-byte frame: return address at +0x10,
// s0 at +0x20); obj+0x48 = 0. Then obj+0x4C = 1, the float at obj+0x1C = 1.0, obj+0x10 = 0. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001efb90 {
PS2X_DECOMP(0x1EFB90, ResetSend6BF8C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t pending = g.ld32(obj + 0x48u);
    setReg(ctx, 2, pending);
    if (pending != 0)
    {
        const uint32_t target = g.ld32(0x6BF8C0u);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 5, target);
        setReg(ctx, 3, none);
        setReg(ctx, 4, 0x700000u);
        if (target != none)
        {
            const uint32_t first = g.ld32(target);
            setReg(ctx, 2, first);
            setReg(ctx, 4, f.at(0));
            if (first != 0)
            {
                g.st32(f.at(0), target);
                g.st32(f.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u);
            }
        }
        g.st32(obj + 0x48u, 0);
    }
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    g.st32(obj + 0x4Cu, 1);
    g.st32(obj + 0x1Cu, 0x3F800000u);
    g.st32(obj + 0x10u, 0);
    ret(ctx, 1);
}
} // namespace fn_001efb90

// ===== 0x1EFC08 ResetState1C (was 001efc08_ResetState1C.cpp) =====
// 0x1EFC08 ResetState1C(obj): +0x1C = 0, +0x4C = 1, +0x10 = 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_001efc08 {
PS2X_DECOMP(0x1EFC08, ResetState1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x4C, 1);
    g.st32(obj + 0x10, 0);
    ret(ctx, 1);
}
} // namespace fn_001efc08

// ===== 0x1EFC20 IsOne1C (was 001efc20_IsOne1C.cpp) =====
// 0x1EFC20 IsOne1C(obj): 1 when the float at obj+0x1C equals 1.0, else 0 (1.0 is left in f0).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001efc20 {
PS2X_DECOMP(0x1EFC20, IsOne1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float v = g.ldf(arg(ctx, 0) + 0x1Cu);
    const float one = asFloat(0x3F800000u);
    ctx->f[1] = v;
    ctx->f[0] = one;
    ret(ctx, FPU_C_EQ_S(v, one) ? 1u : 0u);
}
} // namespace fn_001efc20

// ===== 0x1EFC50 OpenWindow_1EFC50 (was 001efc50_OpenWindow_1EFC50.cpp) =====
// 0x1EFC50 OpenWindow_1EFC50(win, id, sound, resume, fast, f12 = time): like 0x1EFD78 but with +0x10 = -time; with
// sound and id 1 or 2 it calls 0x1F0BD0(id), plays the open sound *0x6BF8B8 the same way and sets +0x48 = 1; with
// resume it then calls 0x1D75F8().
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001efc50 {
PS2X_DECOMP(0x1EFC50, OpenWindow_1EFC50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0), id = arg(ctx, 1), withSound = arg(ctx, 2), resume = arg(ctx, 3), fast = arg(ctx, 4);
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        g.st64(f.at(0x30u), q[6]);
        g.st64(f.at(0x38u), q[7]);
        g.st64(f.at(0x20u), q[8]);
        g.st64(f.at(0x28u), q[9]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kWipe = 0x6F8918u;
    ctx->f[12] = FPU_NEG_S(ctx->f[12]);
    g.st32(win + 0x14u, id);
    g.stf(win + 0x10u, ctx->f[12]);
    g.st32(win + 0x4Cu, fast != 0 ? 0u : 1u);
    if (fast == 0)
        setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEC30u, {win, kWipe});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {win, kWipe, 0, g.ld16(fast != 0 ? 0x33E836u : 0x33E834u)});
    setReg(ctx, 2, id - 1u);
    if (withSound != 0)
    {
        setReg(ctx, 2, id - 1u < 2u ? 1u : 0u);
        if (id - 1u < 2u)
        {
            call(rdram, ctx, runtime, 0x1F0BD0u, {id});
            const uint32_t sound = g.ld32(0x6BF8B8u);
            const uint32_t playing = g.ld32(0x701A70u);
            setReg(ctx, 3, sound);
            setReg(ctx, 4, 0x700000u);
            if (sound != playing)
            {
                setReg(ctx, 4, f.at(0));
                if (g.ld32(sound) != 0)
                {
                    g.st32(f.at(0), sound);
                    g.st32(f.at(4), 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
                }
            }
            setReg(ctx, 2, 1);
            g.st32(win + 0x48u, 1);
        }
    }
    if (resume != 0)
        call(rdram, ctx, runtime, 0x1D75F8u, {});
    retVoid(ctx);
}
} // namespace fn_001efc50

// ===== 0x1EFD78 CloseWindow_1EFD78 (was 001efd78_CloseWindow_1EFD78.cpp) =====
// 0x1EFD78 CloseWindow_1EFD78(win, id, resume, fast, f12 = time): win+0x14 = id, +0x10 = time, +0x4C = fast ? 0 : 1;
// 0x1FEC30(win, 0x6F8918) and 0x1FF260(win, 0x6F8918, 0, the speed *0x33E836 when fast, else *0x33E834). When it was
// open (+0x48) it plays the close sound *0x6BF8C0 through 0x1FF460({sound, 0}) unless that is already playing
// (*0x701A70) or empty, and clears +0x48. With resume, 0x1D75D8() runs unless 0x180F90() or *0x338A30 is set.
#include "ps2x_decomp.h"
namespace fn_001efd78 {
PS2X_DECOMP(0x1EFD78, CloseWindow_1EFD78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t win = arg(ctx, 0), id = arg(ctx, 1), resume = arg(ctx, 2), fast = arg(ctx, 3);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kWipe = 0x6F8918u;
    g.st32(win + 0x14u, id);
    g.stf(win + 0x10u, ctx->f[12]);
    g.st32(win + 0x4Cu, fast != 0 ? 0u : 1u);
    if (fast == 0)
        setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEC30u, {win, kWipe});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1FF260u, {win, kWipe, 0, g.ld16(fast != 0 ? 0x33E836u : 0x33E834u)});
    const uint32_t open = g.ld32(win + 0x48u);
    setReg(ctx, 2, open);
    if (open != 0)
    {
        setReg(ctx, 2, 0x6C0000u);
        const uint32_t sound = g.ld32(0x6BF8C0u);
        const uint32_t playing = g.ld32(0x701A70u);
        setReg(ctx, 3, playing);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, sound);
        if (sound != playing)
        {
            setReg(ctx, 2, g.ld32(sound));
            setReg(ctx, 4, f.at(0));
            if (g.ld32(sound) != 0)
            {
                g.st32(f.at(0), sound);
                g.st32(f.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
            }
        }
        g.st32(win + 0x48u, 0);
    }
    else
        setReg(ctx, 2, 0x6C0000u);
    if (resume != 0 && call(rdram, ctx, runtime, 0x180F90u, {}) == 0)
    {
        const uint32_t busy = g.ld32(0x338A30u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, busy);
        if (busy == 0)
            call(rdram, ctx, runtime, 0x1D75D8u, {});
    }
    retVoid(ctx);
}
} // namespace fn_001efd78

// ===== 0x1EFE98 SetRwStates730FE8 (was 001efe98_SetRwStates730FE8.cpp) =====
// 0x1EFE98 SetRwStates730FE8(): through the function in the word at 0x730FE8 (RwEngineInstance render-state setter,
// read again before each call): (10, 5), (11, 6), (21, 0), (6, 0), (8, 0).
#include "ps2x_decomp.h"
namespace fn_001efe98 {
PS2X_DECOMP(0x1EFE98, SetRwStates730FE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t states[5][2] = {{10, 5}, {11, 6}, {21, 0}, {6, 0}, {8, 0}};
    for (const auto &s : states)
    {
        const uint32_t fn = g.ld32(0x730FE8u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {s[0], s[1]});
    }
    retVoid(ctx);
}
} // namespace fn_001efe98

// ===== 0x1EFF10 SetModes730FE8_15_6_8 (was 001eff10_SetModes730FE8_15_6_8.cpp) =====
// 0x1EFF10 SetModes730FE8_15_6_8(): through the function at 0x730FE8 (read again for each call): f(0x15, 1), f(6, 1),
// f(8, 1).
#include "ps2x_decomp.h"
namespace fn_001eff10 {
PS2X_DECOMP(0x1EFF10, SetModes730FE8_15_6_8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {0x15u, 1u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {6u, 1u});
    call(rdram, ctx, runtime, g.ld32(0x730FE8u), {8u, 1u});
    retVoid(ctx);
}
} // namespace fn_001eff10

// ===== 0x1EFF68 Call1F0B78 (was 001eff68_Call1F0B78.cpp) =====
// 0x1EFF68 Call1F0B78(...): passes its arguments on to 0x1F0B78.
#include "ps2x_decomp.h"
namespace fn_001eff68 {
PS2X_DECOMP(0x1EFF68, Call1F0B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F0B78u);
    retVoid(ctx);
}
} // namespace fn_001eff68

// ===== 0x1EFF88 Call1F0C28 (was 001eff88_Call1F0C28.cpp) =====
// 0x1EFF88 Call1F0C28(...): passes its arguments on to 0x1F0C28.
#include "ps2x_decomp.h"
namespace fn_001eff88 {
PS2X_DECOMP(0x1EFF88, Call1F0C28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F0C28u);
    retVoid(ctx);
}
} // namespace fn_001eff88

// ===== 0x1EFFA8 SetDisplayFieldBuffers (was 001effa8_SetDisplayFieldBuffers.cpp) =====
// 0x1EFFA8 SetDisplayFieldBuffers(): picks the display set for the current field. field = the FIELD bit of the GS
// CSR (bit 13 of 0x12001000, as 0 or 2); 0x294A80 is called with the display entry at 0x7350C0 + (buffer flag byte
// 0x6B4130 & 1) * 0x28 (+0x350 on the odd field). Then DISPFB2 / DISPLAY2 (0x12000070 / 0x12000080) are written from
// the struct's pair at +0x3B0 / +0x3A0 (odd field) or +0x340 / +0x330 (even), the first when the flag is set. When
// the byte 0x6B4131 is set: 0x6B4132 = 1 on the even field, else 0, and bit 3 of the words +0x274 / +0x1F4 (flag
// set) or +0x104 / +0x84 (flag clear) becomes "even field". 0x40-byte frame: ra at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"
namespace fn_001effa8 {
PS2X_DECOMP(0x1EFFA8, SetDisplayFieldBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kDisp = 0x7350C0u, kFlags = 0x6B4130u;
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 3; ++i)
    {
        g.st64(f.at(0x30u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x38u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 17, kDisp);
    setReg(ctx, 16, 0x6B0000u);
    const uint64_t csr = g.ld64(0x12001000u) >> 12;
    const uint32_t field = static_cast<uint32_t>(csr) & 2u;
    setReg(ctx, 18, field);
    setReg(ctx, 2, 0x28u);
    const uint32_t pick = (g.ld8(kFlags) & 1u) * 0x28u;
    if (field != 0)
    {
        setReg64(ctx, 3, csr);
        call(rdram, ctx, runtime, 0x294A80u, {kDisp + pick + 0x350u});
    }
    else
    {
        setReg(ctx, 3, pick);
        call(rdram, ctx, runtime, 0x294A80u, {kDisp + pick});
    }
    const bool flag = g.ld8(kFlags) != 0;
    const uint32_t dispfb = (field != 0 ? 0x3A0u : 0x330u) + (flag ? 0x10u : 0u);
    const uint64_t fb = g.ld64(kDisp + dispfb);
    setReg64(ctx, 4, fb);
    g.st64(0x12000070u, fb);
    const uint64_t disp = g.ld64(kDisp + dispfb + 8u);
    setReg(ctx, 3, 0x12000080u);
    setReg64(ctx, 2, disp);
    g.st64(0x12000080u, disp);
    const uint32_t interlace = g.ld8(kFlags + 1u);
    setReg(ctx, 3, interlace);
    setReg(ctx, 2, 0x6B0000u);
    if (interlace != 0)
    {
        g.st8(kFlags + 2u, field == 0 ? 1u : 0u);
        const uint32_t bit = (field ^ 2u) << 2;
        const uint32_t w1 = g.ld8(kFlags) != 0 ? 0x274u : 0x104u, w2 = g.ld8(kFlags) != 0 ? 0x1F4u : 0x84u;
        const uint32_t a0 = (g.ld32(kDisp + w1) & 0xFFFFFFF7u) | bit;
        const uint32_t a1 = (g.ld32(kDisp + w2) & 0xFFFFFFF7u) | bit;
        g.st32(kDisp + w1, a0);
        g.st32(kDisp + w2, a1);
        setReg(ctx, 2, 0xFFFFFFF7u);
        setReg(ctx, 3, bit);
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_001effa8

// ===== 0x1F0158 DrawNoiseOverlay (was 001f0158_DrawNoiseOverlay.cpp) =====
// 0x1F0158 DrawNoiseOverlay(fx): one frame of a full-screen GS effect built straight in a GS packet.
// 0x1EFFA8(fx); flips the byte 0x6B4130 and the word 0x33E854 (frame base 0x735120 when the byte is now set, else
// 0x735290); fx+4 counts frames, fx+8 drops by 0x22 down to 0. 0x1E73B8(fx+0x14), 0x1E73E8(0) open the packet and
// 0x1E7438(reg, 64-bit value) writes the registers: frame, test, scissor/texture setup from 0x6B34C0, a fade strip
// (alpha (fx+8 >> 4)) and, for mode fx+0 == 2, a second strip with two random heights ((r³ & 0x3FF) * 41 >> 10 via
// 0x281D28). Mode 2 also steps fx+0x20 by 0x333 for 0x1E4888. 0x1E47A0(frame). Other modes draw two 12-point fans
// (corners at 0x33E890 / 0x33E8F0, uv from fx+0x30 / +0x38 rows of frame (fx+4 & 0x1FF) * 20) with alpha
// ((fx+4 - 0xB4) * 256 / 60 clamped to 0..256) / 2 and the fx+0x2E weight. 0x1E7280(1), 0x1E73D0(),
// 0x3215D0(0), then the packet is kicked by hand: 0x1000E010 = 2, 0x10009020 = 0, 0x10009030 = fx+0x14,
// 0x10009000 = 0x145. 0xB0-byte frame: ra at +0x10, fp +0x20, s7..s0 at +0x30..+0xA0; locals at +0 / +4.
#include "ps2x_decomp.h"
namespace fn_001f0158 {
PS2X_DECOMP(0x1F0158, DrawNoiseOverlay, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    Frame f(ctx, 0xB0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xA0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xA8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20u), fpSave[0]);
    g.st64(f.at(0x28u), fpSave[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    setReg64(ctx, 20, fx);
    call(rdram, ctx, runtime, 0x1EFFA8u, {fx});
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const uint8_t flip = g.ld8(0x6B4130u) ^ 1u;
    const uint32_t word = g.ld32(0x33E854u) ^ 1u;
    g.st8(0x6B4130u, flip);
    g.st32(0x33E854u, word);
    const uint64_t frame = g.ld64(flip != 0 ? 0x735120u : 0x735290u);
    g.st32(fx + 4u, g.ld32(fx + 4u) + 1u);
    const int32_t fade = static_cast<int32_t>(g.ld32(fx + 8u)) - 0x22;
    g.st32(fx + 8u, static_cast<uint32_t>(fade));
    if (fade <= 0)
        g.st32(fx + 8u, 0);
    setReg(ctx, 5, 0x340000u);
    call(rdram, ctx, runtime, 0x1E73B8u, {g.ld32(fx + 0x14u)});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    gs(0x4Cu, frame);
    gs(0x18u, 0);
    gs(0x40u, ((0xE000ull << 31) | 0x8000u) << 10);
    gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    gs(0x6u, ((g.ld64(0x6B34C0u) & 0x1FFu) << 5) | (((0x9900ull << 16) | 0x8000u) << 2));
    gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(fx + 8u))) >> 4) << 32) | 0xA8u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x241u);
    gs(0u, 0x156u);
    gs(1u, 0x80808080u);
    gs(3u, 0x70000u);
    gs(5u, 0);
    gs(3u, 0x1C072000u);
    gs(5u, 0x1C002000u);
    const uint32_t mode = g.ld32(fx);
    if (mode == 2u)
    {
        const auto height = [&]() {
            call(rdram, ctx, runtime, 0x281D28u, {});
            int32_t v = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) & 0x3FFu);
            v = (v * v) >> 10;
            v = static_cast<int32_t>(static_cast<uint32_t>(v) * static_cast<uint32_t>(v)) >> 10;
            return static_cast<int32_t>(static_cast<uint32_t>(v) * 0x29u) >> 10;
        };
        const int32_t top = height();
        const int32_t bottom = 0x1C0 - height();
        gs(0x42u, 0x44u);
        gs(1u, 0x50808080u);
        gs(3u, static_cast<uint64_t>(static_cast<int64_t>(top * 16 + 7)) << 16);
        gs(5u, 0);
        gs(3u, (static_cast<uint64_t>(static_cast<int64_t>(bottom * 16 + 7)) << 16) | 0x2000u);
        gs(5u, 0x1C002000u);
        if (g.ld32(fx) == mode)
        {
            const uint32_t step = g.ld32(fx + 0x20u) + 0x333u;
            g.st32(fx + 0x20u, step);
            call(rdram, ctx, runtime, 0x1E4888u, {step});
        }
    }
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x1E47A0u, {});
    if (g.ld32(fx) != 2u)
    {
        int32_t alpha = static_cast<int32_t>(static_cast<uint32_t>(g.ld32(fx + 4u) - 0xB4u) << 8) / 0x3C;
        if (!(alpha < 0x101))
            alpha = 0x100;
        const bool positive = -1 < alpha;
        if (!positive)
            alpha = 0;
        const uint64_t texture = (static_cast<uint64_t>(g.ld32(fx + 0x24u)) << 32) | g.ld32(fx + 0x28u);
        g.st32(f.at(4u), fx + 0x2Eu);
        setReg(ctx, 6, positive ? 1u : 0u);
        setReg64(ctx, 7, g.ld32(fx + 0x28u));
        setReg(ctx, 8, 0x100u);
        gs(6u, texture);
        gs(8u, 0);
        gs(0u, 0x1D3u);
        gs(0x42u, 0x48u);
        gs(1u, (static_cast<uint64_t>(static_cast<int64_t>(alpha >> 1)) << 24) | 0x404040u);
        const uint32_t row = g.ld32(fx + 4u) & 0x1FFu;
        const uint32_t rowOff = row * 0x14u;
        g.st32(f.at(0), row);
        const auto fan = [&](uint32_t corners) {
            for (uint32_t k = 0; k < 12u; ++k)
            {
                const uint32_t e = corners + k * 8u;
                const uint32_t off = (g.ld32(e + 4u) << 1) + rowOff;
                const uint64_t xy = (static_cast<uint64_t>(g.ld16(e + 2u) >> 4) << 16) | (g.ld16(e) >> 4);
                const uint32_t u = g.ld16(fx + 0x30u + off), v = g.ld16(fx + 0x38u + off);
                setReg(ctx, 6, fx + 0x38u + off);
                gs(3u, xy);
                gs(5u, (static_cast<uint64_t>(v) << 16) | u);
            }
        };
        fan(0x33E890u);
        const uint32_t weight = g.ld16(g.ld32(f.at(4u)) + g.ld32(f.at(0)) * 0x14u);
        const int32_t a2 = static_cast<int32_t>(weight * static_cast<uint32_t>(alpha)) >> 9;
        gs(1u, (static_cast<uint64_t>(static_cast<int64_t>(a2)) << 24) | 0x404040u);
        fan(0x33E8F0u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {1u});
    call(rdram, ctx, runtime, 0x1E73D0u, {});
    call(rdram, ctx, runtime, 0x3215D0u, {0u});
    const uint32_t packet = g.ld32(fx + 0x14u);
    g.st32(0x1000E010u, 2u);
    g.st32(0x10009020u, 0u);
    g.st32(0x10009030u, packet);
    g.st32(0x10009000u, 0x145u);
    setReg(ctx, 4, 2u);
    setReg(ctx, 5, packet);
    setReg(ctx, 3, 0x145u);
    setReg(ctx, 2, 0x10009000u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0x10u)));
    retVoid(ctx);
}
} // namespace fn_001f0158

// ===== 0x1F0668 CreateNoiseOverlay (was 001f0668_CreateNoiseOverlay.cpp) =====
// 0x1F0668 CreateNoiseOverlay(fx, mode): sets up the effect DrawNoiseOverlay (0x1F0158) plays and returns fx.
// A 0x30000-byte packet buffer from the allocator at [0x7310D0] (0x10000, 0x30000): fx+0x10 = it, +0x14 = it
// rounded up to 0x80; fx+0 = mode, +4 = 0, +8 = 0x800, +0x20 = 0, word 0x33E854 = 0; fx+0x1C = 0x247850();
// 0x247860(0xA8000). With a texture at [0x33E858]: 0x246A20(it), 0x246AF8(it, 0), 0x247788(it, fx+0x24, fx+0x28).
// 0x3215A0(0); [0x33E850] = fx; the GS frame registers 0x50..0x53 from 0x6B34C0 / C8 (0x1E73E8(1), 0x1E7438,
// 0x1E7280(0), 0x1E47E0()). Then 512 rows of 20 bytes at fx+0x2C: three random start angles (r & 0x3FF) / 1024 *
// 360 grow by 0.703125 / 1.40625 / 2.109375 per row and build a rotation (0x24B8C8 about x, y, z); the four
// corners at 0x33E860 go through it (0x24EBE8) and give u = x * 16 * 25 * s + 0x1C00, v = y * 16 * 25 * 7/6 +
// 0x1880 (s = 1, or 0.75 with the option flag +0x198 of [0x33830C]); +0 = 0, +2 = sinf(t) * 64 + 64 with t
// growing by 0.0493 (0x26C590). 0x1D8810(0); fx+0xC = 0x321000(2, 0x1F0B90, 0); 0x321DC0(2).
// 0x180-byte frame: ra at +0x90, fp +0xA0, s7..s0 at +0xB0..+0x120, f20..f29 at +0x130..+0x178.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001f0668 {
PS2X_DECOMP(0x1F0668, CreateNoiseOverlay, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), mode = arg(ctx, 1);
    Frame f(ctx, 0x180);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x120u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x128u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xA0u), fpSave[0]);
    g.st64(f.at(0xA8u), fpSave[1]);
    g.st64(f.at(0x90u), reg64(ctx, 31));
    for (int i = 0; i < 10; ++i)
        g.stf(f.at(0x130u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, fx);
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };

    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {0x10000u, 0x30000u});
    const uint32_t buffer = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(fx + 0x10u, buffer);
    g.st32(fx + 0x14u, (buffer + 0x7Fu) & 0xFFFFFF80u);
    g.st32(fx, mode);
    g.st32(fx + 4u, 0);
    g.st32(0x33E854u, 0);
    g.st32(fx + 0x20u, 0);
    g.st32(fx + 8u, 0x800u);
    call(rdram, ctx, runtime, 0x247850u, {0xFFFFFF80u});
    g.st32(fx + 0x1Cu, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x247860u, {0xA8000u});
    if (g.ld32(0x33E858u) != 0)
    {
        call(rdram, ctx, runtime, 0x246A20u, {g.ld32(0x33E858u)});
        call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(0x33E858u), 0u});
        call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33E858u), fx + 0x24u, fx + 0x28u});
    }
    call(rdram, ctx, runtime, 0x3215A0u, {0u});
    const uint64_t frame1 = g.ld64(0x6B34C8u), frame0 = g.ld64(0x6B34C0u);
    g.st32(0x33E850u, fx);
    const uint64_t height = static_cast<uint64_t>(static_cast<int64_t>(frame1) >> 16) & 0x3Fu;
    const uint64_t width = (frame1 & 0x1FFu) << 5;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u, 0x340000u});
    gs(0x50u, width | (height << 16) | ((frame0 & 0x1FFu) << 37) | (height << 48));
    gs(0x51u, 0);
    gs(0x52u, (0xE000ull << 25) | 0x200u);
    gs(0x53u, 2u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E47E0u, {});
    float sx = fbits(0x3F800000u);
    const uint32_t option = g.ld32(g.ld32(0x33830Cu) + 0x198u);
    setReg(ctx, 4, option);
    if (option != 0)
        sx = fbits(0x3F40013Bu);
    const float sy = fbits(0x3F955555u);
    const auto angle = [&]() {
        call(rdram, ctx, runtime, 0x281D28u, {});
        const int32_t r = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) & 0x3FFu);
        return mul_s(mul_s(cvtsw(r), fbits(0x3A800000u)), fbits(0x43B40000u));
    };
    float ax = angle();
    float ay = angle();
    float az = angle();
    float t = 0.0f;
    const float one = fbits(0x3F800000u), k16 = fbits(0x41800000u), k25 = fbits(0x41C80000u), k64 = fbits(0x42800000u);
    g.st32(f.at(0x80u), fx + 0x2Cu);
    const uint32_t axis = f.at(0x40u), corners = f.at(0x50u);
    for (uint32_t row = 0; row < 0x200u; ++row)
    {
        ax = add_s(ax, fbits(0x3F340000u));
        g.st64(axis, g.ldu64(0x6A1FA8u));
        const uint32_t axisZ = g.ld32(0x6A1FB0u);
        g.st32(axis + 8u, axisZ);
        ay = add_s(ay, fbits(0x3FB40000u));
        az = add_s(az, fbits(0x40070000u));
        t = add_s(t, fbits(0x3D490FD0u));
        setReg64(ctx, 7, g.ldu64(0x6A1FA8u));
        setReg(ctx, 8, axisZ);
        if (row != 0)
            setReg(ctx, 9, row);
        setReg(ctx, 10, 0x6A1FA8u);
        ctx->f[12] = ax;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 0u});
        g.st32(axis, 0);
        g.stf(axis + 4u, one);
        ctx->f[12] = ay;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 2u});
        g.st32(axis + 4u, 0);
        g.stf(axis + 8u, one);
        ctx->f[12] = az;
        call(rdram, ctx, runtime, 0x24B8C8u, {sp, axis, 2u});
        call(rdram, ctx, runtime, 0x24EBE8u, {corners, 0x33E860u, 4u, sp});
        const uint32_t base = g.ld32(f.at(0x80u)) + row * 0x14u;
        ctx->f[12] = t;
        g.st16(base, 0);
        setReg(ctx, 7, g.ld32(f.at(0x80u)));
        call(rdram, ctx, runtime, 0x26C590u, {});
        const float weight = add_s(mul_s(ctx->f[0], k64), k64);
        g.st16(fx + 0x2Eu + row * 0x14u, static_cast<uint16_t>(cvtws(weight)));
        ctx->f[0] = weight;
        const uint32_t us = fx + 0x30u + row * 0x14u, vs = fx + 0x38u + row * 0x14u;
        for (uint32_t c = 0; c < 4u; ++c)
        {
            const float x = g.ldf(corners + c * 0xCu), y = g.ldf(corners + 4u + c * 0xCu);
            const float u = mul_s(mul_s(mul_s(x, k16), k25), sx);
            const float v = mul_s(mul_s(mul_s(y, k16), k25), sy);
            g.st16(us + c * 2u, static_cast<uint16_t>(cvtws(u)));
            g.st16(vs + c * 2u, static_cast<uint16_t>(cvtws(v)));
            g.st16(us + c * 2u, static_cast<uint16_t>(g.ld16(us + c * 2u) + 0x1C00u));
            g.st16(vs + c * 2u, static_cast<uint16_t>(g.ld16(vs + c * 2u) + 0x1880u));
            ctx->f[0] = v;
        }
    }
    setReg(ctx, 5, fx + 0x30u + 0x1FFu * 0x14u + 8u);
    setReg(ctx, 6, corners + 0x30u);
    setReg(ctx, 7, corners + 4u + 0x30u);
    setReg(ctx, 8, 0xFFFFFFFFu);
    setReg(ctx, 9, 0x200u);
    call(rdram, ctx, runtime, 0x1D8810u, {0u});
    call(rdram, ctx, runtime, 0x321000u, {2u, 0x1F0B90u, 0u});
    g.st32(fx + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x321DC0u, {2u});
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0x90u)));
    for (int i = 0; i < 10; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x130u + 8u * i));
    ret(ctx, fx);
}
} // namespace fn_001f0668

// ===== 0x1F0B78 SetGlobal33E858_1F0B78 (was 001f0b78_SetGlobal33E858_1F0B78.cpp) =====
// 0x1F0B78 SetGlobal33E858_1F0B78(value): the word at 0x33E858 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001f0b78 {
PS2X_DECOMP(0x1F0B78, SetGlobal33E858_1F0B78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E858u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001f0b78
