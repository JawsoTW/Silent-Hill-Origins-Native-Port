// 0x2076F8 StartDecompress(cinfo): libjpeg jpeg_start_decompress. From DSTATE_READY (0xCA) the master controller
// is made (CreateHandlers1A4_20B0E0); a buffered image goes to 0xCF and returns 1, else to DSTATE_PRELOAD (0xCB).
// In 0xCB a multi-scan file is read in (input controller +0x1B4: +0 consume_input, +0x10 has_multiple_scans) with
// the progress monitor (+8: {+0 fn, +8 pass_counter, +0x10 pass_limit}, 64-bit) told, until it ends (2) or suspends
// (returns 0); the output scan is the input scan (+0x98 = +0x90). A state other than 0xCB / 0xCC is error 0x14
// (bad state). Then OutputPassSetup_207968, whose answer is returned.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2076F8, StartDecompress, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    if (g.ld32(cinfo + 0x14u) == 0xCAu)
    {
        call(rdram, ctx, runtime, 0x20B0E0u, {cinfo}); // jinit_master_decompress
        if (g.ld32(cinfo + 0x40u) != 0)
        {
            g.st32(cinfo + 0x14u, 0xCFu);
            ret(ctx, 1u);
            return;
        }
        g.st32(cinfo + 0x14u, 0xCBu);
    }

    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state == 0xCBu)
    {
        if (g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) != 0)
        {
            uint32_t progress = g.ld32(cinfo + 8u);
            for (;;)
            {
                if (progress != 0)
                    call(rdram, ctx, runtime, g.ld32(progress), {cinfo}); // progress_monitor
                const uint32_t input = g.ld32(cinfo + 0x1B4u);
                const uint32_t fn = g.ld32(input);
                setReg(ctx, 3, input);
                const uint32_t code = call(rdram, ctx, runtime, fn, {cinfo}); // consume_input
                if (code == 0) // suspended
                {
                    ret(ctx, 0u);
                    return;
                }
                if (code == 2) // reached EOI
                    break;
                progress = g.ld32(cinfo + 8u);
                if (progress != 0 && (code == 3u || code == 1u))
                {
                    const uint64_t counter = g.ld64(progress + 8u) + 1u;
                    g.st64(progress + 8u, counter);
                    const uint32_t p = g.ld32(cinfo + 8u);
                    const uint64_t limit = g.ld64(p + 0x10u);
                    if (!(static_cast<int64_t>(counter) < static_cast<int64_t>(limit)))
                        g.st64(p + 0x10u, limit + static_cast<uint64_t>(g.ld32(cinfo + 0x140u)));
                    progress = g.ld32(cinfo + 8u);
                }
            }
        }
        g.st32(cinfo + 0x98u, g.ld32(cinfo + 0x90u));
    }
    else if (state != 0xCCu)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x14u);
        const uint32_t err2 = g.ld32(cinfo);
        setReg(ctx, 5, err2);
        g.st32(err2 + 0x18u, g.ld32(cinfo + 0x14u));
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x207968u, {cinfo})), retVoid(ctx)); // OutputPassSetup_207968
}
