// 0x2E8A50 StartLink2E8A50 (hook, hookArg, priority): starts the link to the other processor. Keeps the hook / its argument (gp-0x73A4 /
// gp-0x739C), 0x3211B0(0x321210(), 0x32) at gp-0x73AC, clears gp-0x7390 / gp-0x738C, makes two semaphores (0x3120A0 at
// gp-0x6F88 / gp-0x6F84) and a thread (0x3120E8 on 0x708BC0, entry 0x2E9220, the priority, 0x800 bytes of stack at
// 0x708C00) that it starts (0x3121C8); a failure undoes what was made (0x312048 / 0x321330) and returns 0. Then it sends
// command 1 (0x2E8E00) and waits up to 600 rounds (0x3215A0(0), 0x294D28(0)) for the answer word gp-0x7394, which must be
// 0x116, then command 2 and the same wait on gp-0x7398. Returns 1; a timeout or a wrong answer ends with 0x2E9110 and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E8A50, StartLink2E8A50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), priority = arg(ctx, 2);
    const uint32_t semA = gp - 0x6F88, semB = gp - 0x6F84, answer1 = gp - 0x7394, answer2 = gp - 0x7398;
    g.st32(gp - 0x73A4, arg(ctx, 0));
    g.st32(gp - 0x739C, arg(ctx, 1));
    const uint32_t state = jal(rdram, ctx, runtime, 0x321210u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x3211B0u, {state, 0x32});
    g.st32(gp - 0x7390, 0);
    g.st32(gp - 0x73AC, r);
    g.st32(gp - 0x738C, 0);
    if (jal(rdram, ctx, runtime, 0x3120A0u, {semA, 0, 0x80}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x3120A0u, {semB, 1, 0x80}) == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semA)});
        ret(ctx, 0);
        return;
    }
    const uint32_t thread = 0x708BC0u;
    g.st32(thread + 0x10, 0x708C00u);
    bool ok = jal(rdram, ctx, runtime, 0x3120E8u, {thread, 0x2E9220u, priority, 0x800}) != 0;
    if (ok && jal(rdram, ctx, runtime, 0x3121C8u, {thread, 0}) == 0)
    {
        jal(rdram, ctx, runtime, 0x312048u, {thread});
        ok = false;
    }
    if (!ok)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semB)});
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semA)});
        ret(ctx, 0);
        return;
    }
    // sends a command and waits up to 600 rounds for its answer word; true when it came
    auto command = [&](uint32_t cmd, uint32_t word) {
        g.st32(word, 0);
        jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, cmd, 0, 0, 0, 0});
        uint32_t rounds = 0;
        while (g.ld32(word) == 0)
        {
            jal(rdram, ctx, runtime, 0x3215A0u, {0});
            ++rounds;
            jal(rdram, ctx, runtime, 0x294D28u, {0});
            if (g.ld32(word) != 0 || rounds >= 600)
                break;
        }
        return rounds != 600;
    };
    g.st32(gp - 0x73A8, 1);
    if (!command(1, answer1))
    {
        jal(rdram, ctx, runtime, 0x2E9110u);
        ret(ctx, 0);
        return;
    }
    if (g.ld32(answer1) != 0x116)
    {
        jal(rdram, ctx, runtime, 0x2E9110u, {0});
        ret(ctx, 0);
        return;
    }
    if (!command(2, answer2))
    {
        jal(rdram, ctx, runtime, 0x2E9110u);
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
