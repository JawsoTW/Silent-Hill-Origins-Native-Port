// rwa 0x10768 int RpcCommand(RpcCmd *cmd): runs one command from the EE (kind at +0x10, values +0x14 to +0x2C).
//   0 and 9+: passed to the game's handler (g_rpcHandler, if set) as fn(g_rpcHandlerArg, kind, +0x24, +0x28, +0x14)
//   1: answer 9 with 0x116            2: answer 0xA with the work buffer's address
//   3: answer 3 echoing the command   4: answer 0xC (only on the last piece, +0x2C)
//   5: on the last piece prints "EE  - rwaRPCDMAIOPTOSRAM - ** ERROR ** Not implemented yet" and answers 0xD
//   6: SPU2 transfer (+0x1C, +0x18, +0x20), answering 0xE on the last piece
//   7: copies up to 32 KB of SPU2 memory into the work buffer with copy job 1 (the rest is left in the command for
//      the next piece, which RpcCopyDone 0x10D50 sends with the saved copy g_rpcPending); prints "IOP : RwaRPC DMA
//      failure ..." when the job can't start
//   8: moves the whole block SPU2 -> work buffer -> EE in 32 KB pieces, then answers 0x10
// Afterwards, on a last piece, the next queued answer (g_answers, 64 bytes each, a ring of 128 between g_answerHead
// and g_answerTail) is sent to the EE when no SIF DMA is still running (kind 7 holds the queue: g_answersHeld).
// Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CopyJobSetCallback = 0xF8C8, CopyJobStart = 0xF904, CopyJobWait = 0xFAD0;
static constexpr uint32_t RpcCopyDone = 0x10D50, EeRequest = 0x10EA0, IopToEe = 0x111E8, SpuTransfer = 0x112E8;
static constexpr uint32_t s_jumpTable = 0x1DA20, s_notImplemented = 0x1E790, s_dmaFailure = 0x1E7CC;
static constexpr uint32_t g_rpcHandler = 0x21EB4, g_rpcHandlerArg = 0x21EBC, g_rpcBuffer = 0x21EC0;
static constexpr uint32_t g_answersHeld = 0x21EB8, g_answerHead = 0x21ED0, g_answerTail = 0x21ED4,
                          g_answers = 0x21EE0, g_answerDma = 0x26F18, g_rpcPending = 0x26EE0;

IOP_DECOMP(rwa, 0x10768, RpcCommand)
{
    const uint32_t cmd = arg(c, 0);
    const uint32_t f = frame(c, 0x38);
    auto answer = [&](uint32_t kind) {
        call(c, mod(c, EeRequest), 0, 0, 0, kind, 0, ld32(c, cmd + 0x14), ld32(c, cmd + 0x24), ld32(c, cmd + 0x28));
    };
    auto piece = [&] {
        const int32_t n = static_cast<int32_t>(ld32(c, cmd + 0x20));
        return static_cast<uint32_t>(n < 0x8000 ? n : 0x8000);
    };
    const uint32_t kind = ld32(c, cmd + 0x10);
    c.v0 = kind < 9 ? ld32(c, mod(c, s_jumpTable) + kind * 4) : kind; // jr v0 through the jump table
    switch (kind < 9 ? kind : 0)
    {
    case 1:
        call(c, mod(c, EeRequest), 0, 0, 0, 9, 0, 0, 0x116, 0);
        break;
    case 2:
        call(c, mod(c, EeRequest), 0, 0, 0, 0xA, 0, 0, ld32(c, mod(c, g_rpcBuffer)), 0);
        break;
    case 4:
        if (ld32(c, cmd + 0x2C) != 0)
            answer(0xC);
        break;
    case 3:
        call(c, mod(c, EeRequest), ld32(c, cmd + 0x1C), ld32(c, cmd + 0x18), ld32(c, cmd + 0x20), 3, 0,
             ld32(c, cmd + 0x14), ld32(c, cmd + 0x24), ld32(c, cmd + 0x28));
        break;
    case 5:
        if (ld32(c, cmd + 0x2C) != 0)
        {
            call(c, mod(c, stub::printf), mod(c, s_notImplemented));
            answer(0xD);
        }
        break;
    case 6:
        call(c, mod(c, SpuTransfer), ld32(c, cmd + 0x1C), ld32(c, cmd + 0x18), ld32(c, cmd + 0x20), 1);
        if (ld32(c, cmd + 0x2C) != 0)
            answer(0xE);
        break;
    case 7:
    {
        const uint32_t n = piece(), spu = ld32(c, cmd + 0x1C);
        st32(c, cmd + 0x10, 0xF);
        st32(c, cmd + 0x20, ld32(c, cmd + 0x20) - n);
        st32(c, cmd + 0x1C, ld32(c, cmd + 0x1C) + n);
        st32(c, cmd + 0x18, ld32(c, cmd + 0x18) + n);
        st32(c, cmd + 0x2C, ld32(c, cmd + 0x20) == 0 ? 1 : 0);
        call(c, mod(c, stub::memcpy), mod(c, g_rpcPending), cmd, 0x30);
        call(c, mod(c, CopyJobWait), 1, 1);
        call(c, mod(c, CopyJobSetCallback), 1, mod(c, RpcCopyDone), mod(c, g_rpcPending));
        if (static_cast<int32_t>(call(c, mod(c, CopyJobStart), 1, 0, ld32(c, mod(c, g_rpcBuffer)), spu, n)) < 0)
            // "IOP : RwaRPC DMA failure rwaRPCDMAEETOSRAM 0x%08x 0x%08x %d"
            call(c, mod(c, stub::printf), mod(c, s_dmaFailure), ld32(c, mod(c, g_rpcBuffer)), spu, n);
        break;
    }
    case 8:
        call(c, mod(c, stub::memcpy), mod(c, g_rpcPending), cmd, 0x30);
        call(c, mod(c, CopyJobSetCallback), 1, mod(c, RpcCopyDone), mod(c, g_rpcPending));
        do
        {
            const uint32_t n = piece();
            call(c, mod(c, SpuTransfer), ld32(c, mod(c, g_rpcBuffer)), ld32(c, cmd + 0x18), n, 1);
            call(c, mod(c, IopToEe), ld32(c, cmd + 0x1C), ld32(c, mod(c, g_rpcBuffer)), n, 1);
            st32(c, cmd + 0x1C, ld32(c, cmd + 0x1C) + n);
            st32(c, cmd + 0x18, ld32(c, cmd + 0x18) + n);
            st32(c, cmd + 0x20, ld32(c, cmd + 0x20) - n);
        } while (ld32(c, cmd + 0x20) != 0);
        answer(0x10);
        break;
    default: // 0, and kinds past the table
    {
        const uint32_t handler = ld32(c, mod(c, g_rpcHandler));
        if (handler != 0)
            call(c, handler, ld32(c, mod(c, g_rpcHandlerArg)), ld32(c, cmd + 0x10), ld32(c, cmd + 0x24),
                 ld32(c, cmd + 0x28), ld32(c, cmd + 0x14)); // jalr v1
        break;
    }
    }
    if (ld32(c, cmd + 0x2C) == 0 || ld32(c, mod(c, g_answersHeld)) != 0 ||
        ld32(c, mod(c, g_answerHead)) >= ld32(c, mod(c, g_answerTail)))
        return ret(c, 1);
    const uint32_t a = mod(c, g_answers) + (ld32(c, mod(c, g_answerHead)) & 0x7F) * 64;
    if (ld32(c, a + 0x10) == 7)
        st32(c, mod(c, g_answersHeld), 1);
    if (ld32(c, mod(c, g_answerDma)) != 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x34);
        const uint32_t stat = call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_answerDma)));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x34));
        if (static_cast<int32_t>(stat) >= 0)
            return ret(c, 1);
    }
    st32(c, mod(c, g_answerDma),
         call(c, mod(c, stub::sceSifSendCmd), 1, a, 0x30, ld32(c, a + 0x30), ld32(c, a + 0x34), ld32(c, a + 0x38)));
    st32(c, mod(c, g_answerHead), ld32(c, mod(c, g_answerHead)) + 1);
    ret(c, 1);
}
