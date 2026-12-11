// 0x2BEC98 AddScaledVelocities (positions a0, velocities a1 low, list a1 high 32 bits, dt f12): the list is {u32 *indices, u32 count};
// for each index i, position[i] (32-byte entries, fields 0-2 and 4-6) += dt * velocity[i]. All six position fields are
// read before any is stored; each velocity field is read just before its store. The two register halves are spilled to
// a 0x20-byte stack frame, as the game does. v0 = the last velocity entry (or 0), f0 = the last dt * velocity
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BEC98, AddScaledVelocities, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t positions = arg(ctx, 0), velocities = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(reg64(ctx, 5) >> 32);
    const float dt = farg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st64(frame.at(0x10), reg64(ctx, 5));
    g.st64(frame.at(0x00), reg64(ctx, 4));
    uint32_t lastVel = g.ld32(list + 4);
    if (lastVel != 0)
    {
        static const uint32_t kField[6] = {0x0, 0x4, 0x8, 0x10, 0x14, 0x18};
        uint32_t i = 0, count;
        do
        {
            const uint32_t entry = g.ld32(g.ld32(list) + i * 4) << 5;
            ++i;
            count = g.ld32(list + 4);
            const uint32_t vel = velocities + entry, pos = positions + entry;
            float p[6];
            for (int k = 0; k < 6; ++k)
                p[k] = g.ldf(pos + kField[k]);
            for (int k = 0; k < 6; ++k)
            {
                ctx->f[0] = mul_s(dt, g.ldf(vel + kField[k]));
                g.stf(pos + kField[k], add_s(p[k], ctx->f[0]));
            }
            lastVel = vel;
        } while (i != count);
    }
    ret(ctx, lastVel);
}
