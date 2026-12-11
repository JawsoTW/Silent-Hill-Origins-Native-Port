// 0x182568 StartMovie_182568(quick): starts the movie player the first time (state [0x6C3B84] 0), then plays a frame.
// It programs EE timer 0 (0x10000010 T0_MODE = 0x83, 0x10000000 T0_COUNT = 0 and reads it), checks the fromSPR DMA
// (0x1000D000 bit 0x100), enables its DMA condition (0x1000E020 D_PCR = 0x100) and waits on COP0 (bc0f). Tested in
// kit decomp-e with the hardware model (HWMODEL=1, batch 0877: register stores logged and compared, reads
// scripted); 4,000 cases match. The bc0f wait follows PS2Recomp (never waits), see the quirk below.
// Start: Open_2F9948(0x6BFAA8) (non-zero: state 1, skips to the frame). Unless quick with [0x6BFAF0] set: Sync_22DCE8,
// the DMA wait, Read_2F9878(0x6BFAA8, [0x6BFAA0], 0x380) (negative: state 2). With state still 0: the decode budget
// [0x338A00] = (int)(width [0x6BFAA8] * height [0x6BFAAC] * 0.000151) (as floats), Sync_22DCE8, a 0x15100-byte
// buffer (Alloc_22F680(0x15100, 1)) set up by Setup_181D20([0x6B34C8] (64-bit), buffer, [0x6BFAA0], width, height)
// and handed to Send_22E3E0(buffer, 0x102); with [0x6BFAF0] the sound: [0x338A10] set and [0x338A0C] clear: mark
// and Start_1813C8(0x6BFAF8); [0x338A10] clear and [0x338A0C] set: clear and Stop_181450(0x6BFAF8); then
// Update_181130(0x6BFAF8) and, while [0x6BFAF0] is 0 and Ready_181748(0x6BFAF8), Play_1814C0 and [0x6BFAF0] = 1;
// then demux (as DecodeWhileTime_182A68) until timer 0 reaches 500, and the state is read again.
// Frame (state non-zero): bit 0 of [0x338A04] picks Frame_182870() or Frame_182468(0). Returns the state.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x182568, StartMovie_182568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t quick = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t state = 0x6C3B84u, movie = 0x6BFAA8u, sound = 0x6BFAF8u, soundOn = 0x6BFAF0u;
    const uint32_t timerCount = 0x10000000u, timerMode = 0x10000010u;
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u;

    if (g.ld32(state) == 0u)
    {
        if (call(rdram, ctx, runtime, 0x2F9948u, {movie}) != 0u) // Open
            g.st32(state, 1u);
        else
        {
            g.st32(timerMode, 0x83u);
            g.st32(timerCount, 0u);
            if (quick == 0u || g.ld32(soundOn) == 0u)
            {
                call(rdram, ctx, runtime, 0x22DCE8u, {}); // Sync
                if (g.ld32(0x1000D000u) & 0x100u) // D8_CHCR busy
                {
                    g.st32(0x1000E020u, 0x100u); // D_PCR: channel 8's DMA condition
                    // sync; sync.p; then wait on bc0f until the DMA is done
                    // PS2RECOMP-QUIRK: bc0f is never taken (the recompiler reads the COP0 condition as set), so
                    // nothing waits here; on the EE this loops until the fromSPR DMA ends
                }
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2F9878u, {movie, g.ld32(0x6BFAA0u), 0x380u})) < 0) // Read
                    g.st32(state, 2u);
            }
            if (g.ld32(state) == 0u)
            {
                // PS2RECOMP-QUIRK: cvt.s.w, mul.s and cvt.w.s go through the PS2 float helpers (cvt.w.s truncates)
                f[0] = cvtsw(static_cast<int32_t>(g.ld32(movie)));
                f[1] = cvtsw(static_cast<int32_t>(g.ld32(movie + 4u)));
                f[2] = std::bit_cast<float>(0x391E55C1u);
                f[0] = mul_s(f[0], f[1]);
                f[0] = mul_s(f[0], f[2]);
                const int32_t budget = cvtws(f[0]);
                std::memcpy(&f[1], &budget, 4);
                g.st32(0x338A00u, static_cast<uint32_t>(budget));
                call(rdram, ctx, runtime, 0x22DCE8u, {}); // Sync
                const uint32_t buffer = call(rdram, ctx, runtime, 0x22F680u, {0x15100u, 1u}); // Alloc
                if (buffer != 0u)
                {
                    setReg64(ctx, 4, g.ld64(0x6B34C8u));
                    setReg(ctx, 5, buffer);
                    setReg(ctx, 6, g.ld32(0x6BFAA0u));
                    setReg(ctx, 7, g.ld32(movie));
                    setReg(ctx, 8, g.ld32(movie + 4u));
                    call(rdram, ctx, runtime, 0x181D20u, {}); // Setup
                    call(rdram, ctx, runtime, 0x22E3E0u, {buffer, 0x102u}); // Send
                }
                if (g.ld32(soundOn) != 0u)
                {
                    if (g.ld32(0x338A10u) != 0u)
                    {
                        if (g.ld32(0x338A0Cu) == 0u)
                        {
                            g.st32(0x338A0Cu, 1u);
                            call(rdram, ctx, runtime, 0x1813C8u, {sound}); // Start
                        }
                    }
                    else if (g.ld32(0x338A0Cu) != 0u)
                    {
                        g.st32(0x338A0Cu, 0u);
                        call(rdram, ctx, runtime, 0x181450u, {sound}); // Stop
                    }
                }
                call(rdram, ctx, runtime, 0x181130u, {sound}); // Update
                if (g.ld32(soundOn) == 0u && call(rdram, ctx, runtime, 0x181748u, {sound}) != 0u) // Ready
                {
                    call(rdram, ctx, runtime, 0x1814C0u, {sound}); // Play
                    g.st32(soundOn, 1u);
                }
                // demux until timer 0 reaches 500
                if (g.ld32(timerCount) < 500u)
                {
                    do
                    {
                        const uint32_t left = g.ld32(chunkLeft);
                        uint32_t at = chunkLeft - left;
                        bool demux = true;
                        if (left == 0u)
                        {
                            const uint32_t got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
                            g.st32(chunkLeft, got);
                            demux = got != 0u;
                            at = chunk;
                        }
                        if (demux)
                        {
                            const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {movie, at, g.ld32(chunkLeft)});
                            g.st32(chunkLeft, g.ld32(chunkLeft) - used);
                        }
                    } while (g.ld32(timerCount) < 500u);
                }
            }
        }
        if (g.ld32(state) == 0u)
            return ret(ctx, 0u);
    }
    // a frame
    if (g.ld32(0x338A04u) & 1u)
        call(rdram, ctx, runtime, 0x182870u, {});
    else
        call(rdram, ctx, runtime, 0x182468u, {0u});
    ret(ctx, g.ld32(state));
}
