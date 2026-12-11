// 0x1D5280 StepSaveMenu_1D5280(menu, mode, request): a negative request carries a message code in its low 16 bits.
// It sets the busy flag 0x339B8C and runs the menu action for the code through 0x1D5578: 0x02 -> 9, 0x11 -> 7,
// 0x13 -> 2 (and clears the busy flag), 0x16 / 0x6F -> 6, 0x1C -> 10, 0x2F -> 3, 0x9001 / 0x9002 -> 5, 0x9003 -> 4
// when 0x339B88 is set (also setting 0x339B90); 0x86 only clears the busy flag. Any code but 0 ends there (v0 keeps
// what the compare chain left). Otherwise, with mode 2 it sets 0x339B88; when +0x90 is set it marks entry 0x15
// (0x1D6228) as shown, runs the menu's two handlers +0x94 / +0x98 (0x1D65A8 / 0x1D65B8), clears +0x90 and returns 1.
// Without it, it steps the cursor +0x8C through the +0x88 entries of 0x98 bytes at +0x84 (stopping at a type 0x16
// entry); after the last one it runs action 13, the two handlers, and empties the list.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5280, StepSaveMenu_1D5280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), mode = arg(ctx, 1);
    const int32_t request = static_cast<int32_t>(arg(ctx, 2));
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t slots[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    auto action = [&](uint32_t what) { call(rdram, ctx, runtime, 0x1D5578u, {menu, what}); };
    if (request < 0)
    {
        const uint32_t code = static_cast<uint32_t>(request) & 0xFFFFu;
        g.st32(0x339B8Cu, 1);
        switch (code)
        {
        case 0x02u: action(9); break;
        case 0x11u: action(7); break;
        case 0x13u: action(2); g.st32(0x339B8Cu, 0); break;
        case 0x16u: case 0x6Fu: action(6); break;
        case 0x1Cu: action(10); break;
        case 0x2Fu: action(3); break;
        case 0x9001u: case 0x9002u: action(5); break;
        case 0x86u: setReg(ctx, 2, 0x86u); g.st32(0x339B8Cu, 0); break;
        case 0x9003u:
            if (g.ld32(0x339B88u) != 0)
            {
                g.st32(0x339B90u, 1);
                action(4);
            }
            else
                setReg(ctx, 2, 0x340000u);
            break;
        default: // v0 keeps the last constant of the compare chain
            if (code < 0x11u) setReg(ctx, 2, 2);
            else if (code < 0x16u) setReg(ctx, 2, 0x13u);
            else if (code < 0x30u) setReg(ctx, 2, 0x1Cu);
            else if (code <= 0x8000u) setReg(ctx, 2, 0x86u);
            else if (code <= 0x8004u) setReg(ctx, 2, 0x6Fu);
            else if (code < 0x9001u) setReg(ctx, 2, 0x9001u);
            else setReg(ctx, 2, 0x340000u);
            break;
        }
        if (code != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    if (mode == 2)
        g.st32(0x339B88u, 1);
    if (g.ld32(menu + 0x90u) != 0)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x1D6228u, {menu, 0x15u, 0});
        setReg(ctx, 2, 1);
        if (entry != 0)
            g.st32(entry + 0x94u, 1);
        if (const uint32_t handler = g.ld32(menu + 0x94u); handler != 0)
            call(rdram, ctx, runtime, 0x1D65A8u, {menu, handler});
        if (const uint32_t handler = g.ld32(menu + 0x98u); handler != 0)
            call(rdram, ctx, runtime, 0x1D65B8u, {menu, handler});
        g.st32(menu + 0x90u, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t cursor = g.ld32(menu + 0x8Cu);
    if (g.ld32(g.ld32(menu + 0x84u) + cursor * 0x98u) == 0x16u)
    {
        ret(ctx, cursor + 1u);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(menu + 0x88u));
    g.st32(menu + 0x8Cu, cursor + 1u);
    if (static_cast<int32_t>(cursor + 1u) < count)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 6, cursor); // a2 keeps the cursor
    action(0xDu);
    const uint32_t first = g.ld32(menu + 0x94u);
    g.st32(menu + 0x8Cu, 0);
    if (first != 0)
        call(rdram, ctx, runtime, 0x1D65A8u, {menu, first});
    if (const uint32_t handler = g.ld32(menu + 0x98u); handler != 0)
        call(rdram, ctx, runtime, 0x1D65B8u, {menu, handler});
    int32_t left = static_cast<int32_t>(g.ld32(menu + 0x88u));
    g.st32(menu + 0x90u, 0);
    for (int32_t i = 0; i < left; )
    {
        g.st32(g.ld32(menu + 0x84u) + static_cast<uint32_t>(i) * 0x98u + 0x94u, 0);
        ++i;
        left = static_cast<int32_t>(g.ld32(menu + 0x88u));
        if (i >= left)
        {
            left = 0;
            break;
        }
    }
    g.st32(menu + 0x88u, 0);
    ret(ctx, static_cast<uint32_t>(left)); // the loop test leaves 0, or the count when it was not above 0
}
