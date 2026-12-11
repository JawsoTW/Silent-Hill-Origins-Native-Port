// 0x1775D8 HandleMessage_1775D8(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), by the message id *msg (data =
// msg+4):
// - 0x6BEED8: CallWithPlayerContext_178C58 (0x178C58)(obj, data+4, data+0, 0, 0), then the player from the ref
//   0x6B45E0 (NotifyAndRelease (0x1FF460) on a live one) gets the names (SetNames_126E10 (0x126E10)(player, {obj+8's
//   +4}, obj+0x50)), a step of its float +0xBD8 when data+8 is set (AddFloatBDCUpToBD8 (0x126EF8)), and data+0xC is
//   sent to the ref 0x6BF948 when both are set;
// - 0x6B42D8 / 0x6B42D0 / 0x6B42E0 / 0x6B42E8: the entry named *data in obj+0x44 (FindEntry38ByName (0x10F398)) gets
//   CallOnMain3_10F1F0 (0x10F1F0)(list, entry, data+4) (0x6B42D0 only for a found entry with +0x20 set), CallOnMain_10F220
//   (0x10F220)(list, entry), or CallOnMain_10F2A8 (0x10F2A8)(list, entry) with f12 = data+4 (times entry+0x10 when
//   data+8 is set);
// - 0x6F8880: the block obj+0x110 gets ForEachSetTime_1DE3E0 (0x1DE3E0) (f12 = data+8) and ForEach_1DE450 (0x1DE450).
// Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1775D8, HandleMessage_1775D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    const uint32_t list = obj + 0x44;
    const uint32_t empty = 0x701A70u;

    if (id == g.ld32(0x6BEED8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        call(rdram, ctx, runtime, 0x178C58u, {obj, g.ld32(data + 4), g.ld32(data), 0, 0});
        const uint32_t pair = frame.at(0);
        const uint32_t ref = g.ld32(0x6B45E0u);
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        if (ref != g.ld32(empty) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        const uint32_t names = frame.at(0x20);
        const uint32_t player = g.ld32(pair + 4);
        g.st32(names, g.ld32(g.ld32(obj + 8) + 4));
        call(rdram, ctx, runtime, 0x126E10u, {player, names, obj + 0x50});
        if (g.ld32(data + 8) != 0)
        {
            ctx->f[12] = g.ldf(player + 0xBD8);
            call(rdram, ctx, runtime, 0x126EF8u, {player});
        }
        else
            setReg(ctx, 4, player);
        const uint32_t value = g.ld32(data + 0xC);
        if (value == 0)
            return ret(ctx, 0x6C0000u); // the lui left in v0
        const uint32_t target = g.ld32(0x6BF948u);
        if (target == g.ld32(empty))
            return ret(ctx, 0x6C0000u);
        if (g.ld32(target) == 0)
            return ret(ctx, 0);
        const uint32_t send = frame.at(0x10);
        g.st32(send, target);
        g.st32(send + 4, value);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {send, value})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42D8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u); // the lui left in v0
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F1F0u, {list, entry, data + 4})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42D0u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        if (entry == 0 || g.ld32(entry + 0x20) == 0)
            return ret(ctx, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F1F0u, {list, entry, data + 4})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42E0u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F220u, {list, entry})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42E8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x700000u); // the lui left in v0
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        ctx->f[12] = g.ldf(data + 4);
        if (g.ld32(data + 8) != 0)
        {
            // PS2RECOMP-QUIRK: mul.s goes through the recompiler's FPU helpers.
            ctx->f[0] = g.ldf(entry + 0x10);
            ctx->f[12] = mul_s(ctx->f[12], ctx->f[0]);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F2A8u, {list, entry})), retVoid(ctx));
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    if (data == 0)
        return ret(ctx, 0x700000u);
    const uint32_t block = g.ld32(obj + 0x110);
    if (block == 0)
        return ret(ctx, 0x700000u);
    ctx->f[12] = g.ldf(data + 8);
    call(rdram, ctx, runtime, 0x1DE3E0u, {block, data});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DE450u, {g.ld32(obj + 0x110)})), retVoid(ctx));
}
