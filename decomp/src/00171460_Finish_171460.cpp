// 0x171460 Finish_171460(obj, arg): runs when obj's flag check passes: with a flag id (+0x100) the group named by the
// word 0x3386C8 (FindOrCreate_6B4144 (0x1F48D0), FindOrAddByName (0x1F4F58)) must hold it (Call1F5340Kind1
// (0x1F4D20)(group, id, &value)) with the value +0x104; and when obj has a name (+0x108, not empty) HasName20
// (0x190E98)(the word 0x338B2C, name) must differ from +0x10C. Then it logs 0x695560 (VarArgsStub1691F0 (0x1691F0)(4, fmt,
// 0, ref ? ref+0x14 : 0)) for the ref obj+0xF0, releases that ref when live (NotifyAndRelease (0x1FF460)({ref,
// arg})) and, for a set +0x110 with a name, RemoveByName_190758 (0x190758)(the word 0x338B2C, name) and logs 0x695590.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171460, Finish_171460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t flagId = g.ld32(obj + 0x100);
    if (flagId != 0)
    {
        const uint32_t groupName = g.ld32(0x3386C8u);
        bool held = false;
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root != 0)
        {
            const uint32_t group = call(rdram, ctx, runtime, 0x1F4F58u, {root, groupName, 0});
            if (group != 0)
            {
                call(rdram, ctx, runtime, 0x1F4D20u, {group, flagId, frame.at(0x10)});
                held = reg64(ctx, 2) != 0;
            }
        }
        if (!held || g.ld32(frame.at(0x10)) != g.ld32(obj + 0x104))
            return ret(ctx, 0u);
    }
    const uint32_t name = g.ld32(obj + 0x108);
    if (name != 0 && g.ld8(name) != 0)
    {
        call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), name});
        if (reg64(ctx, 2) == sx(g.ld32(obj + 0x10C)))
            return ret(ctx, 0x690000u);
    }
    const uint32_t logged = g.ld32(obj + 0xF0);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x695560u, 0, logged != 0 ? g.ld32(logged + 0x14) : 0});
    const uint32_t ref = g.ld32(obj + 0xF0);
    uint32_t last;
    if (ref == g.ld32(0x701A70u))
        last = 0x700000u;
    else if (g.ld32(ref) == 0)
        last = 0;
    else
    {
        const uint32_t box = frame.at(0);
        g.st32(box, ref);
        g.st32(box + 4, value);
        last = call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    const uint32_t name2 = g.ld32(obj + 0x108);
    if (name2 == 0)
        return ret(ctx, last);
    if (g.ld8(name2) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x110) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name2});
    call(rdram, ctx, runtime, 0x1691F0u, {5, 0x695590u, 0, g.ld32(obj + 0x108)});
    retVoid(ctx);
}
