// 0x165090 HandleSlotMessage_165090(self, msg): message handler of the slots: message [0x6F8888] updates them
// (UpdateSlots_164B70 with the step [Addr6F8948()+8] * +0x24, when +0x1C is set); [0x6BF888] closes them
// (CloseSlots_165188(self, 0)); [0x6BF880] forgets every key (+0x100C, 0x2C bytes each, count +0x648C) that
// FindByKey16 no longer finds (ForgetKey16).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x165090, HandleSlotMessage_165090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x20}, {16, 0x30}, {18, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, g.ld32(0x6F8888u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 17, selfReg);
    if (id == g.ld32(0x6F8888u))
    {
        call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948()
        const uint32_t step = static_cast<uint32_t>(reg64(ctx, 2));
        setReg64(ctx, 3, reg64(ctx, 2));
        setReg(ctx, 2, g.ld32(step + 0x1Cu));
        if (g.ld32(step + 0x1Cu) == 0)
            return finish();
        ctx->f[0] = g.ldf(step + 0x24u);
        setReg64(ctx, 4, selfReg);
        ctx->f[12] = mul_s(g.ldf(step + 8u), ctx->f[0]);
        call(rdram, ctx, runtime, 0x164B70u, {}); // UpdateSlots_164B70(self, step)
        return finish();
    }
    setReg(ctx, 2, 0x6C0000u);
    setReg(ctx, 3, g.ld32(0x6BF888u));
    if (id == g.ld32(0x6BF888u))
    {
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, 0u);
        call(rdram, ctx, runtime, 0x165188u, {}); // CloseSlots_165188(self, 0)
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6BF880u));
    if (id != g.ld32(0x6BF880u))
        return finish();
    setReg(ctx, 2, g.ld32(self + 0x648Cu));
    setReg(ctx, 18, 0u);
    if (g.ld32(self + 0x648Cu) == 0)
        return finish();
    uint32_t key = self + 0x100Cu;
    for (uint32_t i = 0;;)
    {
        setReg(ctx, 16, key);
        setReg(ctx, 4, g.ld32(key));
        setReg(ctx, 5, 0u);
        bool forget = false;
        if (g.ld32(key) != 0)
        {
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 0u);
            call(rdram, ctx, runtime, 0x2018F0u, {}); // FindByKey16(key, 0, 0, 0)
            forget = reg64(ctx, 2) == 0;
        }
        if (forget)
        {
            setReg(ctx, 5, g.ld32(key));
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x162F50u, {}); // ForgetKey16(self, key)
        }
        setReg(ctx, 2, g.ld32(self + 0x648Cu));
        ++i;
        setReg(ctx, 18, i);
        key += 0x2Cu;
        const bool more = static_cast<uint64_t>(i) < sext(g.ld32(self + 0x648Cu));
        setReg(ctx, 2, more ? 1u : 0u);
        setReg(ctx, 16, key);
        if (!more)
            break;
    }
    finish();
}
