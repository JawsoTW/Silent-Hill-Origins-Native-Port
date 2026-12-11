// 0x1D9A00 RefreshModels_1D9A00(): three passes over the model list headed at 0x6F8CB0 (state at +8, owner +0xC,
// model +0x10): state 3 entries free their model (0x1D9448), are unlinked and pushed on the free list at 0x338298;
// state 2 entries whose owner's file 0x317470(+0x40, 0x6A1A68) changed free the model and go back to state 1 with
// none; state 1 entries with an owner open its file (0x205110(+0x40, 0, 1)), set its size 0x24D880(file, +0x48),
// build the model 0x1DA278(owner, file), and when that worked prepare it (0x1D94D0) and go to state 2 with it, then
// close the file (0x205F98). Ends with 0x2DC608().
// The function list runs this entry on into the next functions; only this first function is written here.
// The game keeps its list cursors in stack words (sp+0 .. sp+0x40); they are kept here too.
// Pass 1: drop the entries marked for removal.
// Pass 2: entries whose source file changed lose their model.
// Pass 3: entries waiting for a model build one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9A00, RefreshModels_1D9A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xD0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    const uint32_t headPtr = 0x6F8CB0u, freeList = 0x338290u + 8u;
    uint32_t head = g.ld32(headPtr);
    uint32_t node = g.ld32(head);
    g.st32(f.at(0x10u), head);
    g.st32(f.at(0x0u), node);
    setReg(ctx, 4, node);
    while (node != head)
    {
        setReg(ctx, 4, node + 8u);
        if (g.ld32(node + 8u) == 3)
        {
            call(rdram, ctx, runtime, 0x1D9448u, {g.ld32(node + 0x10u)});
            g.st32(f.at(0x20u), node);
            const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
            setReg(ctx, 5, next);
            g.st32(prev, next);
            g.st32(next + 4u, prev);
            g.st32(node, g.ld32(freeList));
            g.st32(freeList, node);
            setReg(ctx, 4, node);
            node = next;
        }
        else
            node = g.ld32(node);
        g.st32(f.at(0x0u), node);
        head = g.ld32(headPtr);
        g.st32(f.at(0x10u), head);
    }
    head = g.ld32(headPtr);
    node = g.ld32(head);
    g.st32(f.at(0x30u), head);
    g.st32(f.at(0x10u), node);
    while (node != head)
    {
        if (g.ld32(node + 8u) == 2)
        {
            const uint32_t file = call(rdram, ctx, runtime, 0x317470u, {g.ld32(g.ld32(node + 0xCu) + 0x40u), 0x6A1A68u});
            const uint32_t current = g.ld32(g.ld32(node + 0xCu) + 0x40u);
            setReg(ctx, 4, current);
            if (file != current)
            {
                call(rdram, ctx, runtime, 0x1D9448u, {g.ld32(node + 0x10u)});
                g.st32(node + 8u, 1);
                g.st32(node + 0x10u, 0);
            }
        }
        node = g.ld32(node);
        head = g.ld32(headPtr);
        setReg(ctx, 4, head);
        g.st32(f.at(0x30u), head);
        g.st32(f.at(0x10u), node);
    }
    head = g.ld32(headPtr);
    node = g.ld32(head);
    g.st32(f.at(0x40u), head);
    g.st32(f.at(0x30u), node);
    while (node != head)
    {
        if (g.ld32(node + 8u) == 1)
        {
            setReg(ctx, 5, 0);
            const uint32_t owner = g.ld32(node + 0xCu);
            if (owner != 0)
            {
                const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {g.ld32(owner + 0x40u), 0, 1});
                if (file != 0)
                {
                    call(rdram, ctx, runtime, 0x24D880u, {file, g.ld32(g.ld32(node + 0xCu) + 0x48u)});
                    const uint32_t model = call(rdram, ctx, runtime, 0x1DA278u, {g.ld32(node + 0xCu), file});
                    if (model != 0)
                    {
                        call(rdram, ctx, runtime, 0x1D94D0u, {model});
                        g.st32(node + 8u, 2);
                        g.st32(node + 0x10u, model);
                    }
                    call(rdram, ctx, runtime, 0x205F98u, {file});
                }
            }
        }
        node = g.ld32(node);
        head = g.ld32(headPtr);
        setReg(ctx, 4, head);
        g.st32(f.at(0x40u), head);
        g.st32(f.at(0x30u), node);
    }
    call(rdram, ctx, runtime, 0x2DC608u, {});
    retVoid(ctx);
}
