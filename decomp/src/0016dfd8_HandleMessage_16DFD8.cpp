// 0x16DFD8 HandleMessage_16DFD8(gate, msg): a gate trigger's message handler. After the base DoNothing_13C2F0, a
// position message (id = the object behind +0x44, position at msg+4 ->+4) measures the position against the gate's
// two planes (point +0x6C / normal +0x84 and point +0x78 / normal +0x90) and, when armed (+0xCC and +0x60), checks it
// lies inside the gate box around its part (GetPart40: half widths +0xB4 along normal +0x9C, +0xB8 along +0xA8).
// Inside, crossing plane 1 from in front to behind arms the back trigger (+0x68), else crossing plane 2 arms the
// front trigger (+0x64); an armed front trigger fires when plane 1 is crossed back (from behind to in front), sending
// the ref +0x48 through the vtable entry at +0x34 (+0x40 offset, +0x44 function), logging it and notifying what that
// leaves; the back trigger likewise on plane 2 with the ref +0x50. The plane distances are kept in +0x58 / +0x5C.
// Unarmed it only arms +0x60. Any message with id +0xBC sets +0xCC, one with id +0xC4 clears it. Returns +0xC4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16DFD8, HandleMessage_16DFD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gate = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t refPair = frame.at(0x50);
    call(rdram, ctx, runtime, 0x13C2F0u, {gate, msg}); // DoNothing_13C2F0

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / c.lt.s / c.le.s go through the recompiler's FPU helpers.
    // (pos - origin) . normal, leaving the last product in f0 as the game does
    const auto distance = [&](const float pos[3], const float origin[3], uint32_t normal) {
        const float x = mul_s(sub_s(pos[0], origin[0]), g.ldf(normal));
        const float y = mul_s(sub_s(pos[1], origin[1]), g.ldf(normal + 4));
        ctx->f[0] = mul_s(sub_s(pos[2], origin[2]), g.ldf(normal + 8));
        return add_s(add_s(x, y), ctx->f[0]);
    };
    const auto at = [&](uint32_t p, float v[3]) {
        for (uint32_t c = 0; c < 3; ++c)
            v[c] = g.ldf(p + 4 * c);
    };
    // sends the ref through the vtable entry, logs it and notifies what the entry leaves
    const auto fire = [&](uint32_t refField, uint32_t text) {
        g.st32(refPair, g.ld32(gate + refField));
        g.st32(refPair + 4, 0);
        const uint32_t vtable = g.ld32(gate + 0x34);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {gate + uint32_t(int32_t(int16_t(g.ld16(vtable + 0x40)))), refPair});
        const uint32_t ref = g.ld32(gate + refField);
        call(rdram, ctx, runtime, 0x1691F0u, {4, text, 0, ref != 0 ? g.ld32(ref + 0x14) : 0u}); // VarArgsStub1691F0
        const uint32_t left = g.ld32(refPair);
        if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
    };

    const uint32_t idObject = g.ld32(gate + 0x44);
    const uint32_t data = g.ld32(msg + 4);
    if (idObject != 0 && g.ld32(msg) == g.ld32(idObject) && data != 0)
    {
        float pos[3], origin[3];
        at(data + 4, pos);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {gate}); // GetPart40
        at(gate + 0x6C, origin);
        const float d1 = distance(pos, origin, gate + 0x84);
        at(gate + 0x78, origin);
        const float d2 = distance(pos, origin, gate + 0x90);
        [&] {
            if (g.ld32(gate + 0xCC) == 0 || g.ld32(gate + 0x60) == 0)
            {
                g.st32(gate + 0x60, 1);
                return;
            }
            float centre[3];
            at(part, centre);
            const float across = distance(pos, centre, gate + 0x9C);
            const float up = distance(pos, centre, gate + 0xA8);
            const float height = g.ldf(gate + 0xB8);
            if (!lt_s(up, height))
                return;
            ctx->f[0] = neg_s(height);
            if (!lt_s(ctx->f[0], up))
                return;
            const float width = g.ldf(gate + 0xB4);
            ctx->f[0] = width;
            if (!lt_s(across, width))
                return;
            ctx->f[0] = neg_s(width);
            if (!lt_s(ctx->f[0], across))
                return;

            ctx->f[0] = g.ldf(gate + 0x58);
            if (le_s(0.0f, ctx->f[0]) && lt_s(d1, 0.0f))
                g.st32(gate + 0x68, 1);
            else
            {
                ctx->f[0] = g.ldf(gate + 0x5C);
                if (le_s(0.0f, ctx->f[0]) && lt_s(d2, 0.0f))
                    g.st32(gate + 0x64, 1);
            }
            if (g.ld32(gate + 0x64) != 0)
            {
                ctx->f[0] = g.ldf(gate + 0x58);
                if (lt_s(ctx->f[0], 0.0f) && le_s(0.0f, d1))
                {
                    fire(0x48, 0x694E40u);
                    g.st32(gate + 0x64, 0);
                    return;
                }
            }
            if (g.ld32(gate + 0x68) == 0)
                return;
            ctx->f[0] = g.ldf(gate + 0x5C);
            if (!lt_s(ctx->f[0], 0.0f) || !le_s(0.0f, d2))
                return;
            fire(0x50, 0x694E68u);
            g.st32(gate + 0x68, 0);
        }();
        g.stf(gate + 0x58, d1);
        g.stf(gate + 0x5C, d2);
    }
    if (g.ld32(msg) == g.ld32(gate + 0xBC))
        g.st32(gate + 0xCC, 1);
    if (g.ld32(msg) == g.ld32(gate + 0xC4))
        g.st32(gate + 0xCC, 0);
    ret(ctx, g.ld32(gate + 0xC4));
}
