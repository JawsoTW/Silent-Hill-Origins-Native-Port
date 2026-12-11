// 0x306990 PS2AllNodeBody (node, input): the PS2 "all in one" render node (RenderWare PS2All style). A 0xA0-byte state on the stack
// (+0 the node's data, +4 the mesh callbacks, +8 the input object, +0xC mesh header, +0x10 per-mesh slots, +0x14 mode,
// +0x20 1, +0x28..+0x2A flag bytes, +0x2C.. the current mesh) goes to the object callback (data +0x10: (state,
// &state+0x50 holder, 1, state+0x50)); 0 ends with 1. Then the upload header at 0x735650 / count 0x6B41C0: by the
// word at gp-0x6EB0: 0 starts a fresh one (count 2, gp-0x6EB4 = data +0x24), -1 clears it, -5 sets it to 4, others
// copy data +0x24's quadword +0x10 to the current header slot; all but 0 / -1 then write the head quadword (STCYCL 4,4;
// UNPACK of count << 16 | data +0x1C) and 0x242130 sends it. Per mesh: the instance callbacks come from the
// material's object (data +0x18 overriding, the engine default at +0x44 when none), the state's mesh fields are set,
// mode 1 skips straight to the render callback; else the mesh flags get bit 0, a cached slot runs the object's
// check callback (+0) or else all flags 0x7FFF9 are set, flags 0xE run the instance build (0x306DD8; 0 ends with 0),
// and a slot with a resource moves to the front of the engine's resource list; then the render (+0xC) and post-mesh
// (+0x10) callbacks; at the end the node's finish callback (data +0x14); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x306990, PS2AllNodeBody, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), input = arg(ctx, 1);
    const Frame frame(ctx, 0x150);
    const uint32_t st = frame.at(0);
    const uint32_t data = g.ld32(node + 0x14);
    const uint32_t engine = 0x730FC8u;
    g.st32(st + 4, 0);
    g.st32(st, data);
    const uint32_t object = g.ld32(input);
    g.st32(0x6B41BCu, 0x735660u);
    const uint32_t module = g.ld32(0x6B4190u) + engine;
    g.st32(st + 8, object);
    g.st8(st + 0x29, 0xFF);
    g.st32(st + 0x20, 1);
    g.st32(st + 0xA0, st + 0x50);
    g.st32(st + 0x14, 1);
    g.st32(st + 0x18, 0);
    g.st32(st + 0x1C, 0);
    g.st8(st + 0x28, 0);
    g.st8(st + 0x2A, 0);
    g.st32(st + 0x24, 0);
    g.st32(st + 0xC, 0);
    g.st32(st + 0x10, 0);
    g.st32(0x6B41C0u, 0);
    const uint32_t objectCallback = g.ld32(data + 0x10);
    const uint32_t defaultInstance = g.ld32(module + 0x44); // fp
    if (jal(rdram, ctx, runtime, objectCallback, {st, st + 0xA0, 1, st + 0x50}) == 0)
    {
        ret(ctx, 1);
        return;
    }
    // the upload header
    const uint32_t gp = reg(ctx, 28);
    uint32_t mode = g.ld32(gp - 0x6EB0);
    if (static_cast<int32_t>(g.ld32(st + 0x20)) >= 2)
    {
        g.st32(st + 0x24, 2);
        mode = g.ld32(0x6B41C0u);
    }
    bool writeHead = true;
    if (mode == 0)
    {
        const uint32_t first = g.ld32(data + 0x24);
        g.st32(0x6B41C0u, 2);
        g.st32(gp - 0x6EB4, first);
        writeHead = false;
    }
    else if (mode == 0xFFFFFFFFu)
    {
        g.st32(gp - 0x6EB0, 0);
        writeHead = false;
    }
    else if (mode == 0xFFFFFFFBu)
        g.st32(gp - 0x6EB0, 4);
    else
    {
        const uint32_t src = (g.ld32(data + 0x24) + 0x10) & ~15u, dst = g.ld32(0x6B41BCu) & ~15u; // lq / sq
        g.st64(dst, g.ld64(src));
        g.st64(dst + 8, g.ld64(src + 8));
        g.st32(0x6B41C0u, g.ld32(0x6B41C0u) + 1);
    }
    if (writeHead)
    {
        const uint32_t head = 0x735650u;
        const uint32_t count = g.ld32(0x6B41C0u);
        g.st32(0x6B41BCu, head);
        g.st32(0x6B41C0u, count + 1);
        const uint32_t unpack = (count << 16) | g.ld32(data + 0x1C) | 0x6C000000u;
        g.st64(head, 0);
        g.st64(head + 8, static_cast<uint64_t>(unpack) << 32 | 0x01000404u);
        setReg(ctx, 7, 0);    // a3
        setReg(ctx, 8, head); // t0
    }
    jal(rdram, ctx, runtime, 0x242130u, {g.ld32(st + 0xA0), g.ld32(0x6B41BCu), g.ld32(0x6B41C0u)});
    // the meshes
    const uint32_t header = g.ld32(st + 0xC);
    uint32_t slots = g.ld32(st + 0x10) + 4;
    uint32_t mesh = header + g.ld32(header + 0xC) + 0x10;
    uint32_t lastInstance = 0, callbacks = 0;
    if (g.ld16(header + 4) != 0)
        for (uint32_t i = 0;;)
        {
            setReg(ctx, 6, 0x6B3D60u); // a2
            const uint32_t defaultWord = g.ldu32(0x6B3D60u);
            g.stu32(st + 0x90, defaultWord);
            uint32_t instance = g.ld32(data + 0x18);
            if (instance == 0)
            {
                instance = g.ld32(g.ld32(mesh + 8) + 8);
                if (instance == 0)
                    instance = defaultInstance;
            }
            if (instance != lastInstance)
            {
                const uint32_t owner = g.ld32(instance + 8);
                lastInstance = instance;
                callbacks = g.ld32(owner + 0x14);
                g.st32(st + 4, callbacks);
            }
            g.st32(st + 0x2C, mesh);
            g.st32(st + 0x34, g.ld32(st + 0x14));
            g.st8(st + 0x2B, g.ld8(st + 0x28) & 0x1F);
            g.st32(st + 0x30, slots);
            g.st32(st + 0x38, 0);
            g.st32(st + 0x3C, g.ld32(mesh + 8) + 0xC);
            g.st32(st + 0x40, g.ld32(g.ld32(mesh + 8)));
            g.stu32(st + 0x44, g.ldu32(st + 0x90));
            if (g.ld8(st + 0x2A) != 0)
            {
                const uint32_t word = g.ldu32(g.ld32(mesh + 8) + 4);
                g.stu32(st + 0x44, word);
                setReg(ctx, 6, word); // a2
            }
            if (g.ld32(st + 0x14) != 1)
            {
                const uint32_t flags = g.ld32(st + 0x34) | 1;
                g.st32(st + 0x34, flags);
                setReg(ctx, 5, flags); // a1
                if (g.ld32(g.ld32(st + 0x30)) != 0)
                {
                    const uint32_t check = g.ld32(g.ld32(st + 4));
                    if (check != 0)
                        jal(rdram, ctx, runtime, check, {st});
                }
                else
                    g.st32(st + 0x34, flags | 0x7FFF8u);
                if ((g.ld32(st + 0x34) & 0xE) != 0 && jal(rdram, ctx, runtime, 0x306DD8u, {st}) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                // a slot holding a resource moves it to the front of the engine's resource list (module +0x24)
                if (g.ld32(g.ld32(g.ld32(st + 0x30))) != 0)
                {
                    auto slot = [&] { return g.ld32(g.ld32(st + 0x30)); };
                    auto list = [&] { return g.ld32(g.ld32(0x6B4198u) + engine + 0x24); };
                    const uint32_t s0 = slot();
                    g.st32(g.ld32(s0 + 4), g.ld32(s0));
                    {
                        const uint32_t s = slot();
                        g.st32(g.ld32(s) + 4, g.ld32(s + 4));
                    }
                    g.st32(slot(), g.ld32(list()));
                    g.st32(slot() + 4, list());
                    g.st32(g.ld32(list()) + 4, slot());
                    g.st32(list(), slot());
                    setReg(ctx, 5, g.ld32(st + 0x30)); // a1, a2: the last loads
                    setReg(ctx, 6, g.ld32(st + 0x30));
                }
            }
            const uint32_t render = g.ld32(g.ld32(st + 4) + 0xC);
            mesh += 0xC;
            jal(rdram, ctx, runtime, render, {st});
            if (const uint32_t post = g.ld32(callbacks + 0x10); post != 0)
                jal(rdram, ctx, runtime, post, {st});
            ++i;
            slots += 4;
            if (i >= g.ld16(header + 4))
                break;
        }
    if (const uint32_t finish = g.ld32(data + 0x14); finish != 0)
        jal(rdram, ctx, runtime, finish, {st});
    ret(ctx, 1);
}
