// padman 0x0360 SendPadStates(): once per main-thread round: for every open pad, fills the first 0x80 bytes of its block with the
// state the EE reads (frame counter, ids, modes, the 32 data bytes, actuator and mode info, ...) and queues a DMA of
// it to the EE buffer the EE gave (+0x80 on odd frames: the EE keeps two). Then sends the list, by plain SIF DMA or
// (g_useSifCmd) with an end interrupt followed by a SIF command 0x80000019 carrying the vblank counter. Skips it
// all while the previous DMA is still running (printing "DMA Busy" every 240 vblanks when debugging).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0360, SendPadStates)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t intrState = f + 0x20;
    st32(c, intrState, 0);
    const uint32_t dmaId = mod(c, g_dmaId), debug = mod(c, g_debug), sema = mod(c, g_dmaSema);
    if (ld32(c, dmaId) != 0)
    {
        const int32_t stat = static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, dmaId)));
        if (stat >= 0)
        {
            if (ld32(c, debug) == 0)
                return ret(c, 0x88880000u); // the high half of the /240 constant, loaded in the branch delay slot
            const int32_t frameNo = static_cast<int32_t>(ld32(c, mod(c, g_frame)));
            const int32_t whole = frameNo / 240 * 240;
            if (frameNo != whole)
                return ret(c, static_cast<uint32_t>(whole));
            call(c, mod(c, stub::Kprintf), mod(c, 0x07FFC), ld32(c, dmaId), stat); // "padman: DMA Busy ID = %08x ret = %d\n"
            call(c, mod(c, stub::Kprintf), mod(c, 0x08024), ld32(c, 0xBD000040));   // "        SB_STAT = %08x\n"
            return;
        }
    }

    // spills the original keeps in its frame (CpuSuspendIntr below sees them)
    const uint32_t spillMask = f + 0x24, spillOfs = f + 0x28, spillPort = f + 0x30, portOfs = f + 0x38;
    uint32_t n = 0;
    st32(c, portOfs, 0);
    for (uint32_t port = 0; port < 2; ++port)
    {
        const uint32_t mask = mod(c, g_openMask) + port * 4;
        st32(c, spillMask, mask);
        st32(c, spillOfs, ld32(c, portOfs));
        for (uint32_t slot = 0; slot < 4; ++slot)
        {
            if (((ld32(c, mask) >> slot) & 1) == 0)
                continue;
            const uint32_t p = mod(c, g_pads) + ld32(c, spillOfs) + slot * 0x1C4;
            const uint32_t frameNo = ld32(c, p + 0x180);
            st32(c, p + 0x58, frameNo);
            st32(c, p + 0x180, frameNo + 1);
            st32(c, p + 0x5C, ld32(c, p + 0x188));
            static const uint16_t bytes[][2] = {{0x64, 0xC0}, {0x65, 0xC1}, {0x66, 0xC2}, {0x67, 0x168}, {0x68, 0xC3},
                                                {0x69, 0xC4}, {0x6A, 0xC5}, {0x6B, 0xC6}, {0x6C, 0x106}, {0x6D, 0x16A},
                                                {0x6E, 0x16B}, {0x6F, 0x174}, {0x70, 0x17C}, {0x71, 0x17E}, {0x72, 0x1B0},
                                                {0x73, 0x1B2}};
            for (const auto &b : bytes)
                st8(c, p + b[0], ld8(c, p + b[1]));
            st32(c, p + 0x20, ld32(c, p + 0x16C));
            st32(c, p + 0x24, ld32(c, p + 0x170));
            // PS2RECOMP-QUIRK: the original copies the 8 bytes at p+0x176 with lwl/lwr pairs. PS2Recomp's IOP core
            // gives lwr the register as it was before the lwl (its load delay has no lwl->lwr forwarding), so the
            // upper half of each word keeps what the register held: bytes 0x16E/0x16F and 0x172/0x173 (the words
            // just copied to +0x20/+0x24). The real IOP copies 0x176..0x17D straight.
            static const uint16_t actCopy[8] = {0x176, 0x177, 0x16E, 0x16F, 0x17A, 0x17B, 0x172, 0x173};
            for (uint32_t i = 0; i < 8; ++i)
                st8(c, p + 0x28 + i, ld8(c, p + actCopy[i]));
            for (uint32_t i = 0; i < 0x28; i += 4)
                st32(c, p + 0x30 + i, ld32(c, p + 0xC8 + i));
            for (uint32_t i = 0; i < 8; ++i)
                st8(c, p + 0x75 + i, ld8(c, p + 0xF0 + i));
            st8(c, p + 0x74, ld8(c, p + 0x1B8));
            if (ld16(c, p + 0x168) == 1)
            {
                st32(c, spillPort, port);
                st32(c, p + 0x60, call(c, mod(c, fn::PadState3D48), port, slot, p));
            }
            else
                st32(c, p + 0x60, 0);
            const uint32_t e = mod(c, g_dmaList) + n * 16;
            uint32_t dest = ld32(c, p + 0x184);
            if (frameNo & 1)
                dest += 0x80;
            st32(c, e + 0x4, dest);
            st32(c, e + 0x0, p);
            st32(c, e + 0x8, 0x80);
            st32(c, e + 0xC, 0);
            ++n;
        }
        st32(c, portOfs, ld32(c, portOfs) + 0x710);
    }
    if (n == 0)
        return ret(c, 1);

    if (ld32(c, mod(c, g_useSifCmd)) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        uint32_t id = call(c, mod(c, stub::sceSifSetDmaIntr), mod(c, g_dmaList), n, mod(c, fn::DmaDone), ld32(c, sema));
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id == 0)
            goto dmaFailed;
        call(c, mod(c, stub::WaitSema), ld32(c, sema));
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0 && static_cast<int32_t>(ld32(c, debug)) >= 2)
            call(c, mod(c, stub::Kprintf), mod(c, 0x08054)); // "padman: SIFDMA PANIC!\n"
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t packet = mod(c, g_sifCmd);
        st32(c, packet + 0xC, ld32(c, mod(c, g_frame)));
        id = call(c, mod(c, stub::sceSifSendCmdIntr), 0x80000019u, packet, 0x10, 0, 0, 0, mod(c, fn::DmaDone), ld32(c, sema));
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id == 0)
        {
            if (static_cast<int32_t>(ld32(c, debug)) < 2)
                return ret(c, 1);
            call(c, mod(c, stub::Kprintf), mod(c, 0x0806C)); // "padman: SIFCMD faild\n"
            return;
        }
        call(c, mod(c, stub::WaitSema), ld32(c, sema));
        if (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) < 0)
            return;
        if (static_cast<int32_t>(ld32(c, debug)) < 2)
            return ret(c, 1);
        call(c, mod(c, stub::Kprintf), mod(c, 0x08084)); // "padman: SIFCMD PANIC!\n"
        return;
    }
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t id = call(c, mod(c, stub::sceSifSetDma), mod(c, g_dmaList), n);
        st32(c, dmaId, id);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        if (id != 0)
            return;
    }
dmaFailed:
    if (static_cast<int32_t>(ld32(c, debug)) < 2)
        return ret(c, 1);
    call(c, mod(c, stub::Kprintf), mod(c, 0x0803C)); // "padman: SIFDMA faild\n"
}
