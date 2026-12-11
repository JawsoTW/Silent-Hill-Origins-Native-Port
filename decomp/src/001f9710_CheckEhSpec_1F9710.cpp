// 0x1F9710 CheckEhSpec_1F9710(count, typeList): the exception-specification check (__check_eh_spec). Takes the current
// exception record (*0x1F8510()). If any of the count types at typeList matches it (0x1FB278(type, rec+0xC, rec+8)), it
// clears the handler flag (0x1F96E0) and rethrows (0x1F8FC8). Otherwise it calls unexpected (0x1F9438) and throws; if
// the record changed (0x1F9498) the new one is checked the same way. Last it checks the list against bad_exception's type
// (0x1F9A70); a match throws a new bad_exception (vtable 0x6A2CE0, pushed with 0x1F9588(exc, type, 0x1F9A28)), and no
// match calls terminate (0x1F93F0).
// Copied exactly, quirks included: in the first two loops a matching entry does not count down, so only a throw that
// never returns ends them; after a bad_exception throw the loop carries on with s0 = the exception pointer.
// The landing pads at 0x1F98A4 (0x1F9618(s4), then 0x1F8FC8) and 0x1F98B4 (back to 0x1F9788) are only reached by the
// unwinder setting pc, so they are not part of this C.
// 0x80-byte frame: +0 the vtable word, s0 +0x10, s1 +0x20, s2 +0x30, s3 +0x40, s4 +0x50, s5 +0x60, ra +0x70.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md) (also with JUMPOUT_NORET="-0x1F9438 -0x1F8FC8" to reach the later loops): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9710, CheckEhSpec_1F9710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x80u; // no Frame: never popped
    setReg(ctx, 29, sp);
    g.st64(sp + 0x60u, reg64(ctx, 21));
    g.st64(sp + 0x40u, reg64(ctx, 19));
    const uint32_t list = reg(ctx, 5);
    const int32_t count = (int32_t)reg(ctx, 4);
    setReg(ctx, 21, list);
    g.st64(sp + 0x30u, reg64(ctx, 18));
    setReg(ctx, 19, (uint32_t)count);
    g.st64(sp + 0x70u, reg64(ctx, 31));
    g.st64(sp + 0x50u, reg64(ctx, 20));
    g.st64(sp + 0x20u, reg64(ctx, 17));
    g.st64(sp + 0x10u, reg64(ctx, 16));

    uint32_t rec = g.ld32(call(rdram, ctx, runtime, 0x1F8510u));
    setReg(ctx, 18, rec);

    // Loop A: does the exception match an allowed type?
    if (count > 0)
    {
        uint32_t entry = list;
        uint32_t left = (uint32_t)count;
        do
        {
            setReg(ctx, 17, entry);
            setReg(ctx, 16, left);
            const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                      {g.ld32(entry), g.ld32(rec + 0xCu), g.ld32(rec + 8u)});
            if (hit == 0u)
                left--;
            else
            {
                call(rdram, ctx, runtime, 0x1F96E0u);
                call(rdram, ctx, runtime, 0x1F8FC8u); // rethrow: never comes back
            }
            entry += 4u;
        } while (left != 0u);
        setReg(ctx, 17, entry);
        setReg(ctx, 16, left);
    }

    call(rdram, ctx, runtime, 0x1F9438u); // unexpected
    call(rdram, ctx, runtime, 0x1F8FC8u);
    const uint32_t now = call(rdram, ctx, runtime, 0x1F9498u);
    setReg(ctx, 20, now);
    if (rec != now)
    {
        rec = now;
        setReg(ctx, 18, rec);
        // Loop B: the same check on the new record.
        if (count > 0)
        {
            uint32_t entry = list;
            uint32_t left = (uint32_t)count;
            do
            {
                setReg(ctx, 17, entry);
                setReg(ctx, 16, left);
                const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                          {g.ld32(entry), g.ld32(now + 0xCu), g.ld32(now + 8u)});
                if (hit == 0u)
                    left--;
                else
                {
                    call(rdram, ctx, runtime, 0x1F96E0u);
                    call(rdram, ctx, runtime, 0x1F8FC8u);
                }
                entry += 4u;
            } while (left != 0u);
        }
    }

    // Loop C: is bad_exception allowed?
    uint32_t badType = call(rdram, ctx, runtime, 0x1F9A70u);
    uint32_t i = 0u; // s0
    uint32_t s2 = rec;
    setReg(ctx, 16, i);
    setReg(ctx, 17, badType);
    if (count <= 0)
        goto noMatch;

loopC:
    {
        const uint32_t hit = call(rdram, ctx, runtime, 0x1FB278u,
                                  {g.ld32(list + (i << 2)), badType, g.ld32(s2 + 8u)});
        if (hit == 0u)
            goto next;
        s2 = 0x6A0000u;
        badType = 0x6A2CE0u;
        setReg(ctx, 18, s2);
        setReg(ctx, 17, badType);
        g.st32(sp, badType);
        i = call(rdram, ctx, runtime, 0x1F94D0u, {4u}); // allocate the bad_exception
        setReg(ctx, 16, i);
        g.st32(i, badType);
        goto pushAndThrow;
    }

throwAgain:
    call(rdram, ctx, runtime, 0x1F8FC8u);
pushAndThrow:
    {
        g.st32(sp, s2 + 0x2CF8u);
        const uint32_t vtable = g.ld32(i);
        setReg(ctx, 3, vtable);
        const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
        call(rdram, ctx, runtime, 0x1F9588u, {i, type, 0x1F9A28u}); // push the exception
        call(rdram, ctx, runtime, 0x1F8FC8u);                        // throw: never comes back
    }
next:
    i++;
    setReg(ctx, 16, i);
    setReg(ctx, 2, i << 2); // the branch's delay slot (sll v0, s0, 2) runs either way
    if ((int32_t)i < count)
        goto loopC;

noMatch:
    call(rdram, ctx, runtime, 0x1F93F0u); // terminate
    call(rdram, ctx, runtime, 0x1F8FC8u);
    g.st32(sp, s2 + 0x2CF8u);
    goto throwAgain;
}
