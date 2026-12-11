// 0x1B0B70 HandleMessage_1B0B70(obj, msg): a screen's message handler, by the message id msg+0 (data = msg+4):
//  - the ticks *0x6F8880 / *0x6F8898: the frame value data+4 goes to +0x138 (with data). On the late tick, with a
//    part +0x158 and the pause bit 1 clear (0x1D8188(1)), 0x136EB0(f12 = data+4) runs. Then unless closing (+0x218):
//    a2 = 0x137A60(data+0x14) when that is set (else 1); one queued command is taken from the ring +0x18 {buf, size,
//    count, first}, run (0x1B0540) and freed; the part +0x158 gets the tick (method +0x24) when +0x154 is set and the
//    mode +0x150 is not 0x1B. When a refresh is due (+0x1C) and the game is not busy (0x1EF8E0), the 64 flags +0xF8
//    are set to 1 and the screen opens or closes by +0x20 / +0x24: closing (+0x20 and +0x24) runs 0x1AFB78(obj, 0,
//    1); opening (+0x20 only) subscribes to the draw *0x6F8918 (0x1FF260 order 10) and *0x6F8910 (order 0x7D00) and,
//    unless the mode is 3, calls 0x17BB88(*0x33870C, 0) and 0x1D81A0(3, 1). Both fade (0x1EFD78(*0x6B4120, 0, 0, 0,
//    f12 = 2.5)), clear +0x20 and the flags, and set +0x1C again. With +0x24 alone it is just cleared.
//    While closing and not busy: a pending part call (+0x21C) runs method +0x2C of +0x224 with +0x220 and then
//    0x1B2980(obj); else +0x218 is cleared and the flags set to 1.
//  - the draw *0x6F8918 (with data): 0x1B1058(obj, data+0xC, f12 = data+4).
//  - *0x6F8910 (with data): method +0x1C of the part +0x158 with data+0xC.
//  - *0x6CBCF0 / *0x6CBCF8: +0x240 = 1 / 0.
//  - *0x6B4710 / *0x6B4718: the command 0x30 / 0x31 (a new 12-byte {kind, 0, 0}, 0x2023C0(0xC, 2)) is queued on the
//    ring +0x18, freed again when the ring is full (and kept when there is no ring).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B0B70, HandleMessage_1B0B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    constexpr uint32_t kTick = 0x6F8880u, kLateTick = 0x6F8898u, kDraw = 0x6F8918u, kDraw2 = 0x6F8910u;
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id); // a2 (the game keeps the id there)

    // a part's virtual method (this adjusted by the short before it), with a1 and a2 = the part
    auto partCall = [&](uint32_t part, uint32_t slot, uint32_t a1) {
        const uint32_t vt = g.ld32(part + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + slot + 4u),
             {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + slot))), a1, part});
    };
    auto setFlags = [&](uint32_t to) { call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, to, 0x40u}); }; // memset
    auto fade = [&] {
        ctx->f[12] = 2.5f;
        call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0u, 0u, 0u});
    };
    // the ring {buf +0, size +4, count +8, first +0xC} of command pointers
    auto queue = [&](uint32_t kind) {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
        const uint32_t ring = g.ld32(obj + 0x18u);
        g.st32(node, kind);
        g.st32(node + 4u, 0);
        g.st32(node + 8u, 0);
        setReg(ctx, 2, node);
        if (ring == 0)
            return retVoid(ctx); // (the command is kept)
        const uint32_t count = g.ld32(ring + 8u), size = g.ld32(ring + 4u);
        if (count == size)
        {
            // registers the game has here (the free sees them)
            setReg(ctx, 6, ring);
            setReg(ctx, 7, node);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, node);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // operator delete
            return retVoid(ctx);
        }
        int32_t at = static_cast<int32_t>(g.ld32(ring + 0xCu) + count);
        if (!(at < static_cast<int32_t>(size)))
            at -= static_cast<int32_t>(size);
        const uint32_t slot = g.ld32(ring) + static_cast<uint32_t>(at) * 4u;
        g.st32(slot, node);
        g.st32(ring + 8u, g.ld32(ring + 8u) + 1);
        ret(ctx, slot);
    };

    if (id == g.ld32(kTick) || id == g.ld32(kLateTick))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data != 0)
        {
            ctx->f[0] = g.ldf(data + 4u);
            g.stf(obj + 0x138u, ctx->f[0]);
        }
        if (g.ld32(msg) == g.ld32(kLateTick) && g.ld32(obj + 0x158u) != 0 &&
            call(rdram, ctx, runtime, 0x1D8188u, {1u}) == 0)
        {
            ctx->f[12] = g.ldf(data + 4u);
            call(rdram, ctx, runtime, 0x136EB0u);
        }
        if (g.ld32(obj + 0x218u) != 0)
        {
            // closing
            if (const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u))
                return ret(ctx, busy);
            if (g.ld32(obj + 0x21Cu) != 0)
            {
                partCall(g.ld32(obj + 0x224u), 0x28u, g.ld32(obj + 0x220u));
                g.st32(obj + 0x21Cu, 0);
                call(rdram, ctx, runtime, 0x1B2980u, {obj});
                return retVoid(ctx);
            }
            g.st32(obj + 0x218u, 0);
            setFlags(1);
            return retVoid(ctx);
        }

        const uint32_t source = g.ld32(data + 0x14u);
        setReg(ctx, 6, 1);
        if (source != 0)
            setReg(ctx, 6, call(rdram, ctx, runtime, 0x137A60u, {source}));
        // take one queued command and run it
        const uint32_t ring = g.ld32(obj + 0x18u);
        const int32_t count = static_cast<int32_t>(g.ld32(ring + 8u));
        setReg(ctx, 4, static_cast<uint32_t>(count)); // a0 / a1 / a3 as the game has them
        setReg(ctx, 5, ring);
        setReg(ctx, 7, ring);
        if (count > 0)
        {
            const uint32_t command = g.ld32(g.ld32(ring) + g.ld32(ring + 0xCu) * 4u);
            if (1 < count)
            {
                const int32_t size = static_cast<int32_t>(g.ld32(ring + 4u));
                const int32_t next = static_cast<int32_t>(g.ld32(ring + 0xCu)) + 1;
                setReg(ctx, 4, static_cast<uint32_t>(size));
                g.st32(ring + 0xCu, static_cast<uint32_t>(next));
                if (!(next < size))
                    g.st32(ring + 0xCu, static_cast<uint32_t>(next - size));
                g.st32(ring + 8u, g.ld32(ring + 8u) - 1);
            }
            else
            {
                g.st32(ring + 8u, 0);
                g.st32(ring + 0xCu, 0);
            }
            if (command != 0)
            {
                call(rdram, ctx, runtime, 0x1B0540u, {obj, command});
                call(rdram, ctx, runtime, 0x2022E0u, {command}); // operator delete
            }
        }
        if (data != 0 && g.ld32(obj + 0x154u) != 0)
        {
            setReg(ctx, 5, data);
            if (g.ld32(obj + 0x150u) != 0x1Bu)
                partCall(g.ld32(obj + 0x158u), 0x20u, data);
        }
        if (g.ld32(obj + 0x1Cu) == 0)
            return ret(ctx, 0);
        if (const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u))
            return ret(ctx, busy);
        g.st32(obj + 0x1Cu, 0);
        setFlags(1);
        const uint32_t opening = g.ld32(obj + 0x20u), closing = g.ld32(obj + 0x24u);
        if (opening == 0)
        {
            if (closing != 0)
                g.st32(obj + 0x24u, 0);
            return ret(ctx, closing);
        }
        if (closing != 0)
        {
            call(rdram, ctx, runtime, 0x1AFB78u, {obj, 0u, 1u});
            fade();
            g.st32(obj + 0x20u, 0);
            setFlags(0);
            g.st32(obj + 0x24u, 0);
            g.st32(obj + 0x1Cu, 1);
            return retVoid(ctx);
        }
        call(rdram, ctx, runtime, 0x1FF260u, {obj, kDraw, 0u, 0xAu});
        call(rdram, ctx, runtime, 0x1FF260u, {obj, kDraw2, 0u, 0x7D00u});
        fade();
        g.st32(obj + 0x20u, 0);
        setFlags(0);
        g.st32(obj + 0x1Cu, 1);
        if (g.ld32(obj + 0x150u) == 3)
            return ret(ctx, 1);
        call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0u});
        call(rdram, ctx, runtime, 0x1D81A0u, {3u, 1u});
        return retVoid(ctx);
    }
    if (id == g.ld32(kDraw))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, 0);
        ctx->f[12] = g.ldf(data + 4u);
        call(rdram, ctx, runtime, 0x1B1058u, {obj, g.ld32(data + 0xCu)});
        return retVoid(ctx);
    }
    if (id == g.ld32(kDraw2))
    {
        const uint32_t data = g.ld32(msg + 4u);
        if (data == 0)
            return ret(ctx, 0);
        partCall(g.ld32(obj + 0x158u), 0x18u, g.ld32(data + 0xCu));
        return retVoid(ctx);
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        g.st32(obj + 0x240u, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6CBCF8u))
    {
        g.st32(obj + 0x240u, 0);
        return ret(ctx, 0x6B0000u); // v0: the address half the game loads for the next compare (delay slot)
    }
    if (id == g.ld32(0x6B4710u))
        return queue(0x30u);
    if (id == g.ld32(0x6B4718u))
        return queue(0x31u);
    ret(ctx, 0x6B0000u); // v0: the address half the game loaded for the compare
}
