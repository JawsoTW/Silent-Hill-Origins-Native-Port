// 0x14A9F0 ReloadScene_14A9F0(obj): only while +0x68 is set: the name is built with func_313F10 (0x313F10)(buf,
// 0x691B68, *0x3384E0, name, number), where the number is func_139108 (0x139108)(n), n from func_1F4D48
// (0x1F4D48)(the
// 0x691B98 entry of func_1F48D0 (0x1F48D0), func_139120 (0x139120)(0xD)), and the name func_1390E8 (0x1390E8)(obj +
// 0x54)
// when +0x58 is set, else func_1391C0 (0x1391C0); the file func_206D58 (0x206D58)(buf, 0) replaces +0x48
// (func_1FE118,
// func_204108, func_1FD0E0, func_2012A0, func_2022E0 on the old one, func_1FE088 (0x1FE088)(new, 0)) unless
// func_197160
// (0x197160) says it is the same, when it is just released; +0x50 is released, +0x4C = +0x50 = 0, *0x3384DC = obj,
// *0x3384D8 = +0x54 (or func_139138 (0x139138)(0x3384D8)); the messages *0x6BEED8 (obj + 0x44) and *0x6BEEA8 (+0x40 +
// 0x10) are sent (func_1FF460 (0x1FF460)); +0x68 = 0, func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8900), func_1F0C28
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A9F0, ReloadScene_14A9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x460);
    const uint32_t buf = frame.at(0), msg = frame.at(0x10), out = frame.at(0x400);
    if (g.ld32(obj + 0x68) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out, 0);
    const uint32_t kind = call(rdram, ctx, runtime, 0x139120u, {0xD});
    uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u);
    if (table != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, 0x691B98u, 0});
        if (entry != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {entry, kind, out});
    }
    const uint32_t prefix = g.ld32(0x3384E0u);
    uint32_t number = 0, name = 0;
    if (g.ld32(obj + 0x58) != 0)
    {
        number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(out)});
        if (obj + 0x54 != 0)
            name = call(rdram, ctx, runtime, 0x1390E8u, {obj + 0x54});
        else
            name = call(rdram, ctx, runtime, 0x1391C0u);
    }
    else
    {
        number = call(rdram, ctx, runtime, 0x139108u, {g.ld32(out)});
        name = call(rdram, ctx, runtime, 0x1391C0u);
    }
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x691B68u, prefix, name, number});
    const uint32_t file = call(rdram, ctx, runtime, 0x206D58u, {buf, 0});
    if (call(rdram, ctx, runtime, 0x197160u, {file, g.ld32(obj + 0x48)}) == 0)
    {
        call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x48)});
        call(rdram, ctx, runtime, 0x204108u, {0});
        call(rdram, ctx, runtime, 0x1FD0E0u, {0});
        call(rdram, ctx, runtime, 0x2012A0u);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x48)});
        g.st32(obj + 0x48, file);
        call(rdram, ctx, runtime, 0x1FE088u, {file, 0});
    }
    else
    {
        call(rdram, ctx, runtime, 0x2022E0u, {file});
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(0x3384DCu, obj);
    if (g.ld32(obj + 0x58) != 0)
        g.st32(0x3384D8u, g.ld32(obj + 0x54));
    else
        call(rdram, ctx, runtime, 0x139138u, {0x3384D8u});
    const uint32_t loaded = g.ld32(0x6BEED8u);
    g.st32(buf + 4, obj + 0x44);
    g.st32(buf, loaded);
    if (loaded != g.ld32(0x701A70u) && g.ld32(loaded) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {buf, loaded});
    const uint32_t shown = g.ld32(0x6BEEA8u), where = g.ld32(obj + 0x40) + 0x10;
    setReg(ctx, 5, where);
    if (shown != g.ld32(0x701A70u) && g.ld32(shown) != 0)
    {
        g.st32(msg, shown);
        g.st32(msg + 4, where);
        call(rdram, ctx, runtime, 0x1FF460u, {msg, where});
    }
    g.st32(obj + 0x68, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8900u});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1F0C28u)), retVoid(ctx));
}
