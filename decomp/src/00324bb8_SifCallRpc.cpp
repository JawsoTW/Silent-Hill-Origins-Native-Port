// 0x324BB8 SifCallRpc (cd, fno, mode, send, ssize, recv, rsize, end, stack: endParam) (libkernel): a packet from 0x324558(0x72BA40) (-1 when none)
// gets fno, ssize, recv, rsize, itself (+0x14), cd (+0x1C) and cd +0x24; cd gets the packet, its +0x18, end, endParam and gp;
// unless mode & 2 the buffers are written back from the data cache (0x3242E0: once when send == recv, with the larger
// size); mode & 1 (no wait): cd +8 = -1, packet +0x30 = (end set), SifSendCmd 0x324118(0x8000000A, packet, 0x40, send, t0 =
// cd +0x14, t1 = ssize): 0, or -2 with the packet freed (0x324600); else a semaphore (0x321320; -3 when none) is waited on
// (0x321360) after the send and deleted (0x321330): 0, or -2 when the send failed
#include "decomp_d.h"

PS2X_DECOMP(0x324BB8, SifCallRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inArgs = reg(ctx, 29);
    const Frame frame(ctx, 0xC0);
    const uint32_t cd = arg(ctx, 0), fno = arg(ctx, 1), mode = arg(ctx, 2), recv = arg(ctx, 5);
    const uint64_t send64 = reg64(ctx, 7), ssize = reg64(ctx, 8), recv64 = reg64(ctx, 9), rsize = reg64(ctx, 10),
                   end = reg64(ctx, 11);
    const uint32_t packet = jal(rdram, ctx, runtime, 0x324558u, {0x72BA40u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(cd + 0x20, g.ld32(inArgs));
    g.st32(cd + 4, g.ld32(packet + 0x18));
    g.st32(cd, packet);
    g.st32(cd + 0x1C, static_cast<uint32_t>(end));
    g.st32(cd + 0x18, reg(ctx, 28));
    g.st32(packet + 0x20, fno);
    g.st32(packet + 0x24, static_cast<uint32_t>(ssize));
    g.st32(packet + 0x28, recv);
    g.st32(packet + 0x2C, static_cast<uint32_t>(rsize));
    g.st32(packet + 0x14, packet);
    const uint32_t server = g.ld32(cd + 0x24);
    g.st32(packet + 0x1C, cd);
    g.st32(packet + 0x34, server);
    auto writeBack = [&](uint64_t from, uint64_t bytes) {
        setReg64(ctx, 4, from);
        setReg64(ctx, 5, bytes);
        jal(rdram, ctx, runtime, 0x3242E0u);
    };
    if (!(mode & 2))
    {
        if (send64 == recv64)
            writeBack(send64, static_cast<int64_t>(ssize) < static_cast<int64_t>(rsize) ? rsize : ssize);
        else
        {
            // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(ssize) > 0)
                writeBack(send64, ssize);
            if (static_cast<int32_t>(rsize) > 0)
                writeBack(recv64, rsize);
        }
    }
    auto sendCmd = [&]() {
        setReg64(ctx, 7, send64);
        setReg(ctx, 8, g.ld32(cd + 0x14));
        setReg64(ctx, 9, ssize);
        jal(rdram, ctx, runtime, 0x324118u, {0x8000000Au, packet, 0x40});
        return reg64(ctx, 2) != 0;
    };
    if (mode & 1)
    {
        g.st32(packet + 0x30, end != 0 ? 1u : 0u);
        g.st32(cd + 8, 0xFFFFFFFFu);
        if (sendCmd())
        {
            ret(ctx, 0);
            return;
        }
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    g.st32(frame.at(8), 0);
    g.st32(frame.at(0x14), 0x6B2778u);
    g.st32(frame.at(4), 1);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    g.st32(cd + 8, sema);
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(sema) < 0)
    {
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFDu);
        return;
    }
    g.st32(packet + 0x30, 1);
    if (!sendCmd())
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(cd + 8)});
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(cd + 8)});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(cd + 8)});
    ret(ctx, 0);
}
