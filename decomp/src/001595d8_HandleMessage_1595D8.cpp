// 0x1595D8 HandleMessage_1595D8(obj, msg): the id in 0x6F8880 goes to func_159B60 (0x159B60)(obj, id, msg) with f12 =
// the float at *(msg+4)+8. The id obj+0xD8 places the object's frame obj+0x40: func_24B670 (0x24B670)(frame+0x10,
// obj+0xE0, *(msg+4)), keeps the frame's position (+0x30) in obj+0x260, resets the frame's rotation to identity, moves
// the matrix obj+0x1A0 to obj+0x160 and the frame's matrix into obj+0x1A0 (CopyMatrixFast (0x24B9F0) to obj+0x1E0);
// when obj+0x26C is set it is cleared, the new matrix copied to obj+0x160 too and ResetPose_15A778 (0x15A778) run.
// Then the frame is marked (ClearFlags20003 (0x24B650)(frame+0x10)) and linked (LinkIntoList731084 (0x2264B8)).
// Returns the last callee's answer, or obj+0xD8 for other ids.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1595D8, HandleMessage_1595D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x159B60u, {obj, id, msg})), retVoid(ctx));
    }
    const uint32_t mine = g.ld32(obj + 0xD8);
    if (id != mine)
        return ret(ctx, mine);

    // a 0x40-byte matrix copy, as the game does it: two halves of four doublewords, each loaded before it is stored;
    // the last half stays in the registers given (a1-t0 or a2-t0 + v1)
    uint64_t half[4];
    const auto copyMatrix = [&](uint32_t dst, uint32_t src) {
        for (uint32_t h = 0; h < 0x40; h += 0x20)
        {
            for (uint32_t k = 0; k < 4; ++k)
                half[k] = g.ldu64(src + h + 8 * k);
            for (uint32_t k = 0; k < 4; ++k)
                g.stu64(dst + h + 8 * k, half[k]);
        }
    };
    const uint32_t body = g.ld32(obj + 0x40);
    const uint32_t matrix = body + 0x10;
    call(rdram, ctx, runtime, 0x24B670u, {matrix, obj + 0xE0, g.ld32(msg + 4)});
    ctx->f[0] = 1.0f;
    g.stu64(obj + 0x260, g.ldu64(body + 0x30));
    g.st32(obj + 0x268, g.ld32(body + 0x38));
    // identity rotation
    g.stf(body + 0x10, 1.0f);
    g.stf(matrix + 0x28, 1.0f);
    g.st32(matrix + 0x04, 0);
    g.st32(matrix + 0x08, 0);
    g.st32(matrix + 0x10, 0);
    g.stf(matrix + 0x14, 1.0f);
    g.st32(matrix + 0x18, 0);
    g.st32(matrix + 0x20, 0);
    g.st32(matrix + 0x24, 0);
    copyMatrix(obj + 0x160, obj + 0x1A0);
    copyMatrix(obj + 0x1A0, g.ld32(obj + 0x40) + 0x10);
    setReg64(ctx, 6, half[0]);
    setReg64(ctx, 7, half[1]);
    setReg64(ctx, 8, half[2]);
    call(rdram, ctx, runtime, 0x24B9F0u, {obj + 0x1E0, obj + 0x1A0});
    if (g.ld32(obj + 0x26C) != 0)
    {
        g.st32(obj + 0x26C, 0);
        copyMatrix(obj + 0x160, obj + 0x1A0);
        setReg64(ctx, 5, half[0]);
        setReg64(ctx, 6, half[1]);
        setReg64(ctx, 7, half[2]);
        setReg64(ctx, 8, half[3]);
        call(rdram, ctx, runtime, 0x15A778u, {obj});
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
}
