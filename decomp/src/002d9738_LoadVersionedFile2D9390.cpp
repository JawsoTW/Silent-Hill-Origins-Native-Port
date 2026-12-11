// 0x2D9738 LoadVersionedFile2D9390 (name): opens name with 0x249C28(name, 1, &info, &version) (a 0x40-byte stack frame); 0 unless that works and the
// version is 0x35000 ... 0x37002; then 0x30D060(&info, name, 1) and returns the value 0x2D9390(&info, &value) gives, or 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D9738, LoadVersionedFile2D9390, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t name = arg(ctx, 0), info = frame.at(0);
    jal(rdram, ctx, runtime, 0x249C28u, {name, 1u, frame.at(0x10), frame.at(0x14)});
    const uint32_t version = g.ld32(frame.at(0x14));
    if (reg64(ctx, 2) == 0 || !(version - 0x35000u < 0x2003u))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30D060u, {info, name, 1u});
    jal(rdram, ctx, runtime, 0x2D9390u, {info, frame.at(0x18)});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t value = g.ld32(frame.at(0x18));
    ret(ctx, ok != 0 ? value : 0u);
}
