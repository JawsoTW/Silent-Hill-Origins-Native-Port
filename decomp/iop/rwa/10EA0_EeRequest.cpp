// rwa 0x10EA0 EeRequest(a, b, bytes, kind, unused, v5, v6, v7): sends a request to the EE as SIF command 1 (packet
// slots g_sendPackets, 48 bytes each, 128 in a ring counted by g_sendCount), under g_rpcSema.
//   kind 5: instead copies `bytes` from IOP a to SPU2 b with copy job 1 (printing "IOP : RwaRPC DMA failure
//           rwaRPCDMAIOPTOSRAM ..." when the copy job didn't take them all); nothing is sent
//   kind 6: prints "IOP - WARNING rwaRPCDMASRAMTOIOP not implemented"; nothing is sent
//   kind 3: sent as kind 0xB with an EE DMA of `bytes` from IOP b to EE a, in pieces of at most 0xFFC00 (one packet
//           each, the last one marked +0x2C)
//   kinds 4, 7, 8, 0x19: one packet without data; any other kind: like 3 but keeping its kind
// The packet holds kind +0x10, v5 +0x14, b +0x18, a +0x1C, bytes +0x20, v6 +0x24, v7 +0x28, last +0x2C. A
// second mode that queues answers (g_answers, sent later by RpcCommand) is never chosen here, but its code is kept.
// v0 is SignalSema's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CopyJobStart = 0xF904, CopyJobWait = 0xFAD0;
static constexpr uint32_t s_iopToSramFailure = 0x1E80C, s_sramToIop = 0x1E844, s_queueFull = 0x1E878;
static constexpr uint32_t g_rpcSema = 0x26F10, g_sendCount = 0x21ECC, g_sendPackets = 0x23EE0;
static constexpr uint32_t g_answerHead = 0x21ED0, g_answerTail = 0x21ED4, g_answers = 0x21EE0;

IOP_DECOMP(rwa, 0x10EA0, EeRequest)
{
    const uint32_t a = arg(c, 0), b = arg(c, 1), bytes = arg(c, 2);
    uint32_t kind = arg(c, 3);
    const uint32_t f = frame(c, 0x50);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_rpcSema)));
    uint32_t mode = 1; // 1: send now, 2: queue as an answer, 0: nothing to send
    uint32_t iop = 0, ee = 0, left = 0;
    st32(c, f + 0x4C, 0); // largest piece
    auto withData = [&] {
        st32(c, f + 0x4C, 0xFFC00);
        iop = b;
        ee = a;
        left = bytes;
    };
    switch (kind)
    {
    case 0x19:
    case 8:
    case 7:
    case 4:
        break;
    case 6:
        call(c, mod(c, stub::printf), mod(c, s_sramToIop));
        mode = 0;
        break;
    case 5:
        mode = 0;
        call(c, mod(c, CopyJobWait), 1, 1);
        if (call(c, mod(c, CopyJobStart), 1, 0, b, a, bytes) != bytes)
            call(c, mod(c, stub::printf), mod(c, s_iopToSramFailure), b, a, bytes);
        break;
    case 3:
        withData();
        kind = 0xB;
        break;
    default:
        withData();
        break;
    }
    if (mode == 2 && ld32(c, mod(c, g_answerTail)) >= ld32(c, mod(c, g_answerHead)) + 0x80)
    {
        call(c, mod(c, stub::printf), mod(c, s_queueFull));
        st32(c, mod(c, g_answerHead), ld32(c, mod(c, g_answerHead)) + 1);
    }
    if (mode != 0)
    {
        const uint32_t counter = mod(c, mode == 2 ? g_answerTail : g_sendCount);
        st32(c, f + 0x48, counter);
        st32(c, f + 0x44, arg(c, 6));
        st32(c, f + 0x40, arg(c, 7));
        do
        {
            const uint32_t slot = ld32(c, ld32(c, f + 0x48)) & 0x7F;
            const uint32_t p = mode == 2 ? mod(c, g_answers) + slot * 64 : mod(c, g_sendPackets) + slot * 48;
            st32(c, p + 0x10, kind);
            st32(c, p + 0x18, b);
            st32(c, p + 0x1C, a);
            st32(c, p + 0x20, bytes);
            st32(c, p + 0x24, ld32(c, f + 0x44));
            st32(c, p + 0x28, ld32(c, f + 0x40));
            st32(c, p + 0x14, arg(c, 5));
            const uint32_t n = left < ld32(c, f + 0x4C) ? left : ld32(c, f + 0x4C);
            st32(c, p + 0x2C, n == left ? 1 : 0);
            if (mode != 2)
                call(c, mod(c, stub::sceSifSendCmd), 1, p, 0x30, iop, ee, n);
            else
            {
                const uint32_t q = mod(c, g_answers) + slot * 64;
                st32(c, q + 0x30, iop);
                st32(c, q + 0x34, ee);
                st32(c, q + 0x38, n);
            }
            left -= n;
            iop += n;
            ee += n;
            st32(c, ld32(c, f + 0x48), ld32(c, ld32(c, f + 0x48)) + 1);
        } while (left != 0);
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_rpcSema)));
}
