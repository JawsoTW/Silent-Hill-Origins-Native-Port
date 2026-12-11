// 0x140318 ReadRecords_140318(obj, x): the base reader ReadDoor_13FF18 (0x13FF18), then the walk over x's records
// with the key at 0x6B4840 (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320)), switching on the kind (a jump table at
// 0x690AA0): 0 is a colour (four bytes, each / 255) given to func_257128 (0x257128)(+0x44, colour), 1 calls method
// 0x40 of
// the vtable +0x34 with the flag (value != 0), 2 / 3 / 4 set the references +0x54 / +0x5C / +0x64 (func_1FF3D0
// (0x1FF3D0)). Returns the cursor (0 with no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x140318, ReadRecords_140318, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), bytes = frame.at(0x10), colour = frame.at(0x20);
    call(rdram, ctx, runtime, 0x13FF18u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4840u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        switch (g.ld32(r + 4)) // the jump table at 0x690AA0
        {
        case 0:
        {
            // the four bytes are copied through the stack one at a time (the game's byte inserts, the same bytes again)
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(colour + i, g.ld8(r + 8 + i));
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(bytes + i, g.ld8(colour + i));
            const float inv255 = asFloat(0x3B808081u);
            for (uint32_t i = 0; i < 4; ++i)
                g.stf(colour + 4 * i, FPU_MUL_S(FPU_CVT_S_W(static_cast<int32_t>(g.ld8(bytes + i))), inv255));
            // a2 / a3 / t0: the masks the byte inserts left
            setReg64(ctx, 6, 0xFFFFFFFFFFFF00FFull);
            setReg64(ctx, 7, 0xFFFFFFFFFF00FFFFull);
            setReg64(ctx, 8, 0xFFFFFFFF00FFFFFFull);
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), colour});
            break;
        }
        case 1:
        {
            const uint32_t on = g.ld32(r + 8) != 0 ? 1u : 0u;
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
            const uint32_t method = g.ld32(vtable + 0x44);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, on});
            break;
        }
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x54, r + 8, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x5C, r + 8, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x64, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
