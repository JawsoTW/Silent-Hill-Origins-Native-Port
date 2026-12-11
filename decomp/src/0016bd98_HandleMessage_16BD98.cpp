// 0x16BD98 HandleMessage_16BD98(obj, msg): after DoNothing_13C2F0 (0x13C2F0), for the id +0x44: logs it
// (VarArgsStub1691F0 (0x1691F0)(2, 0x6948B0, 0, id ? id->+0x14 : 0)), formats the name 0x6948D0 with obj+0x4C
// (sprintf 0x313F10 into a cleared 0x80-byte buffer), finds the entry 0x3386C0 by name (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName (0x1F4F58)(.., 0x3386C0, 1)) and sets it from the buffer (Call1F5080Mode1Ref (0x1F4BB8)(.., buf,
// 1)), tells 0x339168 (func_1B0930 (0x1B0930)(it, 2, obj+0x4C, 1, 1)) when +0x50 is set, and adds 1 to counter 3
// (GetFloat6BF9A0 0x17E428 / SetFloat6BF9A0 0x17E440, through an int).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: cvt.s.w rounds to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so a big count can come out 1 ulp different (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16BD98, HandleMessage_16BD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t buf = frame.at(0);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id != g.ld32(obj + 0x44))
        return ret(ctx, g.ld32(obj + 0x44));
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x6948B0u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6948D0u, g.ld32(obj + 0x4C)});
    const uint32_t name = g.ld32(0x3386C0u);
    setReg(ctx, 3, 0x340000u);
    if (const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u); table != 0)
        if (const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, name, 1}); entry != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry, buf, 1});
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x50) != 0)
    {
        const uint32_t target = g.ld32(0x339168u);
        setReg(ctx, 5, 2);
        if (target != 0)
            call(rdram, ctx, runtime, 0x1B0930u, {target, 2, g.ld32(obj + 0x4C), 1, 1});
    }
    call(rdram, ctx, runtime, 0x17E428u, {3});
    const int32_t count = cvtws(ctx->f[0]);
    std::memcpy(&ctx->f[1], &count, 4);
    setReg(ctx, 2, static_cast<uint32_t>(count + 1));
    ctx->f[12] = cvtsw(count + 1);
    call(rdram, ctx, runtime, 0x17E440u, {3});
    retVoid(ctx);
}
