// 0x1F3BC8 HandleMenuInput_1F3BC8(menu, button, amount f12): menu {+0x14 current item, +0x18 / +0x1C float x / y,
// +0x24 active, +0x28 last repeat time per button}; item {+0x18 / +0x1C / +0x20 / +0x24 neighbours, +0x28 flag}.
// Nothing happens while the menu is inactive or for buttons outside 2..10 (a jump table at 0x6A2780).
// Button 2 calls 0x1F4388(menu) when amount is not 0; 3 / 4 move x / y by the whole part of amount * 4.
// Buttons 5 and 7..10 repeat: with amount 0 their repeat time is cleared, otherwise they act only once more than
// 150 ticks of 0x1D8F70() have passed since the last time. 5 calls 0x1F38D8(current item). 7 moves to +0x18 unless
// that is missing or the flag is set (the flag is then cleared). 8 moves to +0x1C when it exists and the flag is set,
// otherwise it sets the flag. 9 moves to +0x20, else +0x18, else stays. 10 moves to +0x1C when the flag is set, else
// to +0x24, else to the +0x24 of +0x18, else stays.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// the repeat check of buttons 5 and 7..10: true when the button acts now
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1F3BC8, HandleMenuInput_1F3BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kJumpTable = 0x6A2780u;
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const float amount = ctx->f[12];
    if (g.ld32(menu + 0x24u) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t key = button - 2u;
    if (key >= 9u)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, kJumpTable);
    setReg(ctx, 4, g.ld32(kJumpTable + key * 4u));
    auto repeatDue = [&]() -> bool
    {
        call(rdram, ctx, runtime, 0x1D8F70u, {});
        const uint32_t now = reg(ctx, 2);
        setReg(ctx, 5, now);
        ctx->f[0] = 0.0f;
        if (FPU_C_EQ_S(amount, 0.0f))
        {
            g.st32(menu + 0x28u + button * 4u, 0);
            setReg(ctx, 2, menu + button * 4u);
            return false;
        }
        const uint32_t slot = menu + 0x28u + button * 4u;
        const uint32_t elapsed = now - g.ld32(slot);
        setReg(ctx, 4, slot);
        setReg(ctx, 2, elapsed);
        if (static_cast<int32_t>(elapsed) > 150)
        {
            g.st32(slot, now);
            return true;
        }
        return false;
    };
    auto moveXY = [&](uint32_t off)
    {
        const float scaled = FPU_MUL_S(amount, 4.0f);
        const int32_t whole = cvtWS(scaled);
        ctx->f[0] = scaled;
        ctx->f[1] = static_cast<float>(whole);
        ctx->f[2] = FPU_SUB_S(g.ldf(menu + off), ctx->f[1]);
        g.stf(menu + off, ctx->f[2]);
        setReg(ctx, 2, static_cast<uint32_t>(whole));
    };
    switch (button)
    {
    case 2:
        ctx->f[0] = 0.0f;
        if (!FPU_C_EQ_S(amount, 0.0f))
            call(rdram, ctx, runtime, 0x1F4388u, {menu});
        break;
    case 3:
        moveXY(0x18u);
        break;
    case 4:
        moveXY(0x1Cu);
        break;
    case 5:
        if (repeatDue())
            call(rdram, ctx, runtime, 0x1F38D8u, {g.ld32(menu + 0x14u)});
        break;
    case 7:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t next = g.ld32(cur + 0x18u);
            setReg(ctx, 3, cur);
            setReg(ctx, 4, next);
            if (next != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag == 0)
                {
                    g.st32(menu + 0x14u, next);
                    break;
                }
            }
            g.st32(cur + 0x28u, 0);
            setReg(ctx, 4, cur);
            g.st32(menu + 0x14u, cur);
        }
        break;
    case 8:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t next = g.ld32(cur + 0x1Cu);
            setReg(ctx, 3, cur);
            setReg(ctx, 4, next);
            setReg(ctx, 2, 1);
            if (next != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag != 0)
                {
                    g.st32(menu + 0x14u, next);
                    break;
                }
                setReg(ctx, 2, 1);
            }
            setReg(ctx, 4, cur);
            g.st32(cur + 0x28u, 1);
            g.st32(menu + 0x14u, cur);
        }
        break;
    case 9:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t up = g.ld32(cur + 0x20u);
            setReg(ctx, 4, cur);
            setReg(ctx, 3, up);
            uint32_t to = up;
            if (up == 0)
            {
                const uint32_t next = g.ld32(cur + 0x18u);
                to = next != 0 ? next : cur;
            }
            setReg(ctx, 2, to);
            g.st32(menu + 0x14u, to);
        }
        break;
    case 10:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            setReg(ctx, 4, cur);
            uint32_t to = g.ld32(cur + 0x1Cu);
            if (to != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag == 0)
                    to = g.ld32(cur + 0x24u);
            }
            else
                to = g.ld32(cur + 0x24u);
            if (to == 0)
            {
                const uint32_t next = g.ld32(cur + 0x18u);
                setReg(ctx, 2, next);
                if (next != 0)
                    to = g.ld32(next + 0x24u);
                if (to == 0)
                    to = cur;
            }
            setReg(ctx, 3, to);
            g.st32(menu + 0x14u, to);
        }
        break;
    default: // 6
        break;
    }
    retVoid(ctx);
}
