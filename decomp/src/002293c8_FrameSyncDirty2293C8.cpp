// 0x2293C8 FrameSyncDirty(frame): by the dirty flags in byte +3. Bit 0 (hierarchy dirty): when bit 2 is set too,
// first copies the modelling matrix (+0x10..+0x4F) over the LTM (+0x50); then calls every object's sync callback
// on the frame's object list (+0x90; object = link - 8, callback at object+0x10) and updates the children
// (0x229278(child +0x98, bit 2)). Otherwise just runs the callbacks and 0x229340(child +0x98). Keeps only the
// high nibble of the flags; returns it.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2293C8, FrameSyncDirty2293C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    const uint32_t flags = g.ld8(frame + 3u);
    const uint32_t keepLtm = flags & 4u;
    const uint32_t head = frame + 0x90u;
    const auto syncObjects = [&] {
        for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link)) {
            const uint32_t object = link - 8u;
            call(rdram, ctx, runtime, g.ld32(object + 0x10u), {object});
        }
    };
    if (flags & 1u) {
        if (keepLtm != 0) {
            for (uint32_t i = 0; i < 0x40u; i += 0x10u)
                WRITE128((frame + 0x50u + i) & ~0xFu, READ128((frame + 0x10u + i) & ~0xFu));
        }
        syncObjects();
        call(rdram, ctx, runtime, 0x229278u, {g.ld32(frame + 0x98u), keepLtm});
    } else {
        syncObjects();
        call(rdram, ctx, runtime, 0x229340u, {g.ld32(frame + 0x98u)});
    }
    g.st8(frame + 3u, static_cast<uint8_t>(flags & 0xF0u));
    return ret(ctx, flags & 0xF0u);
}
