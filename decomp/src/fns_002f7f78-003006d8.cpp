// Hand-written game functions 0x2F7F78 to 0x3006D8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2F7F78 FindIn7214C8
//   0x2F7FC0 GetSlot7214C8Id
//   0x2F7FF0 Query324BB8
//   0x2F8048 InitMcRpc
//   0x2F82E8 Query324BB8With
//   0x2F8358 SendRpc1301
//   0x2F8488 QueryRpc1302
//   0x2F8550 GetSlotState
//   0x2F8668 SendRpc131C
//   0x2F87C8 DebugPrintf2
//   0x2F87F0 BindRpc701
//   0x2F88B0 McCallRpc
//   0x2F8C40 SetupIpuOutput
//   0x2F8D10 sceMpegCreate
//   0x2F8F48 ResetIpuChannels
//   0x2F9010 MpegGetPicture_2F9010
//   0x2F91C8 MpegPickOutputPicture
//   0x2F9480 AdvanceStreamFrame
//   0x2F95F0 DecodeStreamFrame
//   0x2F97B8 PauseIpuDma
//   0x2F9868 Return1_2F9868
//   0x2F9878 StartCommand2F9010
//   0x2F98C8 ResetVideoDecoder
//   0x2F9948 Deref40_2F9948
//   0x2F9960 SetEntry2F9960
//   0x2F99A8 CallModuleHandler
//   0x2F9A20 CallModuleStart
//   0x2F9A98 ResetByMode
//   0x2F9AE0 ClearSix2F9AE0
//   0x2F9B60 EndPicture
//   0x2F9C30 SetFourFields
//   0x2F9C48 CopyField8ToC
//   0x2F9C58 CopyFieldCTo8
//   0x2F9C68 AllocAligned
//   0x2F9CD8 CallMember68_302CC8
//   0x2F9D00 CallMember68_302DB0
//   0x2F9D28 CopyFrameThroughScratchpad
//   0x2F9FB8 MpegSetPictureInfo
//   0x2FA278 MpegSetFieldPairInfo
//   0x2FA698 FinishDecode
//   0x2FA758 StepDecode
//   0x2FA7E8 ConvertMacroblocks_2FA7E8
//   0x2FA9A8 ConvertFrameToRgb
//   0x2FAE80 ColourConvertHandler
//   0x2FAFC8 FeedIpuHandler
//   0x2FB0A8 SkipBitsHeader
//   0x2FB278 ReadPackHeader
//   0x2FB920 ReadPesHeader_2FB920
//   0x2FD6C8 DemuxProgramStream
//   0x2FDAA8 Call2FD6C8Defaults
//   0x2FDAC8 SetTexturePacket
//   0x2FDBF8 Jump323AF0At6B07A0
//   0x2FDC08 StopIpu
//   0x2FDCA8 AbortIpuDecode
//   0x2FDD70 SendOrHandle
//   0x2FDDC8 ReportFormatted
//   0x2FDE10 PlaceMarker
//   0x2FDF98 FormPredictions
//   0x2FE6A0 SetupMacroblock
//   0x2FE8F0 MpegAddPredictionBlock
//   0x2FED78 FinishOutputChannel
//   0x2FEF98 DecodeSlice
//   0x2FF1D8 DecodeSliceMacroblocks
//   0x2FF508 DecodeMotionVector
//   0x2FF930 MpegDecodeMotionVectors
//   0x2FFAD0 DecodeMacroblockModes
//   0x300028 IpuGetMbAddrInc
//   0x3001A0 IpuSync
//   0x300308 IpuWaitCmd
//   0x300488 IpuGetBits
//   0x300570 IpuShowBits
//   0x300600 IpuSkipBits
//   0x300698 IpuSyncIfBusy
//   0x3006D0 Jump300600_3006D0
//   0x3006D8 BeginField

// ===== 0x2F7F78 FindIn7214C8 (was 002f7f78_FindIn7214C8.cpp) =====
// 0x2F7F78 FindIn7214C8(id): the number (0 or 1) of the in-use entry of the 2-entry table at 0x7214C8 (36 bytes each,
// in use = +0 set) whose +4 is id, else -1.
#include "ps2x_decomp.h"
namespace fn_002f7f78 {
PS2X_DECOMP(0x2F7F78, FindIn7214C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t e = 0x7214C8u + i * 0x24;
        if (g.ld32(e) != 0 && g.ld32(e + 4) == id)
            return ret(ctx, i);
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_002f7f78

// ===== 0x2F7FC0 GetSlot7214C8Id (was 002f7fc0_GetSlot7214C8Id.cpp) =====
// 0x2F7FC0 GetSlot7214C8Id(i): the id (+4) of entry i of the 36-byte table at 0x7214C8, or -1 if it isn't in use
// (+0 is 0).
#include "ps2x_decomp.h"
namespace fn_002f7fc0 {
PS2X_DECOMP(0x2F7FC0, GetSlot7214C8Id, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u;
    if (g.ld32(e) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    ret(ctx, g.ld32(e + 4));
}
} // namespace fn_002f7fc0

// ===== 0x2F7FF0 Query324BB8 (was 002f7ff0_Query324BB8.cpp) =====
// 0x2F7FF0 Query324BB8 (): 0x324BB8(0x7256C0, 0x80001363, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0, t2 = 0x90, t3 = 0) with a 0 at
// the bottom of a 0x30-byte stack frame; returns the word at 0x7257C0
#include "decomp_d.h"
namespace fn_002f7ff0 {
PS2X_DECOMP(0x2F7FF0, Query324BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90u);
    setReg(ctx, 9, 0x7257C0u);
    setReg(ctx, 10, 0x90u);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001363u, 0u, 0x7257C0u});
    ret(ctx, g.ld32(0x7257C0u));
}
} // namespace fn_002f7ff0

// ===== 0x2F8048 InitMcRpc (was 002f8048_InitMcRpc.cpp) =====
// 0x2F8048 InitMcRpc () (the memory card client): 1 at once when 0x686660 is 1; else 0x727B80 = 0, 0x324390(0) and the servers
// 0x80001300 (into 0x7256C0), 0x8000131C (0x725710) and 0x8000131E / 0x8000131F (0x725738, 0x725760) are bound (0x3249D8;
// a busy wait between tries until +0x24 is set; a failure prints 0x6B0220 (0x2F87C8) and returns 0); the first server's
// version (0x2F7FF0) must be 0x31x (else two messages 0x6B0238 / 0x6B0260 by 0x323AF0 and 0); a semaphore (0x321320,
// max 0x7F, name 0x6B0290) goes to 0x727B80 (0 returned when that fails); the 16 words at 0x727B40 are cleared,
// 0x2F87C8(0x6B02A0, 0x727AC0), 0x2F82E8(0x727AC0), 0x686660 = 1 and 1 returned
#include "decomp_d.h"
namespace fn_002f8048 {
PS2X_DECOMP(0x2F8048, InitMcRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    if (g.ld32(0x686660u) == 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(0x727B80u, 0);
    jal(rdram, ctx, runtime, 0x324390u, {0});
    auto bind = [&](uint32_t cd, uint32_t server) {
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x3249D8u, {cd, server, 0});
            // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(reg(ctx, 2)) < 0)
            {
                jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0220u});
                ret(ctx, 0);
                return false;
            }
            if (g.ld32(cd + 0x24) != 0)
                return true;
            for (volatile uint32_t spin = 0x10000; spin != 0xFFFFFFFFu; spin = spin - 1)
            {
            } // the game's busy wait before it tries again
        }
    };
    if (!bind(0x7256C0u, 0x80001300u))
        return;
    const uint32_t version = jal(rdram, ctx, runtime, 0x2F7FF0u);
    if ((static_cast<int32_t>(version) >> 4) != 0x31)
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0238u});
        setReg(ctx, 8, version & 0xFF);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0260u, 3, 0x10, static_cast<uint32_t>(static_cast<int32_t>(version) >> 8)});
        ret(ctx, 0);
        return;
    }
    if (!bind(0x725710u, 0x8000131Cu))
        return;
    for (uint32_t i = 0; i < 2; ++i)
        if (!bind(0x725738u + i * 0x28, 0x8000131Eu + i))
            return;
    g.st32(frame.at(8), 1);
    g.st32(frame.at(4), 0x7F);
    g.st32(frame.at(0x14), 0x6B0290u);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0), 0x7F});
    g.st32(0x727B80u, sema);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    for (int i = 15; i >= 0; --i)
        g.st32(0x727B40u + i * 4, 0);
    jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02A0u, 0x727AC0u});
    jal(rdram, ctx, runtime, 0x2F82E8u, {0x727AC0u});
    g.st32(0x686660u, 1);
    ret(ctx, 1);
}
} // namespace fn_002f8048

// ===== 0x2F82E8 Query324BB8With (was 002f82e8_Query324BB8With.cpp) =====
// 0x2F82E8 Query324BB8With (x): the word at 0x7257C4 = x, then 0x324BB8(0x7256C0, 0x80001304, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0,
// t2 = 0x90, t3 = 0) with a 0 at the bottom of a 0x30-byte frame; returns the word at 0x7257C0, or on failure
// 0x2F87C8(0x6B02C0) and 0
#include "decomp_d.h"
namespace fn_002f82e8 {
PS2X_DECOMP(0x2F82E8, Query324BB8With, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    g.st32(0x7257C4u, arg(ctx, 0));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90u);
    setReg(ctx, 9, 0x7257C0u);
    setReg(ctx, 10, 0x90u);
    setReg(ctx, 11, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001304u, 0u, 0x7257C0u});
    if (static_cast<int32_t>(r) >= 0)
    {
        ret(ctx, g.ld32(0x7257C0u));
        return;
    }
    jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02C0u});
    ret(ctx, 0);
}
} // namespace fn_002f82e8

// ===== 0x2F8358 SendRpc1301 (was 002f8358_SendRpc1301.cpp) =====
// 0x2F8358 SendRpc1301 (req, buf, end): 0 when the RPC is not bound (0x686660); under the semaphore 0x727B80 (0x321360 / 0x321340) the block at
// 0x7257C0 gets req's five words, its 16 bytes from +0x14, buf (+0x28) and end (+0x2C), then SifCallRpc (0x324BB8(0x7256C0,
// 0x80001301, 0, block, 0x90, block, 0x90, 0), stack 0); on failure the message 0x6B02E0 (0x2F87C8) and 0, else the
// answer word +0x24
#include "decomp_d.h"
namespace fn_002f8358 {
PS2X_DECOMP(0x2F8358, SendRpc1301, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t req = arg(ctx, 0), buf = arg(ctx, 1), end = arg(ctx, 2);
    const uint32_t block = 0x7257C0u, sema = 0x727B80u;
    if (g.ld32(0x686660u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    g.st32(block, g.ld32(req));
    g.st32(block + 0x28, buf);
    const uint32_t w1 = g.ld32(req + 4);
    g.st32(block + 0x2C, end);
    g.st32(block + 4, w1);
    g.st32(block + 8, g.ld32(req + 8));
    g.st32(block + 0xC, g.ld32(req + 0xC));
    g.st32(block + 0x10, g.ld32(req + 0x10));
    for (uint32_t k = 0; k < 0x10; ++k)
        g.st8(block + 0x14 + k, g.ld8(req + 0x14 + k));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90);
    setReg(ctx, 9, block);
    setReg(ctx, 10, 0x90);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001301u, 0u, block});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02E0u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
        ret(ctx, 0);
        return;
    }
    const uint32_t answer = g.ld32(block + 0x24);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    ret(ctx, answer);
}
} // namespace fn_002f8358

// ===== 0x2F8488 QueryRpc1302 (was 002f8488_QueryRpc1302.cpp) =====
// 0x2F8488 QueryRpc1302 (x): 0 unless the RPC is up (0x686660); under the semaphore 0x727B80: the word at 0x7257C0 = x, then the RPC call
// 0x324BB8(0x7256C0, 0x80001302, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0, t2 = 0x90, t3 = 0, a 0 stack argument) (a
// 0x50-byte frame); returns the answer word 0x7257C4, or 0 (with the message 0x6B0300, 0x2F87C8) when the call fails
#include "decomp_d.h"
namespace fn_002f8488 {
PS2X_DECOMP(0x2F8488, QueryRpc1302, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t x = arg(ctx, 0);
    if (g.ld32(0x686660u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x727B80u)});
    const uint32_t buf = 0x7257C0u;
    g.st32(buf, x);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90);
    setReg(ctx, 9, buf);
    setReg(ctx, 10, 0x90);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001302u, 0u, buf});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0300u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x727B80u)});
        ret(ctx, 0);
        return;
    }
    const uint32_t sema = g.ld32(0x727B80u);
    const uint32_t answer = g.ld32(buf + 4);
    jal(rdram, ctx, runtime, 0x321340u, {sema});
    ret(ctx, answer);
}
} // namespace fn_002f8488

// ===== 0x2F8550 GetSlotState (was 002f8550_GetSlotState.cpp) =====
// 0x2F8550 GetSlotState (i): 0x321B90(0x727AC0, 0x727B40) (cache range), 0x326E90(), copies the 64 bytes at 0x727AC0 to 0x727B40, 0x326EE0()
// (with the last doubleword copied in a0); returns 1 when the word at 0x727B40 + i * 4 is 1, else 3
#include "decomp_d.h"
namespace fn_002f8550 {
PS2X_DECOMP(0x2F8550, GetSlotState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t i = arg(ctx, 0), from = 0x727AC0u, to = 0x727B40u;
    jal(rdram, ctx, runtime, 0x321B90u, {from, from + 0x80});
    jal(rdram, ctx, runtime, 0x326E90u);
    uint64_t last = 0;
    for (uint32_t k = 0; k < 0x40; k += 8)
    {
        last = g.ldu64(from + k);
        g.stu64(to + k, last);
    }
    setReg64(ctx, 4, last);
    setReg(ctx, 5, to);
    setReg(ctx, 6, from);
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, g.ld32(to + (i << 2)) == 1 ? 1u : 3u);
}
} // namespace fn_002f8550

// ===== 0x2F8668 SendRpc131C (was 002f8668_SendRpc131C.cpp) =====
// 0x2F8668 SendRpc131C (handle, kind, req, data, t0): 0 with the message 0x6B0458 (0x2F87C8) when the request's length (req->+0) is above 0x2080;
// under the semaphore 0x727B80 (0x321360 / 0x321340), 0 with the message 0x6B0488 when the RPC is busy (0x324DB8(0x725710)
// is 1); else the block at 0x725880 gets handle, kind, the length and the data bytes (+0xC), then SifCallRpc (0x324BB8(
// 0x725710, 0x8000131C, 1, block, 0x2090, block, 0x2090, t0), stack 0): 1, or 0 when that fails
#include "decomp_d.h"
namespace fn_002f8668 {
PS2X_DECOMP(0x2F8668, SendRpc131C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t handle = arg(ctx, 0), kind = arg(ctx, 1), req = arg(ctx, 2), data = arg(ctx, 3);
    const uint64_t t0 = reg64(ctx, 8);
    const uint32_t block = 0x725880u, client = 0x725710u, sema = 0x727B80u;
    const uint32_t length = g.ld32(req);
    if (!(static_cast<int32_t>(length) < 0x2081))
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0458u, length});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    jal(rdram, ctx, runtime, 0x324DB8u, {client});
    if (reg64(ctx, 2) == 1)
    {
        setReg(ctx, 7, 0x720000u);
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0488u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
        ret(ctx, 0);
        return;
    }
    g.st32(block, handle);
    g.st32(block + 4, kind);
    g.st32(block + 8, g.ld32(req));
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(req)); ++k)
        g.st8(block + 0xC + static_cast<uint32_t>(k), g.ld8(data + static_cast<uint32_t>(k)));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x2090);
    setReg(ctx, 9, block);
    setReg(ctx, 10, 0x2090);
    setReg64(ctx, 11, t0);
    jal(rdram, ctx, runtime, 0x324BB8u, {client, 0x8000131Cu, 1u, block});
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const bool failed = static_cast<int32_t>(reg(ctx, 2)) < 0;
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    ret(ctx, failed ? 0u : 1u);
}
} // namespace fn_002f8668

// ===== 0x2F87C8 DebugPrintf2 (was 002f87c8_DebugPrintf2.cpp) =====
// 0x2F87C8 DebugPrintf2(format, ...): another empty debug print (it only saves its arguments in its own stack frame).
#include "ps2x_decomp.h"
namespace fn_002f87c8 {
PS2X_DECOMP(0x2F87C8, DebugPrintf2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_002f87c8

// ===== 0x2F87F0 BindRpc701 (was 002f87f0_BindRpc701.cpp) =====
// 0x2F87F0 BindRpc701 (): 0x324390(0), then binds the RPC client 0x727C40 to server 0x80000701 (0x3249D8(client, id, 0)) until its server
// field (+0x24) is set, waiting 10000 loop turns between tries; -1 (with the message 0x6B04C8 printed, 0x323AF0) when the
// bind fails; then clears the words at 0x686668 and 0x68666C, 0x3215A0(0) and returns 0
#include "decomp_d.h"
namespace fn_002f87f0 {
PS2X_DECOMP(0x2F87F0, BindRpc701, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t client = 0x727C40u;
    jal(rdram, ctx, runtime, 0x324390u, {0u});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000701u, 0u});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            jal(rdram, ctx, runtime, 0x323AF0u, {0x6B04C8u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        for (volatile int32_t wait = 10000; wait != -1; wait = wait - 1)
        {
        }
        if (g.ld32(client + 0x24) != 0)
            break;
    }
    g.st32(0x686668u, 0);
    g.st32(0x68666Cu, 0);
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    ret(ctx, 0);
}
} // namespace fn_002f87f0

// ===== 0x2F88B0 McCallRpc (was 002f88b0_McCallRpc.cpp) =====
// 0x2F88B0 McCallRpc (nowait, cmd, ...) (the memory card client): the request block 0x727C00 points at itself and gets the six
// argument words (+4..); a waited call (nowait 0) runs with the client's gp (0x68666C) when 0x686668 is set; commands
// 0x8160 / 0x8170 first swap in a new callback and data (0x686680.. / 0x686684.. / 0x686688.., with the caller's gp) and
// return the old callback; RPC 0x324BB8 (client 0x727C40): 0x8130 / 0x81A0 / 0x81B0 send cmd | arg 0 with 0x40 bytes,
// 0x8140 sends arg 1 | 0x8140 with 0x40 bytes and returns 0; 0x81C0 / 0x81D0 send a list (count arg 1, 16-bit into the
// list's +2; 0x81D0 also +4 = arg 4) and answer into arg 2 (or the stack); 0x9000-0x90F0 send arg 0 / arg 1 sizes, others
// 0x40 bytes; returns the answer word
#include "decomp_d.h"
namespace fn_002f88b0 {
PS2X_DECOMP(0x2F88B0, McCallRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint64_t nowait = reg64(ctx, 4);
    for (int i = 0; i < 7; ++i)
        g.st64(frame.at(0xC8 + i * 8), reg64(ctx, 5 + i)); // a1..t3: cmd and the variable arguments
    const uint32_t block = 0x727C00u, client = 0x727C40u;
    const uint32_t cmd = g.ld32(frame.at(0xC8));
    g.st32(block, block);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(block + 4 + i * 4, g.ld32(frame.at(0xD0 + i * 8)));
    setReg(ctx, 3, frame.at(0x100));
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 6, block + 0x1C); // left from the copy loop
    uint32_t wait = 0, useGp = 0;
    if (nowait == 0)
    {
        wait = 1;
        useGp = g.ld32(0x686668u);
    }
    uint32_t old = 0;
    const uint32_t gp = reg(ctx, 28);
    if (cmd == 0x8160)
    {
        const uint32_t data = g.ld32(block + 0xC);
        if (g.ld32(block + 4) == 0)
        {
            old = g.ld32(0x686680u);
            g.st32(0x686680u, g.ld32(block + 8));
            g.st32(0x68668Cu, data);
            g.st32(0x686698u, gp);
        }
        else
        {
            old = g.ld32(0x686684u);
            g.st32(0x686684u, g.ld32(block + 8));
            g.st32(0x686690u, data);
            g.st32(0x68669Cu, gp);
        }
    }
    else if (cmd == 0x8170)
    {
        const uint32_t data = g.ld32(block + 8), fn = g.ld32(block + 4);
        old = g.ld32(0x686688u);
        g.st32(0x686688u, fn);
        g.st32(0x686694u, data);
        g.st32(0x6866A0u, gp);
    }
    g.st32(frame.at(0x10), 0);
    uint64_t savedGp = 0;
    auto enter = [&]() {
        if (useGp != 0)
        {
            savedGp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(0x68666Cu));
        }
    };
    auto leave = [&]() {
        if (useGp != 0)
            setReg64(ctx, 28, savedGp);
    };
    auto call = [&](uint32_t fno, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t stack) {
        g.st32(frame.at(0), stack);
        setReg(ctx, 8, t0);
        setReg(ctx, 9, t1);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, useGp);
        jal(rdram, ctx, runtime, 0x324BB8u, {client, fno, wait, a3});
    };
    if (cmd == 0x8130 || cmd == 0x81A0 || cmd == 0x81B0)
    {
        enter();
        call(cmd | g.ld32(block + 4), g.ld32(block + 8), 0x40, block, 0x40, g.ld32(block));
        leave();
        g.st32(frame.at(0x10), g.ld32(block));
    }
    else if (cmd == 0x8140)
    {
        enter();
        const uint32_t data = g.ld32(block + 8);
        call(g.ld32(block + 4) | 0x8140, block, 0x40, data, 0x40, data);
        leave();
    }
    else if (cmd == 0x81C0 || cmd == 0x81D0)
    {
        const uint32_t list = g.ld32(block + 4);
        g.st16(list + 2, g.ld16(block + 8));
        if (cmd == 0x81D0)
            g.st32(list + 4, g.ld32(block + 0x14));
        uint32_t recv = g.ld32(block + 0xC), recvSize = g.ld32(block + 0x10);
        if (recv == 0)
        {
            recv = frame.at(0x10);
            recvSize = 4;
        }
        enter();
        call(cmd, g.ld32(block + 4), (g.ld32(block + 8) + 1) << 3, recv, recvSize, block);
        leave();
        const uint32_t answerAt = g.ld32(block + 0xC);
        if (answerAt != 0)
            g.st32(frame.at(0x10), g.ld32(answerAt));
    }
    else
    {
        enter();
        if (cmd - 0x9000u < 0xF1)
            call(cmd, g.ld32(block + 4), g.ld32(block + 8), block, 0x10, block);
        else
            call(cmd, block, 0x40, block, 0x10, block);
        leave();
        g.st32(frame.at(0x10), g.ld32(block));
    }
    if (cmd == 0x8160 || cmd == 0x8170)
        g.st32(frame.at(0x10), old);
    ret(ctx, g.ld32(frame.at(0x10)));
}
} // namespace fn_002f88b0

// ===== 0x2F8C40 SetupIpuOutput (was 002f8c40_SetupIpuOutput.cpp) =====
// 0x2F8C40 SetupIpuOutput (dec): sets the IPU control's bit 23; output mode +0x87C 0: scratchpad buffers (+0x830 0x70003600, +0x5A0 /
// +0x5A4 0x70000000 / 0x70001800, +0x6E0 / +0x6E4 0x70001B00 / 0x70003300); 1: buffers inside dec as uncached addresses (+0x5A4
// +0x880, +0x6E4 +0xB80, +0x830 = dec + 0xE80, +0x5A0 / +0x6E0 = 0); both clear +0x820; another mode reports 0x6B0530 (0x2FDD70)
#include "decomp_d.h"
namespace fn_002f8c40 {
PS2X_DECOMP(0x2F8C40, SetupIpuOutput, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFF7FFFFFu) | 0x800000u);
    const uint32_t mode = g.ld32(dec + 0x87C);
    if (mode == 0)
    {
        g.st32(dec + 0x830, 0x70003600u);
        g.st32(dec + 0x5A0, 0x70000000u);
        g.st32(dec + 0x5A4, 0x70001800u);
        g.st32(dec + 0x6E0, 0x70001B00u);
        g.st32(dec + 0x6E4, 0x70003300u);
        g.st32(dec + 0x820, 0);
        ret(ctx, 0x70003600u);
        return;
    }
    if (mode == 1)
    {
        const auto uncached = [](uint32_t a) { return (a & 0x0FFFFFFFu) | 0x30000000u; };
        g.st32(dec + 0x830, dec + 0xE80);
        g.st32(dec + 0x5A4, uncached(dec + 0x880));
        g.st32(dec + 0x6E4, uncached(dec + 0xB80));
        g.st32(dec + 0x820, 0);
        g.st32(dec + 0x5A0, 0);
        g.st32(dec + 0x6E0, 0);
        ret(ctx, dec + 0xE80);
        return;
    }
    setReg(ctx, 4, dec);
    setReg(ctx, 5, 0x6B0530u);
    setReg(ctx, 6, 0x800000u);
    setReg(ctx, 7, dec);
    tailJump(ctx, 0x2FDD70u);
}
} // namespace fn_002f8c40

// ===== 0x2F8D10 sceMpegCreate (was 002f8d10_sceMpegCreate.cpp) =====
// 0x2F8D10 sceMpegCreate (mp, work, size) (libmpeg): work is cleared (0x3124F4(work, 0)) and aligned to 4; with under 0x19A0 bytes
// left an error is printed (0x2FDD70(work, 0x6B0598, left)) and 0 returned; else mp +0x40 = the decoder (the aligned work),
// the buffer after it set up (0x2F9C30(decoder + 0x118, decoder + 0x19A0, left - 0x19A0)), mp's words and the decoder's
// fields cleared or set to -1 (callbacks 0x2F9CD8 / 0x2F9D00 at +0x24 / +0x30), 0x2F9C68(decoder, decoder + 0x118, 0x800,
// 8, 0x2F9D00) (its answer to +0x60), 0x2F8C40(decoder), 0x2F98C8(mp), 0x2F9AE0(mp), the nine block pointers at +0x1C8..,
// 0x2F9C48(decoder + 0x118, ...); a decoder not on a 64-byte line is reported (0x2FDDC8(decoder, 0x6B0548, misalign)) and
// 0 returned; else 1
#include "decomp_d.h"
namespace fn_002f8d10 {
PS2X_DECOMP(0x2F8D10, sceMpegCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t mp = arg(ctx, 0), work = arg(ctx, 1), size = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x3124F4u, {work, 0});
    const uint32_t dec = (work + 3) >> 2 << 2;
    const uint32_t left = size - (dec - work);
    if (static_cast<int32_t>(left) < 0x19A0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0598u, left});
        ret(ctx, 0);
        return;
    }
    const uint32_t buffer = dec + 0x118;
    g.st32(mp + 0x40, dec);
    jal(rdram, ctx, runtime, 0x2F9C30u, {buffer, dec + 0x19A0, left - 0x19A0});
    g.st32(mp + 0, 0);
    g.st32(mp + 4, 0);
    g.st32(mp + 8, 0);
    g.st64(mp + 0x10, ~0ull);
    g.st64(mp + 0x18, ~0ull);
    g.st64(mp + 0x20, 0);
    g.st64(mp + 0x28, ~0ull);
    g.st64(mp + 0x30, ~0ull);
    g.st64(mp + 0x38, 0);
    for (uint32_t o = 0xC8; o <= 0xFC; o += 4)
        g.st32(dec + o, 0);
    g.st32(dec + 0x108, 0);
    g.st32(dec + 0xC, 0);
    g.st32(dec + 0x18, 0);
    g.st32(dec + 0x3C, 0);
    g.st32(dec + 0x48, 0);
    g.st32(dec + 0x54, 0);
    g.st64(dec + 0x100, ~0ull);
    g.st32(dec + 0x24, 0x2F9CD8u);
    g.st32(dec + 0x30, 0x2F9D00u);
    setReg(ctx, 8, 0x2F9D00u);
    const uint32_t made = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, 0x800, 8});
    g.st32(dec + 0x64, 0);
    g.st32(dec + 0x10C, 0);
    g.st32(dec + 0x110, 0);
    g.st32(dec + 0x114, 0);
    g.st32(dec + 0x8C, 0);
    g.st64(dec + 0x90, 0);
    g.st32(dec + 0x98, 0xFFFFFFFFu);
    g.st64(dec + 0xA0, 0);
    g.st32(dec + 0x9C, 0);
    g.st32(dec + 0xC0, 0);
    g.st32(dec + 0xA8, 0xFFFFFFFFu);
    g.st32(dec + 0xAC, 0xFFFFFFFFu);
    g.st32(dec + 0xB0, 0xFFFFFFFFu);
    g.st32(dec + 0x868, mp);
    g.st32(dec + 0x60, made);
    g.st32(dec + 0xC4, 1);
    jal(rdram, ctx, runtime, 0x2F8C40u, {dec});
    jal(rdram, ctx, runtime, 0x2F98C8u, {mp});
    jal(rdram, ctx, runtime, 0x2F9AE0u, {mp});
    g.st32(dec + 0x1C8, dec + 0x1F8);
    g.st32(dec + 0x1CC, dec + 0x260);
    g.st32(dec + 0x1D4, dec + 0x2C8);
    g.st32(dec + 0x1D8, dec + 0x330);
    g.st32(dec + 0x1DC, dec + 0x398);
    g.st32(dec + 0x1E4, dec + 0x400);
    g.st32(dec + 0x1E8, dec + 0x468);
    g.st32(dec + 0x1EC, dec + 0x4D0);
    g.st32(dec + 0x1F4, dec + 0x538);
    setReg(ctx, 8, dec + 0x400);
    setReg(ctx, 9, dec + 0x468);
    setReg(ctx, 10, dec + 0x4D0);
    setReg(ctx, 11, dec + 0x538);
    jal(rdram, ctx, runtime, 0x2F9C48u, {buffer, dec + 0x2C8, dec + 0x330, dec + 0x398});
    g.st32(dec + 0x860, 0xFFFFFFFFu);
    g.st32(dec + 0x85C, 0);
    g.st32(dec + 0x864, 0);
    const uint32_t misalign = dec & 0x3C;
    if (misalign != 0)
    {
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0548u, misalign});
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
} // namespace fn_002f8d10

// ===== 0x2F8F48 ResetIpuChannels (was 002f8f48_ResetIpuChannels.cpp) =====
// 0x2F8F48 ResetIpuChannels (dec): +0x828 = 1, +0x1C0 = 0; with interrupts off and DMA suspended stops the IPU DMA channels and the
// 0x1000D400 channel, clears all three counts, resets the IPU, then goes on to 0x302F00(0, 0)
#include "decomp_d.h"
namespace fn_002f8f48 {
PS2X_DECOMP(0x2F8F48, ResetIpuChannels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    g.st32(dec + 0x828, 1);
    g.st32(dec + 0x1C0, 0);
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 6, kEnabler); // left in a2 / a3 / t0 for the next function
    setReg(ctx, 7, kEnablew);
    setReg(ctx, 8, 0x10000u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kToChcr, 0);
    g.st32(0x1000D400u, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    g.st32(0x1000D420u, 0);
    g.st32(kIpuCtrl, 0x40000000u);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0);
    tailJump(ctx, 0x302F00u);
}
} // namespace fn_002f8f48

// ===== 0x2F9010 MpegGetPicture_2F9010 (was 002f9010_MpegGetPicture_2F9010.cpp) =====
// 0x2F9010 MpegGetPicture_2F9010(mpeg): libmpeg's sceMpegGetPicture: decodes until a picture is done. The
// decoder state is mpeg +0x40 (d): d +0 (done) = 0. An image buffer (d +0xEC) not 64-byte aligned is reported
// (ReportFormatted_2FDDC8, "image buffer needs to be aligned to 64byte boundary(0x%08x)") and -1 returned; a
// decoder left aborted (d +0x878) prints "Need to re-setup libipu since sceMpegGetPicture was aborted" and returns
// -1. Then, with d +0x834 = 0, it steps the stream (0x302808: below 0 returns -1; repeated while it reports more
// than 0, d +0x184 differs from d +0xE8 and d +0x858 is set) and acts on the answer: 0 finishes the picture
// (FinishDecode_2FA698, done = 1); 1 starts the counters d +0xB4/+0xB8/+0xBC at 0 and resets the first part
// (ResetByMode_2F9A98 with 0 and d +0xA8, then +0xB4 + 1); 2 and 3/4 reset the next parts (+0xB8 with +0xAC, +0xBC
// with +0xB0). A reset that answers -1 skips the next step. An abort met on the way prints "sceMpegGetPicture is
// aborted" and returns -1; d +0x834 or done ends it with 1.
#include "ps2x_decomp.h"
namespace fn_002f9010 {
PS2X_DECOMP(0x2F9010, MpegGetPicture_2F9010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mpeg = arg(ctx, 0);
    const uint32_t d = g.ld32(mpeg + 0x40);
    g.st32(d, 0);
    const uint32_t image = g.ld32(d + 0xEC);
    if (image & 0x3F)
    {
        call(rdram, ctx, runtime, 0x2FDDC8u, {d, 0x6B05C0u, image});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(d + 0x878) != 0)
    {
        setReg(ctx, 6, image); // (a2 as the game leaves it)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6B0600u});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(d + 0x834, 0);
    setReg(ctx, 6, image); // (a2 as the game leaves it for the first step)
    int32_t step = 1;
    uint32_t reset = 0;
    do
    {
        if (reset != 0xFFFFFFFFu)
        {
            do
            {
                call(rdram, ctx, runtime, 0x302808u, {d});
                step = static_cast<int32_t>(reg(ctx, 2));
                if (step < 0)
                {
                    ret(ctx, 0xFFFFFFFFu);
                    return;
                }
            } while (step != 0 && g.ld32(d + 0x184) != g.ld32(d + 0xE8) && g.ld32(d + 0x858) != 0);
        }
        switch (step)
        {
        case 0:
            call(rdram, ctx, runtime, 0x2FA698u, {mpeg});
            g.st32(d, 1);
            break;
        case 1:
            g.st32(d + 0xBC, 0);
            g.st32(d + 0xB8, 0);
            g.st32(d + 0xB4, 0);
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, 0, g.ld32(d + 0xA8)});
            reset = reg(ctx, 2);
            g.st32(d + 0xB4, g.ld32(d + 0xB4) + 1);
            break;
        case 2:
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, g.ld32(d + 0xB8), g.ld32(d + 0xAC)});
            reset = reg(ctx, 2);
            g.st32(d + 0xB8, g.ld32(d + 0xB8) + 1);
            break;
        case 3:
        case 4:
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, g.ld32(d + 0xBC), g.ld32(d + 0xB0)});
            reset = reg(ctx, 2);
            g.st32(d + 0xBC, g.ld32(d + 0xBC) + 1);
            break;
        default:
            break;
        }
        if (g.ld32(d + 0x878) != 0)
        {
            call(rdram, ctx, runtime, 0x323AF0u, {0x6B0640u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(d + 0x834) != 0)
            break;
    } while (g.ld32(d) == 0);
    ret(ctx, 1);
}
} // namespace fn_002f9010

// ===== 0x2F91C8 MpegPickOutputPicture (was 002f91c8_MpegPickOutputPicture.cpp) =====
// 0x2F91C8 MpegPickOutputPicture (dec, keep) (libmpeg, leaf): with picture structure s (+0x184) and type t (+0x160): a B picture (3) shows the
// current frames (+0x1D4 / +0x1E4 / +0x1F4 to +0x1D0 / +0x1E0 / +0x1F0), drops the skip flags (+0xFC, +0x1B8, +0x1B4)
// once +0xB4 + +0xB8 reaches 2 (frame) or 4, clears the three frames' ready words (+0x28) when no flag is left, and is
// done (1) when the needed fields are ready; other pictures swap the frame pairs (unless keep) and show the older ones;
// the chosen output (by s: +0x1E0, +0x1F0, +0x1D0; none: address 0) gets ready = 0 and the picture's times (+0x838,
// +0x840), type, structure and the 13 header words; returns 1 when a whole picture is ready, else 0
#include "decomp_d.h"
namespace fn_002f91c8 {
PS2X_DECOMP(0x2F91C8, MpegPickOutputPicture, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), keep = arg(ctx, 1);
    uint32_t structure = g.ld32(dec + 0x184);
    const uint32_t type = g.ld32(dec + 0x160);
    const int32_t fields = structure == 3 ? 2 : 4;
    uint32_t done = 0;
    auto ready = [&](uint32_t frameAt) { return g.ld32(g.ld32(dec + frameAt) + 0x28); };
    if (type == 3)
    {
        const int32_t sum = static_cast<int32_t>(g.ld32(dec + 0xB4) + g.ld32(dec + 0xB8));
        g.st32(dec + 0x1D0, g.ld32(dec + 0x1D4));
        g.st32(dec + 0x1E0, g.ld32(dec + 0x1E4));
        g.st32(dec + 0x1F0, g.ld32(dec + 0x1F4));
        if (!(sum < fields))
        {
            g.st32(dec + 0xFC, 0);
            g.st32(dec + 0x1B8, 0);
            g.st32(dec + 0x1B4, 0);
        }
        if ((g.ld32(dec + 0xFC) == 0 && g.ld32(dec + 0x1B8) == 0) || g.ld32(dec + 0x1B4) != 0)
            g.st32(dec + 0xFC, 0);
        else
        {
            g.st32(g.ld32(dec + 0x1C8) + 0x28, 0);
            g.st32(g.ld32(dec + 0x1D8) + 0x28, 0);
            g.st32(g.ld32(dec + 0x1E8) + 0x28, 0);
            structure = g.ld32(dec + 0x184);
            g.st32(dec + 0xFC, 0);
        }
        g.st32(dec + 0x1B8, 0);
        uint32_t other = 0;
        bool check = true;
        if (structure == 3)
        {
            if (ready(0x1C8) != 1 && g.ld32(dec + 0x1B4) == 0)
                check = false;
            other = 0x1CC;
        }
        else
        {
            if (!(ready(0x1D8) == 1 && ready(0x1E8) == 1) && g.ld32(dec + 0x1B4) == 0)
                check = false;
            else if (ready(0x1DC) != 1)
                check = false;
            other = 0x1EC;
        }
        if (check)
            done = ready(other) == 1 ? 1u : 0u;
    }
    else
    {
        if (keep == 0)
        {
            const uint32_t y = g.ld32(dec + 0x1C8), yOld = g.ld32(dec + 0x1CC);
            g.st32(dec + 0x1CC, y);
            const uint32_t u = g.ld32(dec + 0x1D8), uOld = g.ld32(dec + 0x1DC);
            g.st32(dec + 0x1DC, u);
            const uint32_t v = g.ld32(dec + 0x1E8), vOld = g.ld32(dec + 0x1EC);
            g.st32(dec + 0x1C8, yOld);
            g.st32(dec + 0x1D8, uOld);
            g.st32(dec + 0x1E8, vOld);
            g.st32(dec + 0x1EC, v);
        }
        const uint32_t y = g.ld32(dec + 0x1CC), u = g.ld32(dec + 0x1DC), v = g.ld32(dec + 0x1EC);
        g.st32(dec + 0x1D0, y);
        g.st32(dec + 0x1E0, u);
        g.st32(dec + 0x1F0, v);
        if (structure == 3)
        {
            if (type != 2)
                done = 1;
            else if (g.ld32(g.ld32(dec + 0x1C8) + 0x28) == 1)
                done = 1;
        }
        else
        {
            const uint32_t field = structure != 1 ? u : v;
            if (type != 2)
                done = 1;
            else if (keep != 0 && g.ld32(field + 0x28) == 1)
                done = 1;
            else if (ready(0x1D8) == 1 && ready(0x1E8) == 1)
                done = 1;
        }
    }
    uint32_t out = 0;
    if (structure == 2)
        out = g.ld32(dec + 0x1F0);
    else if (static_cast<int32_t>(structure) < 3 ? structure == 1 : structure == 3)
        out = g.ld32(dec + (structure == 1 ? 0x1E0 : 0x1D0));
    g.st32(out + 0x28, 0); // no output frame for an odd structure: the game writes at address 0x28
    g.st64(out + 0x18, g.ld64(dec + 0x838));
    g.st32(out + 0x2C, g.ld32(dec + 0x160));
    g.st64(out + 0x20, g.ld64(dec + 0x840));
    g.st32(out + 0x30, g.ld32(dec + 0x184));
    g.st32(out + 0x34, g.ld32(dec + 0x14C));
    g.st32(out + 0x38, g.ld32(dec + 0x198));
    g.st32(out + 0x3C, g.ld32(dec + 0x188));
    g.st32(out + 0x40, g.ld32(dec + 0x194));
    g.st32(out + 0x44, g.ld32(dec + 0x19C));
    g.st32(out + 0x48, g.ld32(dec + 0x1A0));
    g.st32(out + 0x4C, g.ld32(dec + 0x1A4));
    g.st32(out + 0x50, g.ld32(dec + 0x1A8));
    g.st32(out + 0x54, g.ld32(dec + 0x1AC));
    g.st32(out + 0x58, g.ld32(dec + 0x1B0));
    g.st32(out + 0x5C, g.ld32(dec + 0x158));
    g.st32(out + 0x60, g.ld32(dec + 0x15C));
    ret(ctx, done);
}
} // namespace fn_002f91c8

// ===== 0x2F9480 AdvanceStreamFrame (was 002f9480_AdvanceStreamFrame.cpp) =====
// 0x2F9480 AdvanceStreamFrame (h, frame, last): for the stream s = h->+0x40: before the last frame (or last = -1) starts it if idle (h+8 = 0,
// s+8 = 1), runs 0x2F91C8(s, 0) and, when that gives something, 0x2F9B60(s) (the result: whether it did); else runs
// 0x2F91C8(s, 0) (the result) and the owner's callback s+0x18 (with its gp s+0x20) as (h, &one, s+0x1C); then, unless
// s+0x878 is set (then 0), 0x2FA758(s, s+0x128, s+4), toggles s+0x130 (not in state 3 or after the callback),
// h+8 = s+0x128 - s+0xC0, and while s+0x130 is clear moves s+0x128 and s+4 on by one
#include "decomp_d.h"
namespace fn_002f9480 {
PS2X_DECOMP(0x2F9480, AdvanceStreamFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), h = arg(ctx, 0);
    const uint64_t h64 = reg64(ctx, 4), last = reg64(ctx, 6);
    const uint32_t s = g.ld32(h + 0x40);
    bool calledBack = false;
    uint64_t result;
    if (last == ~0ull || static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(last))
    {
        if (g.ld32(s + 8) == 0)
        {
            g.st32(h + 8, 0);
            g.st32(s + 8, 1);
        }
        jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
        result = 0;
        if (reg64(ctx, 2) != 0)
        {
            jal(rdram, ctx, runtime, 0x2F9B60u, {s});
            result = reg64(ctx, 2) != 0;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
        result = reg64(ctx, 2);
        g.st32(sp, 1);
        calledBack = true; // (s0 = 1 from here on in the game, callback or not)
        const uint32_t owner = h64 != 0 ? g.ld32(h + 0x40) : 0;
        if (owner != 0 && g.ld32(owner + 0x18) != 0)
        {
            const uint32_t fn = g.ld32(owner + 0x18);
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(owner + 0x20));
            setReg(ctx, 7, fn);  // a3 and t0 as the game leaves them
            setReg(ctx, 8, 12);
            jal(rdram, ctx, runtime, fn, {h, sp, g.ld32(owner + 0x1C)});
            setReg64(ctx, 28, gp);
        }
    }
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FA758u, {s, g.ld32(s + 0x128), g.ld32(s + 4)});
    if (g.ld32(s + 0x184) != 3 && !calledBack)
        g.st32(s + 0x130, g.ld32(s + 0x130) == 0);
    g.st32(h + 8, g.ld32(s + 0x128) - g.ld32(s + 0xC0));
    if (g.ld32(s + 0x130) == 0)
    {
        const uint32_t next = g.ld32(s + 0x128) + 1, count = g.ld32(s + 4) + 1;
        g.st32(s + 0x128, next);
        g.st32(s + 4, count);
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002f9480

// ===== 0x2F95F0 DecodeStreamFrame (was 002f95f0_DecodeStreamFrame.cpp) =====
// 0x2F95F0 DecodeStreamFrame (h, frame, last): for the stream s = h->+0x40 (s+0x130 cleared first): before the last frame (or last = -1) starts
// it if idle and runs 0x2F91C8(s, 0) then, when that gives something, 0x2F9B60(s); unless s+0x878 is set (0) sets s+0x130,
// reads a picture (0x302808; none: 0x2FA698(h), s+0 = 1, 0), checks its type against s+0x184 (2 when s+0xE8 is 1, else 1;
// else -1), runs 0x2F91C8(s, 1) / 0x2F9B60(s) (the result: whether that did something, before the last frame only), then
// 0x2FA758(s, s+0x128, s+4), clears s+0x130, h+8 = s+0x128 - s+0xC0, moves s+0x128 and s+4 on, and from the last frame on
// runs the owner's callback s+0x18 (gp s+0x20) as (h, &one, s+0x1C)
#include "decomp_d.h"
namespace fn_002f95f0 {
PS2X_DECOMP(0x2F95F0, DecodeStreamFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = reg(ctx, 29), h = arg(ctx, 0);
    const uint64_t h64 = reg64(ctx, 4), last = reg64(ctx, 6);
    const uint32_t s = g.ld32(h + 0x40);
    g.st32(s + 0x130, 0);
    const bool early = last == ~0ull || static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(last);
    if (g.ld32(s + 8) == 0)
    {
        g.st32(h + 8, 0);
        g.st32(s + 8, 1);
    }
    jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
    if (reg64(ctx, 2) != 0 && early)
        jal(rdram, ctx, runtime, 0x2F9B60u, {s});
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(s + 0x130, 1);
    jal(rdram, ctx, runtime, 0x302808u, {s});
    if (reg64(ctx, 2) == 0)
    {
        jal(rdram, ctx, runtime, 0x2FA698u, {h});
        g.st32(s, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t expected = g.ld32(s + 0xE8) != 1 ? 1u : 2u;
    if (g.ld32(s + 0x184) != expected)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F91C8u, {s, 1});
    uint32_t result = 0;
    if (reg64(ctx, 2) != 0 && early)
    {
        jal(rdram, ctx, runtime, 0x2F9B60u, {s});
        if (reg64(ctx, 2) != 0)
            result = 1;
    }
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FA758u, {s, g.ld32(s + 0x128), g.ld32(s + 4)});
    const uint32_t at = g.ld32(s + 0x128), base = g.ld32(s + 0xC0);
    g.st32(s + 0x130, 0);
    g.st32(h + 8, at - base);
    const uint32_t next = g.ld32(s + 0x128) + 1, count = g.ld32(s + 4) + 1;
    g.st32(s + 0x128, next);
    g.st32(s + 4, count);
    if (!early)
    {
        g.st32(sp, 1);
        const uint32_t owner = h64 != 0 ? g.ld32(h + 0x40) : 0;
        if (owner != 0 && g.ld32(owner + 0x18) != 0)
        {
            const uint32_t fn = g.ld32(owner + 0x18);
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(owner + 0x20));
            setReg(ctx, 7, fn); // a3 and t0 as the game leaves them
            setReg(ctx, 8, 12);
            jal(rdram, ctx, runtime, fn, {h, sp, g.ld32(owner + 0x1C)});
            setReg64(ctx, 28, gp);
        }
    }
    ret(ctx, result);
}
} // namespace fn_002f95f0

// ===== 0x2F97B8 PauseIpuDma (was 002f97b8_PauseIpuDma.cpp) =====
// 0x2F97B8 PauseIpuDma (): with interrupts off and DMA suspended clears the start bit (8) of both IPU DMA channels, then clears
// their counts and runs 0x302FE0; returns 1
#include "decomp_d.h"
namespace fn_002f97b8 {
PS2X_DECOMP(0x2F97B8, PauseIpuDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, g.ld32(kFromChcr) & 0xFFFFFEFFu);
    g.st32(kToChcr, g.ld32(kToChcr) & 0xFFFFFEFFu);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    jal(rdram, ctx, runtime, 0x302FE0u);
    ret(ctx, 1);
}
} // namespace fn_002f97b8

// ===== 0x2F9868 Return1_2F9868 (was 002f9868_Return1_2F9868.cpp) =====
// 0x2F9868 Return1_2F9868 (): returns 1
#include "decomp_d.h"
namespace fn_002f9868 {
PS2X_DECOMP(0x2F9868, Return1_2F9868, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002f9868

// ===== 0x2F9878 StartCommand2F9010 (was 002f9878_StartCommand2F9010.cpp) =====
// 0x2F9878 StartCommand2F9010 (obj, addr, value): cmd = obj->+0x40: cmd->+0xC4 = 1, +0xEC = (addr & 0x0FFFFFFF) | 0x20000000 (an
// uncached address), +0xF8 = value, +0xF0 = +0xF4 = 0; then 0x2F9010(obj, that address, value, cmd)
#include "decomp_d.h"
namespace fn_002f9878 {
PS2X_DECOMP(0x2F9878, StartCommand2F9010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    const uint32_t cmd = g.ld32(obj + 0x40);
    const uint32_t uncached = (arg(ctx, 1) & 0x0FFFFFFFu) | 0x20000000u;
    g.st32(cmd + 0xC4, 1);
    g.st32(cmd + 0xEC, uncached);
    g.st32(cmd + 0xF8, value);
    g.st32(cmd + 0xF0, 0);
    g.st32(cmd + 0xF4, 0);
    jal(rdram, ctx, runtime, 0x2F9010u, {obj, uncached, value, cmd});
    retVoid(ctx);
}
} // namespace fn_002f9878

// ===== 0x2F98C8 ResetVideoDecoder (was 002f98c8_ResetVideoDecoder.cpp) =====
// 0x2F98C8 ResetVideoDecoder (player): clears the decoder ([player +0x40]: +0x878 error, +0, +4, +8, +0xC0, +0x98 = -1) and the
// player's +8, resets the IPU side (0x2F8F48), clears +0x858 and +0x128 and sets the IPU control's bit 23; returns 1
#include "decomp_d.h"
namespace fn_002f98c8 {
PS2X_DECOMP(0x2F98C8, ResetVideoDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t player = arg(ctx, 0), dec = g.ld32(player + 0x40);
    g.st32(dec + 0x878, 0);
    g.st32(dec, 0);
    g.st32(dec + 4, 0);
    g.st32(dec + 8, 0);
    g.st32(player + 8, 0);
    g.st32(dec + 0xC0, 0);
    g.st32(dec + 0x98, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x2F8F48u, {dec});
    g.st32(dec + 0x858, 0);
    g.st32(dec + 0x128, 0);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFF7FFFFFu) | 0x800000u);
    ret(ctx, 1);
}
} // namespace fn_002f98c8

// ===== 0x2F9948 Deref40_2F9948 (was 002f9948_Deref40_2F9948.cpp) =====
// 0x2F9948 Deref40_2F9948 (obj): the word at obj->+0x40
#include "decomp_d.h"
namespace fn_002f9948 {
PS2X_DECOMP(0x2F9948, Deref40_2F9948, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(arg(ctx, 0) + 0x40)));
}
} // namespace fn_002f9948

// ===== 0x2F9960 SetEntry2F9960 (was 002f9960_SetEntry2F9960.cpp) =====
// 0x2F9960 SetEntry2F9960 (obj, i, x, y): entry i (12 bytes) of the table at obj->+0x40: +0xC = x (its old value returned),
// +0x10 = y, +0x14 = gp
#include "decomp_d.h"
namespace fn_002f9960 {
PS2X_DECOMP(0x2F9960, SetEntry2F9960, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(arg(ctx, 0) + 0x40), off = arg(ctx, 1) * 0xCu;
    const uint32_t old = g.ld32(t + 0xC + off);
    g.st32(t + 0xC + off, arg(ctx, 2));
    g.st32(t + off + 0x10, arg(ctx, 3));
    g.st32(t + off + 0x14, reg(ctx, 28));
    ret(ctx, old);
}
} // namespace fn_002f9960

// ===== 0x2F99A8 CallModuleHandler (was 002f99a8_CallModuleHandler.cpp) =====
// 0x2F99A8 CallModuleHandler (module, &index): calls a loaded module's handler with the module's own gp: table = module->+0x40,
// entry = table + *index * 12; returns 0 for no module, no table or no handler (entry +0xC); else gp = entry +0x14 for the
// call, handler(module, &index, entry +0x10 (index read again), handler) and gp is put back; returns its v0
#include "decomp_d.h"
namespace fn_002f99a8 {
PS2X_DECOMP(0x2F99A8, CallModuleHandler, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t module = arg(ctx, 0), index = arg(ctx, 1);
    if (module == 0) { ret(ctx, 0); return; }
    const uint32_t table = g.ld32(module + 0x40);
    if (table == 0) { ret(ctx, 0); return; }
    const uint32_t entry = table + g.ld32(index) * 12;
    const uint32_t handler = g.ld32(entry + 0xC);
    if (handler == 0) { ret(ctx, 0); return; }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 28, g.ld32(entry + 0x14));
    const uint32_t param = g.ld32(table + g.ld32(index) * 12 + 0x10);
    setReg(ctx, 8, 12); // the handler also sees t0 = 12 (the entry size) and t1 = 0, as the game leaves them
    setReg(ctx, 9, 0);
    const uint32_t r = jal(rdram, ctx, runtime, handler, {module, index, param, handler});
    setReg64(ctx, 28, savedGp);
    ret(ctx, r);
}
} // namespace fn_002f99a8

// ===== 0x2F9A20 CallModuleStart (was 002f9a20_CallModuleStart.cpp) =====
// 0x2F9A20 CallModuleStart (module): like CallModuleHandler for the fixed entry 1 (index 1 kept in the 0x40-byte stack frame):
// handler = table +0x18, gp = table +0x20 for the call, handler(module, &index, table +0x1C, handler). Returns 1 always
#include "decomp_d.h"
namespace fn_002f9a20 {
PS2X_DECOMP(0x2F9A20, CallModuleStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t module = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(0), 1);
    if (module == 0) { ret(ctx, 1); return; }
    const uint32_t table = g.ld32(module + 0x40);
    if (table == 0) { ret(ctx, 1); return; }
    const uint32_t handler = g.ld32(table + 0x18);
    if (handler == 0) { ret(ctx, 1); return; }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 28, g.ld32(table + 0x20));
    const uint32_t index = g.ld32(frame.at(0));
    const uint32_t param = g.ld32(index * 12 + table + 0x10);
    setReg(ctx, 8, index * 12); // t0 is left as the offset, as the game does
    jal(rdram, ctx, runtime, handler, {module, frame.at(0), param, handler});
    setReg64(ctx, 28, savedGp);
    ret(ctx, 1);
}
} // namespace fn_002f9a20

// ===== 0x2F9A98 ResetByMode (was 002f9a98_ResetByMode.cpp) =====
// 0x2F9A98 ResetByMode (obj, ...): 0x2F9480(obj) when obj->+0x40->+0x184 is 3, else 0x2F95F0(obj) (a1, a2 passed through, a3 = obj)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f9a98 {
PS2X_DECOMP(0x2F9A98, ResetByMode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t mode = g.ld32(g.ld32(static_cast<uint32_t>(obj) + 0x40) + 0x184);
    setReg64(ctx, 7, obj);
    (static_cast<void>(jal(rdram, ctx, runtime, mode == 3 ? 0x2F9480u : 0x2F95F0u)), retVoid(ctx));
}
} // namespace fn_002f9a98

// ===== 0x2F9AE0 ClearSix2F9AE0 (was 002f9ae0_ClearSix2F9AE0.cpp) =====
// 0x2F9AE0 ClearSix2F9AE0 (obj): for the six pointers at obj->+0x40 + 0x1C8 0x1D8 0x1E8 0x1CC 0x1DC 0x1EC, the non-null ones get
// +0x28 = 0; returns 1
#include "decomp_d.h"
namespace fn_002f9ae0 {
PS2X_DECOMP(0x2F9AE0, ClearSix2F9AE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(arg(ctx, 0) + 0x40);
    for (uint32_t o : {0x1C8u, 0x1D8u, 0x1E8u, 0x1CCu, 0x1DCu, 0x1ECu})
    {
        const uint32_t p = g.ld32(t + o);
        if (p != 0)
            g.st32(p + 0x28, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_002f9ae0

// ===== 0x2F9B60 EndPicture (was 002f9b60_EndPicture.cpp) =====
// 0x2F9B60 EndPicture (dec): in mode 3 with an error pending (+0x130), reports 0x6B0678 (0x2FDD70) and clears it; picks the output by the
// mode (+0x184): 2 = +0x1F0, 1 = +0x1E0, 3 = +0x1D0, others +0x1D0 after reporting 0x6B0698; r = 0x2FEF98(dec), and when
// it is set the output's +0x28 = 1; returns r
#include "decomp_d.h"
namespace fn_002f9b60 {
PS2X_DECOMP(0x2F9B60, EndPicture, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    uint32_t mode = g.ld32(dec + 0x184);
    if (mode == 3 && g.ld32(dec + 0x130) != 0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0678u});
        g.st32(dec + 0x130, 0);
        mode = g.ld32(dec + 0x184);
    }
    uint32_t out;
    if (mode == 2)
        out = g.ld32(dec + 0x1F0);
    else if (mode == 1)
        out = g.ld32(dec + 0x1E0);
    else
    {
        out = g.ld32(dec + 0x1D0);
        if (mode != 3)
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0698u});
    }
    jal(rdram, ctx, runtime, 0x2FEF98u, {dec});
    if (reg64(ctx, 2) != 0)
        g.st32(out + 0x28, 1);
    retVoid(ctx);
}
} // namespace fn_002f9b60

// ===== 0x2F9C30 SetFourFields (was 002f9c30_SetFourFields.cpp) =====
// 0x2F9C30 SetFourFields(obj, value, value2): obj+0xC, +0 and +8 = a, obj+4 = b.
#include "ps2x_decomp.h"
namespace fn_002f9c30 {
PS2X_DECOMP(0x2F9C30, SetFourFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0xC, value);
    g.st32(obj + 4, value2);
    g.st32(obj, value);
    g.st32(obj + 8, value);
    retVoid(ctx);
}
} // namespace fn_002f9c30

// ===== 0x2F9C48 CopyField8ToC (was 002f9c48_CopyField8ToC.cpp) =====
// 0x2F9C48 CopyField8ToC(obj): obj+0xC = obj+8; returns it.
#include "ps2x_decomp.h"
namespace fn_002f9c48 {
PS2X_DECOMP(0x2F9C48, CopyField8ToC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 8);
    g.st32(obj + 0xC, t1);
    ret(ctx, t1);
}
} // namespace fn_002f9c48

// ===== 0x2F9C58 CopyFieldCTo8 (was 002f9c58_CopyFieldCTo8.cpp) =====
// 0x2F9C58 CopyFieldCTo8(obj): obj+8 = obj+0xC; returns it.
#include "ps2x_decomp.h"
namespace fn_002f9c58 {
PS2X_DECOMP(0x2F9C58, CopyFieldCTo8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xC);
    g.st32(obj + 8, t1);
    ret(ctx, t1);
}
} // namespace fn_002f9c58

// ===== 0x2F9C68 AllocAligned (was 002f9c68_AllocAligned.cpp) =====
// 0x2F9C68 AllocAligned (obj, area, base, align): rounds the used size area->+8 up to align (break on align 0, as the game does); when
// base + that fits before area start + size (+4, +0) it becomes the new used size and v0 = the rounded size; else
// 0x2FDD70(obj, 0x6B06B8) (an error) and 0
#include "decomp_d.h"
namespace fn_002f9c68 {
PS2X_DECOMP(0x2F9C68, AllocAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), area = arg(ctx, 1), base = arg(ctx, 2), align = arg(ctx, 3);
    setReg64(ctx, 8, reg64(ctx, 4)); // the game keeps obj in t0 (the error call sees it there)
    if (reg64(ctx, 7) == 0)
        divZeroBreak(rdram, ctx, runtime);
    const uint32_t used = g.ld32(area + 8);
    const uint32_t start = g.ld32(area + 4);
    const uint32_t blocks = divuLo(ctx, used + align - 1, align);
    const uint32_t end = g.ld32(area) + start;
    const uint32_t rounded = blocks * align;
    const uint32_t next = rounded + base;
    if (end < next)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {obj, 0x6B06B8u});
        ret(ctx, 0);
        return;
    }
    g.st32(area + 8, next);
    ret(ctx, rounded);
}
} // namespace fn_002f9c68

// ===== 0x2F9CD8 CallMember68_302CC8 (was 002f9cd8_CallMember68_302CC8.cpp) =====
// 0x2F9CD8 CallMember68_302CC8 (obj, ...): calls 0x302CC8(&obj->+0x40->+0x68, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_002f9cd8 {
PS2X_DECOMP(0x2F9CD8, CallMember68_302CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x302CC8u, {g.ld32(arg(ctx, 0) + 0x40) + 0x68});
    ret(ctx, 1);
}
} // namespace fn_002f9cd8

// ===== 0x2F9D00 CallMember68_302DB0 (was 002f9d00_CallMember68_302DB0.cpp) =====
// 0x2F9D00 CallMember68_302DB0 (obj, ...): calls 0x302DB0(&obj->+0x40->+0x68, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_002f9d00 {
PS2X_DECOMP(0x2F9D00, CallMember68_302DB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x302DB0u, {g.ld32(arg(ctx, 0) + 0x40) + 0x68});
    ret(ctx, 1);
}
} // namespace fn_002f9d00

// ===== 0x2F9D28 CopyFrameThroughScratchpad (was 002f9d28_CopyFrameThroughScratchpad.cpp) =====
// 0x2F9D28 CopyFrameThroughScratchpad (dec, frame): copies the decoded frame ([frame +0], rows [frame +0xC], width +0x10) to the output buffer
// (dec +0xEC, next pass at + [dec +0xF8] * 0xC0) through the scratchpad, one macroblock row at a time: DMA to the scratchpad
// (0x1000D400, QWC = row bytes / 16) and back out (0x1000D000), each started with interrupts off and waited for; a field picture
// (+0x184 not 3, +0xF4 set) is two passes of half-height rows with the output stride +0xF4 / 16 * 0xC0, else one pass (output stride
// +0xF4 / 16 * 0x180, or the row size when 0); returns the last [dec +0xF8] read
#include "decomp_d.h"
namespace fn_002f9d28 {
PS2X_DECOMP(0x2F9D28, CopyFrameThroughScratchpad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), pic = arg(ctx, 1);
    const auto dma = [&](uint32_t chcr, uint32_t addr, uint32_t qwc, uint32_t start) {
        const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(chcr + 0x80, 0);   // SADR
        g.st32(chcr + 0x10, addr); // MADR
        g.st32(chcr + 0x20, qwc);  // QWC
        g.st32(chcr, start);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
    };
    uint32_t from = g.ld32(pic) & 0x0FFFFFFFu, out = g.ld32(dec + 0xEC) & 0x0FFFFFFFu;
    const uint32_t stride = g.ld32(dec + 0xF4);
    uint32_t rowBytes, outStride, passes;
    if (g.ld32(dec + 0x184) != 3 && stride != 0)
    {
        outStride = static_cast<uint32_t>(static_cast<int32_t>(stride) >> 4) * 0xC0;
        rowBytes = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pic + 0x10)) >> 1) * 0x180;
        passes = 2;
    }
    else
    {
        rowBytes = g.ld32(pic + 0x10) * 0x180;
        outStride = stride != 0 ? static_cast<uint32_t>(static_cast<int32_t>(stride) >> 4) * 0x180 : rowBytes;
        passes = 1;
    }
    const uint32_t qwc = static_cast<uint32_t>(static_cast<int32_t>(rowBytes) >> 4);
    int32_t rows = static_cast<int32_t>(g.ld32(pic + 0xC));
    uint32_t last = 0;
    for (uint32_t pass = 0; pass < passes; pass++)
    {
        uint32_t to = out;
        for (int32_t r = 0; r < rows;)
        {
            dma(0x1000D400u, from, qwc, 0x101); // to the scratchpad
            from += rowBytes;
            r++;
            while (g.ld32(0x1000D400u) & 0x100)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
            dma(0x1000D000u, to, qwc, 0x100); // back out
            to += outStride;
            rows = static_cast<int32_t>(g.ld32(pic + 0xC));
            while (g.ld32(0x1000D000u) & 0x100)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
            while (g.ld32(0x1000D020u) != 0)
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            }
        }
        last = g.ld32(dec + 0xF8);
        out += last * 0xC0;
    }
    ret(ctx, last);
}
} // namespace fn_002f9d28

// ===== 0x2F9FB8 MpegSetPictureInfo (was 002f9fb8_MpegSetPictureInfo.cpp) =====
// 0x2F9FB8 MpegSetPictureInfo (dec, pic) (libmpeg): the stream time for mp (dec +0x868) +0x10: the picture's own (+0x18) when it has one or there is
// no running clock (+0x8C, +0x98 < 0); else the clock plus frames * rate (0x1F9390(+0x90, rate +0xA0) / 2, rounded
// by the low bits; +0x9C counts the odd halves); a pending time (+0x108 = 2, +0x100) replaces it; mp +0x18 / +0x20 get
// the picture's +0x20 and its packed flags; the rate (from 0x6866A8 by the flags) and header words go to the decoder;
// a picture that does not fit (+4 / +8 against +0xF0 / +0xF4, or +0xC * +0x10 against +0xF8) is reported (0x323AA8
// message 0x6B06D8, 0x2FDD70) and nothing more done; a whole one (+0x28 = 1) is output (0x2FA9A8 with +0xC4, else
// 0x2F9D28), the decoder state +8 becomes 2 (+0xC0 = +0x128) and +0x834 = 1
#include "decomp_d.h"
namespace fn_002f9fb8 {
PS2X_DECOMP(0x2F9FB8, MpegSetPictureInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x190);
    const uint32_t dec = arg(ctx, 0), pic = arg(ctx, 1);
    uint32_t mp = g.ld32(dec + 0x868);
    const uint32_t timeAt = mp + 0x10, infoAt = mp + 0x18, flagsAt = mp + 0x20;
    if (g.ld32(dec + 0x8C) == 0)
        g.st64(timeAt, g.ld64(pic + 0x18));
    else
    {
        const uint64_t own = g.ld64(pic + 0x18);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(own)) >= 0 || static_cast<int32_t>(g.ld32(dec + 0x98)) < 0)
            g.st64(timeAt, own);
        else
        {
            const uint64_t rate = sext(static_cast<uint32_t>(g.ld64(dec + 0xA0)));
            const uint64_t frames = g.ld64(dec + 0x90);
            const uint32_t odd = static_cast<uint32_t>(rate) & 1;
            const uint32_t round = odd & g.ld32(dec + 0x9C) & 1 & static_cast<uint32_t>(frames);
            setReg64(ctx, 4, frames);
            setReg64(ctx, 5, rate);
            jal(rdram, ctx, runtime, 0x1F9390u);
            const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2) >> 1);
            g.st64(mp + 0x10, sext(g.ld32(dec + 0x98) + half + round));
            const bool oddHalf = (odd & g.ld64(dec + 0x90)) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
        }
    }
    if (g.ld32(dec + 0x108) == 2)
    {
        const uint64_t pending = g.ld64(dec + 0x100);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(pending)) >= 0)
        {
            g.st64(timeAt, pending);
            g.st32(dec + 0x108, 0);
            g.st64(dec + 0x100, ~0ull);
        }
    }
    auto word = [&](uint32_t off) { return sext(g.ld32(pic + off)); };
    const uint64_t packed = (word(0x34) << 8) | word(0x2C) | (word(0x40) << 5) | (word(0x3C) << 6) | (word(0x38) << 7) |
                            (word(0x30) << 3);
    g.st64(infoAt, g.ld64(pic + 0x20));
    g.st64(flagsAt, packed);
    const uint32_t limit = g.ld32(dec + 0xF4);
    const uint32_t rateIndex = static_cast<uint32_t>(g.ld64(mp + 0x20) >> 5) & 0xF;
    g.st32(dec + 0x98, g.ld32(mp + 0x10));
    g.st32(dec + 0xE0, g.ld32(pic + 0x5C));
    g.st64(dec + 0xA0, g.ld32(0x6866A8u + rateIndex * 4));
    g.st32(dec + 0xE4, g.ld32(pic + 0x60));
    g.st32(dec + 0xC8, g.ld32(pic + 0x44));
    g.st32(dec + 0xCC, g.ld32(pic + 0x48));
    g.st32(dec + 0xD0, g.ld32(pic + 0x4C));
    g.st32(dec + 0xD4, g.ld32(pic + 0x50));
    g.st32(dec + 0xD8, g.ld32(pic + 0x54));
    g.st32(dec + 0xDC, g.ld32(pic + 0x58));
    bool fits;
    if (limit != 0)
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF0)) < static_cast<int32_t>(g.ld32(pic + 4))) &&
               !(static_cast<int32_t>(limit) < static_cast<int32_t>(g.ld32(pic + 8)));
    else
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF8)) < static_cast<int32_t>(g.ld32(pic + 0xC) * g.ld32(pic + 0x10)));
    if (!fits)
    {
        setReg(ctx, 8, g.ld32(pic + 8));
        jal(rdram, ctx, runtime, 0x323AA8u, {frame.at(0), 0x100, 0x6B06D8u, g.ld32(pic + 4)});
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, frame.at(0)});
        retVoid(ctx);
        return;
    }
    if (g.ld32(pic + 0x28) != 1)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(dec + 0xC4) != 0)
        jal(rdram, ctx, runtime, 0x2FA9A8u, {dec, pic});
    else
        jal(rdram, ctx, runtime, 0x2F9D28u, {dec, pic});
    if (g.ld32(dec + 8) != 2)
    {
        const uint32_t next = g.ld32(dec + 0x128);
        g.st32(dec + 8, 2);
        g.st32(dec + 0xC0, next);
    }
    g.st32(dec + 0x834, 1);
    ret(ctx, 1);
}
} // namespace fn_002f9fb8

// ===== 0x2FA278 MpegSetFieldPairInfo (was 002fa278_MpegSetFieldPairInfo.cpp) =====
// 0x2FA278 MpegSetFieldPairInfo (dec, pic1, pic2) (libmpeg): like MpegSetPictureInfo for a pair of field pictures (the first field
// is pic1 when dec +0x184 = 2, which also marks the flags with 0x40, else pic2): mp (dec +0x868) +0x10 gets the first
// field's time (its own +0x18, or the clock +0x98 plus 0x1F9390(+0x90, rate +0xA0) / 2 rounded; a pending +0x100 when
// +0x108 = 2), +0x18 / +0x20 its +0x20 and packed flags; the rate becomes 1 and +0x28 / +0x30 / +0x38 get the same for
// the second field (the clock plus +0x90 / 2); header words go to the decoder; a pic1 that does not fit is reported
// (0x323AA8 message 0x6B06D8, 0x2FDD70); a whole pair (+0x28 = 1 on both) is output with pic1's +0x10 doubled
// (0x2FA9A8 with +0xC4, else 0x2F9D28), the decoder state +8 becomes 2 (+0xC0 = +0x128) and +0x834 = 1
#include "decomp_d.h"
namespace fn_002fa278 {
PS2X_DECOMP(0x2FA278, MpegSetFieldPairInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1B0);
    const uint32_t dec = arg(ctx, 0), pic1 = arg(ctx, 1), pic2 = arg(ctx, 2);
    uint32_t fieldFlag = 0;
    uint32_t first, second;
    if (g.ld32(dec + 0x184) == 2)
    {
        fieldFlag = 0x40;
        first = pic1;
        second = pic2;
    }
    else
    {
        first = pic2;
        second = pic1;
    }
    g.st32(frame.at(0x100), fieldFlag);
    uint32_t mp = g.ld32(dec + 0x868);
    const uint32_t timeAt = mp + 0x10, infoAt = mp + 0x18, flagsAt = mp + 0x20;
    uint32_t clockOn = g.ld32(dec + 0x8C);
    // the first field's time
    if (clockOn == 0)
        g.st64(timeAt, g.ld64(first + 0x18));
    else
    {
        const uint64_t own = g.ld64(first + 0x18);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(own)) >= 0 || static_cast<int32_t>(g.ld32(dec + 0x98)) < 0)
            g.st64(timeAt, own);
        else
        {
            const uint64_t rate = sext(static_cast<uint32_t>(g.ld64(dec + 0xA0)));
            const uint64_t frames = g.ld64(dec + 0x90);
            const uint32_t odd = static_cast<uint32_t>(rate) & 1;
            const uint32_t round = odd & g.ld32(dec + 0x9C) & 1 & static_cast<uint32_t>(frames);
            setReg64(ctx, 4, frames);
            setReg64(ctx, 5, rate);
            setReg(ctx, 9, clockOn);
            jal(rdram, ctx, runtime, 0x1F9390u);
            const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2) >> 1);
            g.st64(mp + 0x10, sext(g.ld32(dec + 0x98) + half + round));
            const bool oddHalf = (odd & g.ld64(dec + 0x90)) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
            clockOn = g.ld32(dec + 0x8C);
        }
    }
    auto pending = [&](uint32_t at) {
        if (g.ld32(dec + 0x108) != 2)
            return;
        const uint64_t time = g.ld64(dec + 0x100);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(time)) >= 0)
        {
            g.st64(at, time);
            g.st32(dec + 0x108, 0);
            g.st64(dec + 0x100, ~0ull);
        }
    };
    auto word = [&](uint32_t pic, uint32_t off) { return sext(g.ld32(pic + off)); };
    auto packFlags = [&](uint32_t pic) {
        return (word(pic, 0x34) << 8) | word(pic, 0x2C) | (word(pic, 0x40) << 5) | (word(pic, 0x3C) << 6) |
               (word(pic, 0x38) << 7) | (word(pic, 0x30) << 3);
    };
    pending(timeAt);
    g.st64(infoAt, g.ld64(first + 0x20));
    g.st64(flagsAt, packFlags(first));
    const uint32_t mp2 = mp; // the second field's slots: +0x28 time, +0x30 info, +0x38 flags
    const int32_t firstTime = static_cast<int32_t>(g.ld32(mp2 + 0x10));
    g.st64(dec + 0xA0, 1);
    g.st32(dec + 0x98, static_cast<uint32_t>(firstTime));
    // the second field's time
    if (clockOn == 0)
        g.st64(mp2 + 0x28, g.ld64(second + 0x18));
    else
    {
        const uint64_t own = g.ld64(second + 0x18);
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(own)) >= 0 || firstTime < 0)
            g.st64(mp2 + 0x28, own);
        else
        {
            const uint64_t frames = g.ld64(dec + 0x90);
            const uint32_t round = g.ld32(dec + 0x9C) & 1 & static_cast<uint32_t>(frames);
            const uint32_t half = static_cast<uint32_t>(frames >> 1);
            g.st64(mp + 0x28, sext(static_cast<uint32_t>(firstTime) + round + half));
            const bool oddHalf = (g.ld64(dec + 0x90) & 1) != 0;
            mp = g.ld32(dec + 0x868);
            if (oddHalf)
                g.st32(dec + 0x9C, g.ld32(dec + 0x9C) + 1);
        }
    }
    pending(mp2 + 0x28);
    const uint64_t secondFlags = packFlags(second);
    g.st64(mp2 + 0x30, g.ld64(second + 0x20));
    g.st64(mp2 + 0x38, secondFlags);
    const uint32_t limit = g.ld32(dec + 0xF4);
    g.st64(dec + 0xA0, 1);
    g.st32(dec + 0x98, g.ld32(mp + 0x28));
    // both fields' flags get the field mark
    const uint64_t mark = sext(g.ld32(frame.at(0x100)));
    const uint64_t flags1 = g.ld64(mp + 0x20) | mark;
    const uint64_t flags2 = g.ld64(mp + 0x38);
    g.st32(dec + 0xE0, g.ld32(first + 0x5C));
    g.st64(mp + 0x20, flags1);
    g.st64(mp + 0x38, flags2 | mark);
    g.st32(dec + 0xE4, g.ld32(first + 0x60));
    g.st32(dec + 0xC8, g.ld32(first + 0x44));
    g.st32(dec + 0xCC, g.ld32(second + 0x48));
    g.st32(dec + 0xD4, g.ld32(first + 0x50));
    g.st32(dec + 0xD8, g.ld32(second + 0x54));
    // registers the packing leaves for the calls below
    setReg64(ctx, 6, (word(second, 0x40) << 5) | (word(second, 0x3C) << 6));
    setReg(ctx, 7, g.ld32(second + 0x2C));
    setReg(ctx, 8, g.ld32(frame.at(0x100)));
    setReg(ctx, 9, 1);
    setReg(ctx, 10, mp2 + 0x28);
    setReg(ctx, 11, mp2 + 0x30);
    bool fits;
    if (limit != 0)
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF0)) < static_cast<int32_t>(g.ld32(pic1 + 4))) &&
               !(static_cast<int32_t>(limit) < static_cast<int32_t>(g.ld32(pic1 + 8)));
    else
        fits = !(static_cast<int32_t>(g.ld32(dec + 0xF8)) < static_cast<int32_t>(g.ld32(pic1 + 0xC) * g.ld32(pic1 + 0x10)));
    if (!fits)
    {
        setReg(ctx, 8, g.ld32(pic1 + 8));
        jal(rdram, ctx, runtime, 0x323AA8u, {frame.at(0), 0x100, 0x6B06D8u, g.ld32(pic1 + 4)});
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, frame.at(0)});
        retVoid(ctx);
        return;
    }
    if (g.ld32(pic1 + 0x28) != 1)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(pic2 + 0x28) != 1)
    {
        ret(ctx, g.ld32(pic2 + 0x28));
        return;
    }
    g.st32(pic1 + 0x10, g.ld32(pic1 + 0x10) << 1); // a frame of two fields: twice the height
    if (g.ld32(dec + 0xC4) != 0)
        jal(rdram, ctx, runtime, 0x2FA9A8u, {dec, pic1});
    else
        jal(rdram, ctx, runtime, 0x2F9D28u, {dec, pic1});
    g.st32(pic1 + 0x10, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pic1 + 0x10)) >> 1));
    if (g.ld32(dec + 8) != 2)
    {
        const uint32_t next = g.ld32(dec + 0x128);
        g.st32(dec + 8, 2);
        g.st32(dec + 0xC0, next);
    }
    g.st32(dec + 0x834, 1);
    ret(ctx, 1);
}
} // namespace fn_002fa278

// ===== 0x2FA698 FinishDecode (was 002fa698_FinishDecode.cpp) =====
// 0x2FA698 FinishDecode (obj): with dec = obj->+0x40: 0 unless dec->+4 and dec->+8 are set; reports 0x6B0708 (0x2FDD70(dec, ..., a2 = +0x128))
// when +0x130 is set, else finishes the picture (mode 3: 0x2F9FB8(dec, +0x1CC, n - 1, n - 1); others: 0x2FA278(dec, +0x1DC,
// +0x1EC, n - 1); n = +0x128); then obj->+8 = +0x128 - +0xC0, clears +0x130 and +4; returns 1
#include "decomp_d.h"
namespace fn_002fa698 {
PS2X_DECOMP(0x2FA698, FinishDecode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t dec = g.ld32(obj + 0x40);
    if (g.ld32(dec + 4) == 0 || g.ld32(dec + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t n = g.ld32(dec + 0x128);
    if (g.ld32(dec + 0x130) != 0)
    {
        setReg(ctx, 6, n);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0708u});
    }
    else if (g.ld32(dec + 0x184) == 3)
    {
        setReg(ctx, 7, n - 1);
        jal(rdram, ctx, runtime, 0x2F9FB8u, {dec, g.ld32(dec + 0x1CC), n - 1, n - 1});
    }
    else
        jal(rdram, ctx, runtime, 0x2FA278u, {dec, g.ld32(dec + 0x1DC), g.ld32(dec + 0x1EC), n - 1});
    const uint32_t done = g.ld32(dec + 0x128);
    const uint32_t start = g.ld32(dec + 0xC0);
    g.st32(dec + 0x130, 0);
    g.st32(obj + 8, done - start);
    g.st32(dec + 4, 0);
    ret(ctx, 1);
}
} // namespace fn_002fa698

// ===== 0x2FA758 StepDecode (was 002fa758_StepDecode.cpp) =====
// 0x2FA758 StepDecode (dec, n, go): when go is set: mode 3 (dec->+0x184) runs 0x2F9FB8(dec, the buffer +0x1D4 when +0x160 is 3 else +0x1C8,
// n - 1, a3 = n); other modes 0x2FA278(dec, +0x1E4 / +0x1F4 when +0x160 is 3, else +0x1D8 / +0x1E8, n - 1); then a state
// +0x108 of 1 becomes 2; returns the state when it became 2, else 1
#include "decomp_d.h"
namespace fn_002fa758 {
PS2X_DECOMP(0x2FA758, StepDecode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), n = arg(ctx, 1);
    const uint64_t n64 = reg64(ctx, 5);
    if (reg64(ctx, 6) != 0)
    {
        const bool three = g.ld32(dec + 0x160) == 3;
        if (g.ld32(dec + 0x184) == 3)
        {
            setReg64(ctx, 7, n64);
            jal(rdram, ctx, runtime, 0x2F9FB8u, {dec, g.ld32(dec + (three ? 0x1D4 : 0x1C8)), n - 1});
        }
        else
            jal(rdram, ctx, runtime, 0x2FA278u,
                {dec, g.ld32(dec + (three ? 0x1E4 : 0x1D8)), g.ld32(dec + (three ? 0x1F4 : 0x1E8)), n - 1});
    }
    if (g.ld32(dec + 0x108) == 1)
    {
        g.st32(dec + 0x108, 2);
        ret(ctx, 2);
        return;
    }
    ret(ctx, 1);
}
} // namespace fn_002fa758

// ===== 0x2FA7E8 ConvertMacroblocks_2FA7E8 (was 002fa7e8_ConvertMacroblocks_2FA7E8.cpp) =====
// 0x2FA7E8 ConvertMacroblocks_2FA7E8(mpeg, data, count): libmpeg's colour-space step: has the IPU turn count
// macroblocks at data into RGBA (CSC, 0x3FF a command) and waits for it. The DMAC handler for the IPU's out
// channel (3; 0x2FAE80, AddDmacHandler_321040) gets a block on the stack: +0x20 the chunks done (0), +0x24 an
// error flag (0), +0x28 count, +0x2C the next chunk's address (data + 0xFFC00, the top bits off), +0x30 the chunk
// count (count / 0x3FF + 1). Once the IPU is idle (IPU_CTRL bit 31 clear) it clears channel 3's status, enables
// it, sends data to the IPU's in channel (MADR, QWC 0xFFC0, CHCR 0x100) with interrupts held off (enabled again
// when they were on), writes the CSC command (0x700003FF) and tells the module (+0x868, CallModuleHandler_2F99A8
// with {4}). It waits until the handler has done every chunk; when the error flag was set by then (it is read
// before the wait, as the game has it) it reports "CSC handler error" (SendOrHandle_2FDD70, 0x6B0728). Then it
// waits for the IPU to be idle again, disables channel 3 and removes the handler; v0 is what that answers.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_002fa7e8 {
PS2X_DECOMP(0x2FA7E8, ConvertMacroblocks_2FA7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mpeg = arg(ctx, 0), data = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0x80);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const int32_t chunks = count / 0x3FF;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(chunks));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(count % 0x3FF));
    g.st32(at(0x28), static_cast<uint32_t>(count));
    g.st32(at(0x2C), (data + 0xFFC00u) & 0x0FFFFFFFu);
    g.st32(at(0x24), 0);
    g.st32(at(0x20), 0);
    g.st32(at(0x30), static_cast<uint32_t>(chunks + 1));
    setReg(ctx, 8, static_cast<uint32_t>(chunks + 1));
    while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        pollStop(rdram, ctx, runtime); // port 5510
    const uint32_t handler = call(rdram, ctx, runtime, 0x321040u, {3, 0x2FAE80u, 0, at(0x20)});
    g.st32(0x1000E010u, 8);
    call(rdram, ctx, runtime, 0x321E90u, {3});
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u, {});
    g.st32(0x1000B010u, data & 0x0FFFFFFFu);
    g.st32(0x1000B020u, 0xFFC0u);
    g.st32(0x1000B000u, 0x100u);
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u, {});
    g.st32(0x10002000u, 0x700003FFu);
    g.st32(at(0), 4);
    call(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(mpeg + 0x868), at(0), 4});
    const uint32_t failed = g.ld32(at(0x24));
    while (static_cast<int32_t>(g.ld32(at(0x20))) < static_cast<int32_t>(g.ld32(at(0x30))))
        pollStop(rdram, ctx, runtime); // port 5510
    if (failed != 0)
        call(rdram, ctx, runtime, 0x2FDD70u, {mpeg, 0x6B0728u});
    while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        pollStop(rdram, ctx, runtime); // port 5510
    call(rdram, ctx, runtime, 0x321E28u, {3});
    (static_cast<void>(call(rdram, ctx, runtime, 0x321050u, {3, handler})), retVoid(ctx));
}
} // namespace fn_002fa7e8

// ===== 0x2FA9A8 ConvertFrameToRgb (was 002fa9a8_ConvertFrameToRgb.cpp) =====
// 0x2FA9A8 ConvertFrameToRgb (dec, frame): sends command 2 to the IPU thread ([dec +0x868], 0x2F99A8), resets a stalled IPU, clears its
// input (BCLR, +0x828 = 1, +0x82C = 0) and flushes the data cache (0x3215A0(0)); feeds the frame's macroblocks ([frame +0], rows * width
// from +0xC / +0x10, 0x18 quadwords each) to the IPU by DMA (0x1000B400), more than 0xFFFF quadwords in 0xFFFF pieces through the
// channel-4 interrupt handler 0x2FAFC8 (added, enabled, removed again); fewer than 0x400 macroblocks are colour-converted here (CSC
// command 0x70000000 | count, output DMA 0x1000B000 to [dec +0xEC], command 4 to the IPU thread, waits), else by 0x2FA7E8; ends with
// command 3 and returns that call's answer
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002fa9a8 {
PS2X_DECOMP(0x2FA9A8, ConvertFrameToRgb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), pic = arg(ctx, 1);
    const uint32_t kIpuCmd = 0x10002000u, kIpuCtrl = 0x10002010u;
    const uint32_t blocks = g.ld32(pic + 0xC) * g.ld32(pic + 0x10);
    const auto busyWait = [&] {
        while (static_cast<int32_t>(g.ld32(kIpuCtrl)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    const auto dma = [&](uint32_t chcr, uint32_t addr, uint32_t qwc, uint32_t start) {
        const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(chcr + 0x10, addr);
        g.st32(chcr + 0x20, qwc);
        g.st32(chcr, start);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
    };
    const uint32_t command = sp;     // a command word for the IPU thread
    const uint32_t transfer = sp + 0x20; // quadwords left, then the address (+4), for the interrupt handler
    g.st32(command, 2);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), command});
    if (g.ld32(kIpuCtrl) & 0x4000)
        g.st32(kIpuCtrl, 0x40000000u);
    const bool here = static_cast<int32_t>(blocks) < 0x400;
    busyWait();
    g.st32(kIpuCmd, 0); // BCLR
    g.st32(dec + 0x828, 1);
    g.st32(dec + 0x82C, 0);
    busyWait();
    jal(rdram, ctx, runtime, 0x3215A0u, {0});
    const uint32_t size = blocks * 0x18;
    g.st32(transfer + 4, g.ld32(pic) & 0x0FFFFFFFu);
    g.st32(transfer, size);
    // colour space conversion of all the macroblocks into [dec +0xEC]
    const auto convert = [&] {
        if (!here)
        {
            jal(rdram, ctx, runtime, 0x2FA7E8u, {dec, g.ld32(dec + 0xEC), blocks});
            return;
        }
        const uint32_t out = g.ld32(dec + 0xEC);
        busyWait();
        dma(0x1000B000u, out & 0x0FFFFFFFu, blocks << 6, 0x100);
        const uint32_t csc = blocks | 0x70000000u;
        g.st32(kIpuCmd, csc);
        const uint32_t kind = csc & 0xF0000000u;
        g.st32(dec + 0x82C, kind);
        g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0u : 1u);
        g.st32(sp + 0x30, 4);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp + 0x30});
        while ((g.ld32(0x1000B000u) >> 8) & 1)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        busyWait();
    };
    if (size > 0xFFFF)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x321040u, {4, 0x2FAFC8u, 0, transfer});
        g.st32(0x1000E010u, 0x10); // D_STAT: channel 4
        jal(rdram, ctx, runtime, 0x321E90u, {4});
        dma(0x1000B400u, g.ld32(transfer + 4), 0xFFFF, 0x101);
        g.st32(transfer + 4, (g.ld32(transfer + 4) + 0xFFFF0u) & 0x0FFFFFFFu);
        g.st32(transfer, g.ld32(transfer) - 0xFFFF);
        convert();
        jal(rdram, ctx, runtime, 0x321E28u, {4});
        jal(rdram, ctx, runtime, 0x321050u, {4, handler});
    }
    else
    {
        dma(0x1000B400u, g.ld32(pic) & 0x0FFFFFFFu, g.ld32(transfer), 0x101);
        g.st32(transfer, 0);
        convert();
    }
    g.st32(command, 3);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), command})), retVoid(ctx));
}
} // namespace fn_002fa9a8

// ===== 0x2FAE80 ColourConvertHandler (was 002fae80_ColourConvertHandler.cpp) =====
// 0x2FAE80 ColourConvertHandler (channel, transfer): the from-IPU DMA interrupt handler (channel 3) for colour conversion:
// acknowledges it (D_STAT = 8) and counts the piece (+0); while the channel or IPU is still busy marks +4 = 1; otherwise starts the next
// 1023-macroblock CSC piece into +0xC (moving it on 0xFFC00 bytes), or on the last piece (+0x10 pieces) the remaining +8 macroblocks
#include "decomp_d.h"
namespace fn_002fae80 {
PS2X_DECOMP(0x2FAE80, ColourConvertHandler, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t transfer = arg(ctx, 1);
    g.st32(0x1000E010u, 8);
    g.st32(transfer, g.ld32(transfer) + 1);
    if (g.ld32(0x1000B020u) != 0 || (g.ld32(0x1000B000u) & 0x100) != 0)
    {
        g.st32(transfer + 4, 1);
        ctx->cop0_status |= 0x10000; // sync; ei
        ret(ctx, 0);
        return;
    }
    const int32_t lastPiece = (int32_t)g.ld32(transfer + 0x10) - 1;
    if ((int32_t)g.ld32(transfer) < lastPiece)
    {
        g.st32(0x1000B010u, g.ld32(transfer + 0xC)); // D3_MADR
        g.st32(0x1000B020u, 0xFFC0);                 // D3_QWC: 1023 macroblocks
        g.st32(0x1000B000u, 0x100);                  // D3_CHCR: start
        g.st32(0x10002000u, 0x700003FFu);            // IPU_CMD: CSC 1023
        g.st32(transfer + 0xC, (g.ld32(transfer + 0xC) + 0xFFC00u) & 0x0FFFFFFFu);
    }
    else if ((int32_t)g.ld32(transfer) == lastPiece)
    {
        const uint32_t pieces = g.ld32(transfer);
        g.st32(transfer + 8, g.ld32(transfer + 8) - pieces * 1023);
        g.st32(0x1000B010u, g.ld32(transfer + 0xC));
        g.st32(0x1000B020u, g.ld32(transfer + 8) << 6);
        g.st32(0x1000B000u, 0x100);
        g.st32(0x10002000u, g.ld32(transfer + 8) | 0x70000000u);
    }
    ctx->cop0_status |= 0x10000; // sync; ei
    ret(ctx, 0);
}
} // namespace fn_002fae80

// ===== 0x2FAFC8 FeedIpuHandler (was 002fafc8_FeedIpuHandler.cpp) =====
// 0x2FAFC8 FeedIpuHandler (channel, transfer): the to-IPU DMA interrupt handler (channel 4): acknowledges it (D_STAT = 0x10); with
// quadwords left in transfer (+0 count, +4 address) starts the next piece (0xFFFF at most, then +4 moves on 0xFFFF0 bytes within
// the physical range), else the rest and +0 = 0; returns 0 to go on (1 when nothing was left)
#include "decomp_d.h"
namespace fn_002fafc8 {
PS2X_DECOMP(0x2FAFC8, FeedIpuHandler, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t transfer = arg(ctx, 1);
    g.st32(0x1000E010u, 0x10);
    const uint32_t left = g.ld32(transfer);
    if (left == 0)
    {
        ctx->cop0_status |= 0x10000; // sync; ei
        ret(ctx, 1);
        return;
    }
    if (left > 0xFFFF)
    {
        g.st32(0x1000B410u, g.ld32(transfer + 4));
        g.st32(0x1000B420u, 0xFFFF);
        g.st32(0x1000B400u, 0x101);
        g.st32(transfer, g.ld32(transfer) - 0xFFFF);
        g.st32(transfer + 4, (g.ld32(transfer + 4) + 0xFFFF0u) & 0x0FFFFFFFu);
    }
    else
    {
        g.st32(0x1000B410u, g.ld32(transfer + 4));
        g.st32(0x1000B420u, g.ld32(transfer));
        g.st32(0x1000B400u, 0x101);
        g.st32(transfer, 0);
    }
    ctx->cop0_status |= 0x10000; // sync; ei
    ret(ctx, 0);
}
} // namespace fn_002fafc8

// ===== 0x2FB0A8 SkipBitsHeader (was 002fb0a8_SkipBitsHeader.cpp) =====
// 0x2FB0A8 SkipBitsHeader(bs): bit reader bs = {64-bit bit buffer +0 (next bit at the top), 64-bit bits used +8,
// read pointer +0x14, bit count +0x18, wrap-to pointer +0x1C, end +0x20}. Drops 56 bits (buffer << 56, count - 56)
// and refills, then 40, then 24 more while the top bit is 1; each refill loads bytes while the count is below 57
// (wrapping the pointer at the end). The bits-used counter goes up by what was dropped. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002fb0a8 {
PS2X_DECOMP(0x2FB0A8, SkipBitsHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bs = arg(ctx, 0);
    auto refill = [&]()
    {
        const uint32_t end = g.ld32(bs + 0x20);
        int32_t count;
        do
        {
            const uint32_t p = g.ld32(bs + 0x14);
            count = static_cast<int32_t>(g.ld32(bs + 0x18));
            const uint64_t byte = g.ld8(p);
            const uint64_t bits = g.ld64(bs) | (byte << ((0x38u - static_cast<uint32_t>(count)) & 63));
            g.st64(bs, bits);
            g.st32(bs + 0x14, p + 1);
            if (!(p + 1 < end))
                g.st32(bs + 0x14, g.ld32(bs + 0x1C));
            count += 8;
            g.st32(bs + 0x18, static_cast<uint32_t>(count));
        } while (count < 0x39);
    };
    auto step = [&](unsigned shift, uint32_t keep)
    {
        g.st64(bs, g.ld64(bs) << shift);
        const int32_t count = static_cast<int32_t>(g.ld32(bs + 0x18) - keep);
        g.st32(bs + 0x18, static_cast<uint32_t>(count));
        const uint64_t used = g.ld64(bs + 8);
        if (count < 0x39)
            refill();
        g.st64(bs + 8, used + keep);
    };
    // (the original reads the count before writing the shifted buffer; same values, the order of the two stores kept)
    step(56, 0x38);
    step(40, 0x28);
    while ((g.ld64(bs) >> 63) == 1)
        step(24, 0x18);
    ret(ctx, 1);
}
} // namespace fn_002fb0a8

// ===== 0x2FB278 ReadPackHeader (was 002fb278_ReadPackHeader.cpp) =====
// 0x2FB278 ReadPackHeader (bits, out): reads an MPEG-2 pack header from the bit reader (+0 a 64-bit cache, top bit first; +8 the bit
// position; +0x14 the next byte, +0x18 the bits in the cache, refilled to at least 57 from the ring +0x1C..+0x20): the start code and
// '01', the 33-bit SCR (bit 32 to out +8, the low 32 bits to out +4, its extension to out +0), the mux rate and markers, and the
// stuffing bytes; out +0xC = 1 and the system header read by 0x2FB0A8 when the next 32 bits are 0x000001BB (else 0); returns 1
#include "decomp_d.h"
namespace fn_002fb278 {
PS2X_DECOMP(0x2FB278, ReadPackHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t bits = arg(ctx, 0), out = arg(ctx, 1);
    // drop n bits from the cache, refill it a byte at a time, count them
    const auto skip = [&](uint32_t n) {
        g.stu64(bits, g.ldu64(bits) << n);
        g.st32(bits + 0x18, g.ld32(bits + 0x18) - n);
        if (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57)
        {
            const uint32_t end = g.ld32(bits + 0x20);
            do
            {
                const uint32_t at = g.ld32(bits + 0x14);
                const int32_t have = static_cast<int32_t>(g.ld32(bits + 0x18));
                const uint64_t byte = g.ld8(at);
                g.stu64(bits, g.ldu64(bits) | byte << ((56 - have) & 63));
                g.st32(bits + 0x14, at + 1 < end ? at + 1 : g.ld32(bits + 0x1C));
                g.st32(bits + 0x18, static_cast<uint32_t>(have + 8));
            } while (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57);
        }
        g.stu64(bits + 8, g.ldu64(bits + 8) + n);
    };
    const auto read = [&](uint32_t n) {
        const uint32_t v = static_cast<uint32_t>(g.ldu64(bits) >> (64 - n));
        skip(n);
        return v;
    };
    skip(34); // pack start code and '01'
    const uint32_t scrHigh = read(3);
    skip(1);
    const uint32_t scrMid = read(15);
    skip(1);
    const uint32_t scrLow = read(15);
    skip(1);
    g.st32(out, read(9)); // SCR extension
    skip(30); // marker, mux rate, markers, reserved
    const uint32_t stuffing = read(3);
    g.st32(out + 4, scrHigh << 30 | scrMid << 15 | scrLow);
    g.st32(out + 8, scrHigh >> 2);
    for (uint32_t i = 0; i < stuffing; i++)
        skip(8);
    if (static_cast<int32_t>(g.ld32(bits + 4)) == 0x1BB)
    {
        g.st32(out + 0xC, 1);
        jal(rdram, ctx, runtime, 0x2FB0A8u, {bits, out});
    }
    else
        g.st32(out + 0xC, 0);
    ret(ctx, 1);
}
} // namespace fn_002fb278

// ===== 0x2FB920 ReadPesHeader_2FB920 (was 002fb920_ReadPesHeader_2FB920.cpp) =====
// 0x2FB920 ReadPesHeader_2FB920(owner, bits, packet): reads one MPEG program stream packet header from the bit
// reader bits (+0 the next 64 bits, top first; +8 the 64-bit bit position; +0x10 the ring's base; +0x14 the byte
// pointer; +0x18 the bits held; +0x1C / +0x20 where the pointer wraps from / at; +0x24 the ring size). The reader
// tops itself up a byte at a time whenever it holds 56 bits or fewer. packet gets: +0x28 the bit position at the
// start (low word), +0 the stream id (in the high word), +8 the packet length, +0x10 / +0x18 PTS / DTS (-1 when
// absent). For 0xBC, 0xBF (its first 32 bits or'd into +0), 0xF0-0xF2, 0xF8, 0xFF and 0xBE the rest of the packet
// is skipped. Any other id has an MPEG-2 PES header: +0xC the scrambling control, PTS / DTS (33 bits, markers
// skipped), ESCR skipped, the ES rate / trick mode / copy info / CRC fields skipped by the bit counts in the table
// at 0x6B0740 (copied to the stack), and the extension (private data, sequence counter, P-STD buffer and extension
// 2 skipped). With the pack header field flag set the game prints the message at 0x6B0750 (SendOrHandle_2FDD70,
// the reader's registers as the game leaves them) and returns 0. Else the reader jumps to the end of the header:
// +0x20 the bit position there (low word), +0x24 the payload length (length - header length - 3); for 0xBD the sub
// stream's first 32 bits are or'd into +0. Then the payload is skipped (a jump drops the held bits, moves the
// pointer, wrapping by the ring size, and tops up). Returns 1.
#include "ps2x_decomp.h"
namespace fn_002fb920 {
PS2X_DECOMP(0x2FB920, ReadPesHeader_2FB920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), bits = arg(ctx, 1), packet = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    auto at = [&](uint32_t off) { return frame.at(off); };
    // the registers a top-up leaves: t0 the bits held before its last byte, t1 the wrap point, t2 the position
    uint64_t lastHeld = 0, wrapAt = 0, posBefore = 0;
    bool toppedUp = false;
    auto topUp = [&]() {
        const uint32_t end = g.ld32(bits + 0x20);
        while (static_cast<int32_t>(g.ld32(bits + 0x18)) < 57)
        {
            const uint32_t p = g.ld32(bits + 0x14);
            const int32_t held = static_cast<int32_t>(g.ld32(bits + 0x18));
            g.st64(bits, g.ld64(bits) | static_cast<uint64_t>(g.ld8(p)) << ((56 - held) & 63));
            g.st32(bits + 0x14, p + 1 < end ? p + 1 : g.ld32(bits + 0x1C));
            g.st32(bits + 0x18, static_cast<uint32_t>(held + 8));
            lastHeld = static_cast<uint64_t>(static_cast<int64_t>(held));
            wrapAt = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(end)));
            toppedUp = true;
        }
    };
    // skip n bits (n below 64) / take the top n bits (1..48)
    auto skip = [&](uint32_t n) {
        g.st64(bits, g.ld64(bits) << (n & 63));
        g.st32(bits + 0x18, g.ld32(bits + 0x18) - n);
        posBefore = g.ld64(bits + 8);
        topUp();
        g.st64(bits + 8, posBefore + n);
    };
    auto take = [&](uint32_t n) {
        const uint64_t v = g.ld64(bits) >> (64 - n);
        skip(n);
        return v;
    };
    // jump forward n bytes: drop what is held, move the pointer (wrapping by the ring size), top up
    auto jumpBytes = [&](uint32_t n) {
        const uint64_t pos = g.ld64(bits + 8) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(n << 3)));
        g.st64(bits, 0);
        uint32_t p = g.ld32(bits + 0x10) + static_cast<uint32_t>(pos >> 3);
        g.st32(bits + 0x18, 0);
        g.st64(bits + 8, pos);
        if (p >= g.ld32(bits + 0x20))
            p -= g.ld32(bits + 0x24);
        g.st32(bits + 0x14, p);
        topUp();
    };
    g.st32(packet + 0x28, g.ld32(bits + 8));
    g.stu64(at(0), g.ldu64(0x6B0740u));
    g.stu64(at(8), g.ldu64(0x6B0748u));
    skip(24); // the start code prefix
    const uint64_t id = take(8) << 32;
    g.st64(packet, id);
    g.st32(packet + 8, static_cast<uint32_t>(take(16)));
    g.st64(packet + 0x10, ~0ull);
    g.st64(packet + 0x18, ~0ull);
    auto isId = [&](uint32_t code) { return id == static_cast<uint64_t>(code) << 32; };
    if (isId(0xBC) || isId(0xBF) || isId(0xF0) || isId(0xF1) || isId(0xFF) || isId(0xF2) || isId(0xF8))
    {
        uint32_t rest = g.ld32(packet + 8);
        if (isId(0xBF))
        {
            g.st64(packet, g.ld64(packet) | static_cast<uint32_t>(take(32)));
            rest -= 4;
        }
        if (rest != 0)
            jumpBytes(rest);
        ret(ctx, 1);
        return;
    }
    if (isId(0xBE)) // padding
    {
        if (g.ld32(packet + 8) != 0)
            jumpBytes(g.ld32(packet + 8));
        ret(ctx, 1);
        return;
    }
    // the PES header
    skip(2); // '10'
    g.st32(packet + 0xC, static_cast<uint32_t>(take(2)));
    skip(4); // priority, alignment, copyright, original
    const uint32_t ptsDts = static_cast<uint32_t>(take(2));
    const uint32_t escr = static_cast<uint32_t>(take(1));
    const uint32_t smallFields = static_cast<uint32_t>(take(4)); // ES rate, trick mode, copy info, CRC
    const uint32_t extension = static_cast<uint32_t>(take(1));
    const uint32_t headerLength = static_cast<uint32_t>(take(8));
    const int64_t headerStart = static_cast<int32_t>(static_cast<uint32_t>(g.ld64(bits + 8)));
    auto timeStamp = [&]() {
        skip(4);
        const uint32_t top = static_cast<uint32_t>(take(3));
        skip(1);
        const uint32_t mid = static_cast<uint32_t>(take(15));
        skip(1);
        const uint32_t low = static_cast<uint32_t>(take(15));
        skip(1);
        return static_cast<uint64_t>(top >> 2) << 32 | ((top << 30) | (mid << 15) | low);
    };
    if (ptsDts & 2)
        g.st64(packet + 0x10, timeStamp());
    if (ptsDts == 3)
        g.st64(packet + 0x18, timeStamp());
    if (escr == 1)
        skip(48);
    if (smallFields != 0)
        skip(g.ld8(at(smallFields)));
    if (extension == 1)
    {
        const uint32_t privateData = static_cast<uint32_t>(take(1));
        const uint32_t packHeader = static_cast<uint32_t>(take(1));
        const uint32_t sequenceCounter = static_cast<uint32_t>(take(1));
        const uint32_t pstdBuffer = static_cast<uint32_t>(take(1));
        skip(3);
        const uint32_t extension2 = static_cast<uint32_t>(take(1));
        if (privateData == 1)
        {
            skip(48);
            skip(48);
            skip(32);
        }
        if (packHeader == 1)
        {
            setReg64(ctx, 7, reg64(ctx, 5));
            setReg64(ctx, 8, lastHeld);
            setReg64(ctx, 9, toppedUp ? wrapAt : id);
            setReg64(ctx, 10, posBefore);
            setReg64(ctx, 11, privateData);
            call(rdram, ctx, runtime, 0x2FDD70u, {owner, 0x6B0750u}); // "pack_header_field_flag needs to be '0' in PS"
            ret(ctx, 0);
            return;
        }
        if (sequenceCounter == 1)
            skip(16);
        if (pstdBuffer == 1)
            skip(16);
        if (extension2 == 1)
        {
            skip(1);
            const uint32_t length = static_cast<uint32_t>(take(7));
            for (uint32_t i = 0; i < length; ++i)
                skip(8);
        }
    }
    // on to the end of the header
    const uint64_t read = g.ld64(bits + 8) - static_cast<uint64_t>(headerStart);
    const uint32_t left = headerLength - static_cast<uint32_t>(read >> 3);
    if (left != 0)
        jumpBytes(left);
    const uint32_t payload = g.ld32(packet + 8) - headerLength;
    uint32_t rest = payload - 3;
    g.st32(packet + 0x24, rest);
    g.st32(packet + 0x20, g.ld32(bits + 8));
    if (isId(0xBD)) // private stream 1: its sub stream id
    {
        g.st64(packet, g.ld64(packet) | static_cast<uint32_t>(take(32)));
        rest = payload - 7;
    }
    if (rest != 0)
        jumpBytes(rest);
    ret(ctx, 1);
}
} // namespace fn_002fb920

// ===== 0x2FD6C8 DemuxProgramStream (was 002fd6c8_DemuxProgramStream.cpp) =====
// 0x2FD6C8 DemuxProgramStream (owner, data, length, ring, ringSize): splits length bytes of an MPEG program stream at data (inside the ring
// buffer ring .. ring+ringSize) into packets. A bit reader on the stack looks 64 bits ahead; pack headers (0x1BA) go to 0x2FB278,
// each packet to 0x2FB920 (PES header), then to the handler of the first entry of the stream table ([owner+0x40] +0x60, count
// +0x64; 32-byte entries: id, mask, handler, argument, gp) whose masked id matches, or the default handler (id 0xBDFF000000).
// A handler gets (owner, packet, argument) with its own gp; packet = kind 6, payload start and end in the ring, and the header
// words. Stops at an end code (0x1B9), at the end of the data, or when a handler returns 0; returns the byte position after the
// last packet handed on
#include "decomp_d.h"
namespace fn_002fd6c8 {
PS2X_DECOMP(0x2FD6C8, DemuxProgramStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x150);
    const uint32_t sp = frame.at(0);
    const uint32_t owner = arg(ctx, 0), data = arg(ctx, 1), length = arg(ctx, 2), ring = arg(ctx, 3), ringSize = arg(ctx, 4);
    const uint32_t reader = sp;        // +0 look-ahead (64 bits), +8 bit position, +0x10 base, +0x14 next byte, +0x18 bits held,
                                       // +0x1C ring start, +0x20 ring end, +0x24 ring size
    const uint32_t header = sp + 0x30; // what the pack / PES header readers fill in (+0x18 stream id)
    const uint32_t packet = sp + 0x80; // what a handler gets
    const uint32_t dec = g.ld32(owner + 0x40);
    const uint32_t table = g.ld32(dec + 0x60);
    const int32_t endBits = static_cast<int32_t>(length << 3);

    // fill the reader's look-ahead with the first 8 bytes
    uint64_t bits = 0;
    uint32_t next = data;
    int32_t held = 0;
    do
    {
        bits |= static_cast<uint64_t>(g.ld8(next)) << (56 - held);
        if (++next >= ring + ringSize)
            next = ring;
        held += 8;
    } while (held <= 56);
    g.st64(reader, bits);
    g.st64(reader + 8, 0);
    g.st32(reader + 0x10, data);
    g.st32(reader + 0x14, next);
    g.st32(reader + 0x18, held);
    g.st32(reader + 0x1C, ring);
    g.st32(reader + 0x20, ring + ringSize);
    g.st32(reader + 0x24, ringSize);

    // the default handler
    uint32_t defaultFn = 0, defaultArg = 0, defaultGp = 0;
    const int32_t entries = static_cast<int32_t>(g.ld32(dec + 0x64));
    for (int32_t i = 0; i < entries; ++i)
    {
        const uint32_t e = table + i * 32;
        if (g.ld64(e) == 0xBDFF000000ull)
        {
            defaultGp = g.ld32(e + 0x18);
            defaultFn = g.ld32(e + 0x10);
            defaultArg = g.ld32(e + 0x14);
        }
        if (defaultFn != 0)
            break;
    }

    auto code = [&] { return static_cast<int32_t>(g.ld64(reader) >> 32); }; // start code in the look-ahead
    auto atStartCode = [&] { return (g.ld64(reader) >> 40) == 1; };
    auto position = [&] { return static_cast<int32_t>(g.ld32(reader + 8)); };
    // a payload pointer: the base plus a header's bit offset, wrapped in the ring
    auto payload = [&](uint32_t bitOffset) {
        uint32_t p = g.ld32(reader + 0x10) + static_cast<uint32_t>(static_cast<int32_t>(g.ld32(bitOffset)) >> 3);
        if (!(p < g.ld32(reader + 0x20)))
            p -= g.ld32(reader + 0x24);
        return p;
    };
    auto deliver = [&](uint32_t fn, uint32_t fnArg, uint32_t fnGp) {
        g.st32(packet, 6);
        g.st32(packet + 4, payload(header + 0x40));
        g.st32(packet + 8, payload(header + 0x38));
        g.st64(packet + 0x10, g.ld64(header + 0x28));
        g.st32(packet + 0xC, g.ld32(header + 0x3C));
        g.st64(packet + 0x18, g.ld64(header + 0x30));
        const uint64_t ownGp = reg64(ctx, 28);
        setReg(ctx, 28, fnGp);
        const uint32_t r = jal(rdram, ctx, runtime, fn, {owner, packet, fnArg});
        setReg64(ctx, 28, ownGp);
        return r;
    };

    uint32_t keepGoing = 1;
    int32_t result = 0;
    for (;;)
    {
        if (code() == 0x1BA)
            jal(rdram, ctx, runtime, 0x2FB278u, {reader, header}); // pack header
        while (atStartCode() && code() != 0x1BA && code() != 0x1B9 && position() < endBits && keepGoing != 0)
        {
            jal(rdram, ctx, runtime, 0x2FB920u, {dec, reader, header + 0x18}); // PES packet header
            if (endBits < position())
                continue;
            int32_t n = static_cast<int32_t>(g.ld32(dec + 0x64));
            const uint64_t id = g.ld64(header + 0x18);
            int32_t i = 0;
            for (; i < n; ++i)
            {
                const uint32_t e = table + i * 32;
                setReg(ctx, 7, e); // a3 (the handler sees it)
                if ((id & g.ld64(e + 8)) == g.ld64(e))
                {
                    keepGoing = deliver(g.ld32(e + 0x10), g.ld32(e + 0x14), g.ld32(e + 0x18));
                    n = static_cast<int32_t>(g.ld32(dec + 0x64));
                    break;
                }
            }
            if (i == n && defaultFn != 0)
                keepGoing = deliver(defaultFn, defaultArg, defaultGp);
            if (keepGoing != 0)
                result = static_cast<int32_t>(static_cast<uint32_t>(g.ld64(reader + 8) >> 3));
        }
        if (endBits < position() || code() != 0x1BA)
            break;
    }
    ret(ctx, static_cast<uint32_t>(result));
}
} // namespace fn_002fd6c8

// ===== 0x2FDAA8 Call2FD6C8Defaults (was 002fdaa8_Call2FD6C8Defaults.cpp) =====
// 0x2FDAA8 Call2FD6C8Defaults (a, b, c): returns 0x2FD6C8(a, b, c, 0, -1) (a3 = 0, t0 = -1)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002fdaa8 {
PS2X_DECOMP(0x2FDAA8, Call2FD6C8Defaults, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 8, 0xFFFFFFFFu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2FD6C8u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), 0u})), retVoid(ctx));
}
} // namespace fn_002fdaa8

// ===== 0x2FDAC8 SetTexturePacket (was 002fdac8_SetTexturePacket.cpp) =====
// 0x2FDAC8 SetTexturePacket (obj, reg, data, w, x): (64-bit) the key for GS register reg (below 10): data shifted into place by the register's mask
// (0x6866E8 table: 16 bytes per register, mask at +8: 0xFFFF000000 = by 24, 0xFFFFFFFFFF = by 0, 0xFF00000000 = by 32,
// others give key 0) or'd with its base; 0 for other registers; looks the key up in obj->+0x40's table (+0x60, 32-byte
// entries, count +0x64), keeping the found entry's +0x10 word as the result; then the entry at the index reached (when
// below 64) gets the key, w (+0x10), x (+0x14), the mask (+8), gp (+0x18), and the count goes up by one
#include "decomp_d.h"
namespace fn_002fdac8 {
PS2X_DECOMP(0x2FDAC8, SetTexturePacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), w = arg(ctx, 3), x = arg(ctx, 4);
    const uint64_t r = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t state = g.ld32(obj + 0x40), table = g.ld32(state + 0x60), regs = 0x6866E8u;
    const uint32_t regAt = regs + (static_cast<uint32_t>(r) << 4);
    uint32_t result = 0;
    uint64_t key = 0;
    if (r < 10)
    {
        const uint64_t mask = g.ld64(regAt + 8);
        int shift = -1;
        if (mask == 0xFFFF000000ull)
            shift = 24;
        else if (mask == 0xFFFFFFFFFFull)
            shift = 0;
        else if (mask == 0xFF00000000ull)
            shift = 32;
        if (shift >= 0)
            key = (data << shift) | g.ld64(regAt);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(state + 0x64));
    int32_t at = 0;
    for (; at < count; ++at)
        if (key == g.ld64(table + (static_cast<uint32_t>(at) << 5)))
        {
            result = g.ld32(table + (static_cast<uint32_t>(at) << 5) + 0x10);
            break;
        }
    if (at < 0x40)
    {
        const uint32_t e = table + (static_cast<uint32_t>(at) << 5);
        g.st64(e, key);
        g.st32(e + 0x10, w);
        const uint64_t mask = g.ld64(regAt + 8);
        g.st32(e + 0x14, x);
        g.st64(e + 8, mask);
        g.st32(e + 0x18, reg(ctx, 28));
        g.st32(state + 0x64, g.ld32(state + 0x64) + 1);
    }
    ret(ctx, result);
}
} // namespace fn_002fdac8

// ===== 0x2FDBF8 Jump323AF0At6B07A0 (was 002fdbf8_Jump323AF0At6B07A0.cpp) =====
// 0x2FDBF8 Jump323AF0At6B07A0 (x): j 0x323AF0(0x6B07A0, x)
#include "decomp_d.h"
namespace fn_002fdbf8 {
PS2X_DECOMP(0x2FDBF8, Jump323AF0At6B07A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0x6B07A0u);
    tailJump(ctx, 0x323AF0u);
}
} // namespace fn_002fdbf8

// ===== 0x2FDC08 StopIpu (was 002fdc08_StopIpu.cpp) =====
// 0x2FDC08 StopIpu (): with interrupts off and DMA suspended stops both IPU DMA channels (CHCR 0x1000B000 / 0x1000B400 = 0),
// then clears their counts (QWC) and resets the IPU (0x10002010 = 0x40000000)
#include "decomp_d.h"
namespace fn_002fdc08 {
PS2X_DECOMP(0x2FDC08, StopIpu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kToChcr, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    g.st32(kIpuCtrl, 0x40000000u);
    ret(ctx, 0x40000000u); // v0 is left holding the reset value
}
} // namespace fn_002fdc08

// ===== 0x2FDCA8 AbortIpuDecode (was 002fdca8_AbortIpuDecode.cpp) =====
// 0x2FDCA8 AbortIpuDecode (dec): reports 0x6B0780 (0x2FDD70), sends command 2 to the IPU thread ([dec +0x868], 0x2F99A8), resets
// the IPU, sends command 3, then with interrupts off and DMA suspended stops the from-IPU channel and clears its count
#include "decomp_d.h"
namespace fn_002fdca8 {
PS2X_DECOMP(0x2FDCA8, AbortIpuDecode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0780u});
    g.st32(sp, 2);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp});
    g.st32(kIpuCtrl, 0x40000000u);
    g.st32(sp, 3);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp});
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    ret(ctx, kFromQwc); // v0 is left holding the register address
}
} // namespace fn_002fdca8

// ===== 0x2FDD70 SendOrHandle (was 002fdd70_SendOrHandle.cpp) =====
// 0x2FDD70 SendOrHandle (obj, x): when obj->+0x868 is set, obj != 0 and obj->+0xC is set: 0x2F99A8(that, &msg) with msg = {0, x}
// at the bottom of a 0x20-byte stack frame; else 0x2FDBF8(x)
#include "decomp_d.h"
namespace fn_002fdd70 {
PS2X_DECOMP(0x2FDD70, SendOrHandle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t target = g.ld32(obj + 0x868);
    if (target != 0 && reg64(ctx, 4) != 0 && g.ld32(obj + 0xC) != 0)
    {
        g.st32(frame.at(4), x);
        g.st32(frame.at(0), 0);
        jal(rdram, ctx, runtime, 0x2F99A8u, {target, frame.at(0)});
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FDBF8u, {x});
    retVoid(ctx);
}
} // namespace fn_002fdd70

// ===== 0x2FDDC8 ReportFormatted (was 002fddc8_ReportFormatted.cpp) =====
// 0x2FDDC8 ReportFormatted (obj, fmt, args): formats into a 0x100-byte buffer on the stack (0x323AA8(buf, 0x100, fmt, args), a vsnprintf),
// then returns 0x2FDD70(obj, buf)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002fddc8 {
PS2X_DECOMP(0x2FDDC8, ReportFormatted, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x120);
    const uint32_t obj = arg(ctx, 0), fmt = arg(ctx, 1), args = arg(ctx, 2);
    const uint32_t buf = frame.at(0);
    jal(rdram, ctx, runtime, 0x323AA8u, {buf, 0x100u, fmt, args});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2FDD70u, {obj, buf})), retVoid(ctx));
}
} // namespace fn_002fddc8

// ===== 0x2FDE10 PlaceMarker (was 002fde10_PlaceMarker.cpp) =====
// 0x2FDE10 PlaceMarker(obj, out, pos, w, h): points around pos = {x, y} for a w x h box, by obj's mode (+0x184).
// Mode 3: out = {x + w/2, y + h/2 - 1, x + 3w/2, y + 3h/2 + 1}, the x halves / three-halves swapped when +0x188 is 0.
// Other modes: out = {x + w/2, y + h/2 -/+ 1} (- for mode 1). Halves round up for positive sizes. Returns the last
// value stored.
#include "ps2x_decomp.h"
namespace fn_002fde10 {
PS2X_DECOMP(0x2FDE10, PlaceMarker, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), pos = arg(ctx, 2);
    const int32_t w = static_cast<int32_t>(arg(ctx, 3)), h = static_cast<int32_t>(arg(ctx, 4));
    auto sra1 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> 1); }; // 32-bit wrap
    auto half = [&](int32_t v) { return sra1(static_cast<uint32_t>(v) + (v > 0 ? 1u : 0u)); };
    auto half3 = [&](int32_t v) { return sra1(static_cast<uint32_t>(v) * 3u + (v > 0 ? 1u : 0u)); };
    // (pos is read again after each store, as the original does)
    if (g.ld32(obj + 0x184) == 3)
    {
        const bool normal = g.ld32(obj + 0x188) != 0;
        g.st32(out, (normal ? half(w) : half3(w)) + g.ld32(pos));
        g.st32(out + 4, (normal ? half(h) : half3(h)) + g.ld32(pos + 4) - 1);
        g.st32(out + 8, (normal ? half3(w) : half(w)) + g.ld32(pos));
        const uint32_t v = (normal ? half3(h) : half(h)) + g.ld32(pos + 4) + 1;
        g.st32(out + 0xC, v);
        return ret(ctx, v);
    }
    g.st32(out, half(w) + g.ld32(pos));
    const uint32_t y = half(h) + g.ld32(pos + 4);
    g.st32(out + 4, y);
    const uint32_t v = g.ld32(obj + 0x184) == 1 ? y - 1 : y + 1;
    g.st32(out + 4, v);
    ret(ctx, v);
}
} // namespace fn_002fde10

// ===== 0x2FDF98 FormPredictions (was 002fdf98_FormPredictions.cpp) =====
// 0x2FDF98 FormPredictions (dec, bx, by, mbType, motionType, PMV, fieldSelect, dmvector): MPEG-2 form_predictions. Clears the current
// slot's predicted flag (+0x6CC of slot [+0x820], 0x140 bytes each), then forms the forward prediction (mbType & 8, or a P
// picture [+0x160] == 2 with a zero vector) and the backward one (mbType & 4) through 0x2FE8F0 (dec, reference, source field,
// destination field, y offset, height, bx, by; on the stack dx, dy, field (0 / 1), average): frame pictures ([+0x184] == 3,
// references +0x1C8 / +0x1CC) by frame, field or dual-prime motion; field pictures by field, 16x8 or dual-prime motion
// (references +0x1D8 / +0x1E8 forward, +0x1DC / +0x1EC backward; the opposite parity of the second field of a P picture). Dual
// prime gets its extra vectors from 0x2FDE10; an unknown motion type is reported through 0x2FDDC8. PMV is int[2][2][2],
// fieldSelect int[2][2]. Returns 3 when there is no backward prediction (else what the last callee left in v0)
#include "decomp_d.h"
namespace fn_002fdf98 {
PS2X_DECOMP(0x2FDF98, FormPredictions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0);
    const uint32_t dec = arg(ctx, 0), bx = arg(ctx, 1), by = arg(ctx, 2), mbType = arg(ctx, 3);
    const uint32_t motionType = arg(ctx, 4), pmv = arg(ctx, 5), fieldSelect = arg(ctx, 6), dmvector = arg(ctx, 7);
    const uint32_t dualVectors = sp + 0x20; // what 0x2FDE10 works out: two (dx, dy)
    const uint32_t refs = sp + 0x30;        // field pictures' references: [parity + 2 * opposite]
    const uint32_t kFrame = 3, kP = 2;
    const auto PMV = [&](uint32_t r, uint32_t s, uint32_t t) { return g.ld32(pmv + (r * 4 + s * 2 + t) * 4); };
    const auto select = [&](uint32_t r, uint32_t s) { return g.ld32(fieldSelect + (r * 2 + s) * 4); };
    const auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> 1); };
    // form_prediction: the stack carries dx, dy, the field flag and average
    const auto predict = [&](uint32_t src, uint32_t srcField, uint32_t dstField, uint32_t yOffset, uint32_t height, uint32_t dx,
                             uint32_t dy, uint32_t fieldFlag, uint32_t average) {
        g.st32(sp + 0, dx);
        g.st32(sp + 8, dy);
        g.st32(sp + 0x10, fieldFlag);
        g.st32(sp + 0x18, average);
        jal(rdram, ctx, runtime, 0x2FE8F0u, {dec, src, srcField, dstField, yOffset, height, bx, by});
    };

    g.st32(sp + 0x40, mbType);
    g.st32(dec + g.ld32(dec + 0x820) * 0x140 + 0x6CC, 0);
    uint32_t average = 0; // set once the forward prediction is in
    if ((mbType & 8) != 0 || g.ld32(dec + 0x160) == kP)
    {
        if (g.ld32(dec + 0x184) == kFrame)
        {
            const uint32_t ref = dec + 0x1C8;
            if (motionType == 2 || (mbType & 8) == 0) // frame motion (or a P picture's zero vector)
                predict(g.ld32(ref), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
            else if (motionType == 1) // field motion: top and bottom fields
            {
                predict(g.ld32(ref), select(0, 0), 0, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), select(1, 0), 1, 0, 8, PMV(1, 0, 0), half(PMV(1, 0, 1)), 1, 0);
            }
            else if (motionType == 3) // dual prime
            {
                jal(rdram, ctx, runtime, 0x2FDE10u, {dec, dualVectors, dmvector, PMV(0, 0, 0), half(PMV(0, 0, 1))});
                predict(g.ld32(ref), 0, 0, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), 1, 0, 0, 8, g.ld32(dualVectors), g.ld32(dualVectors + 4), 1, 1);
                predict(g.ld32(ref), 1, 1, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), 0, 1, 0, 8, g.ld32(dualVectors + 8), g.ld32(dualVectors + 0xC), 1, 1);
            }
            else
                jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07B0u, motionType}); // invalid motion type
        }
        else // a field picture
        {
            const uint32_t bottom = g.ld32(dec + 0x184) == 2;
            g.st32(refs + 0, g.ld32(dec + 0x1D8));
            g.st32(refs + 4, g.ld32(dec + 0x1E8));
            g.st32(refs + 8, g.ld32(dec + 0x1DC));
            g.st32(refs + 0xC, g.ld32(dec + 0x1EC));
            // the second field of a P picture predicts the opposite parity from the first field of this frame
            const auto opposite = [&](uint32_t parity) {
                return g.ld32(dec + 0x160) == kP && g.ld32(dec + 0x130) != 0 && (bottom ^ parity) != 0 ? 1u : 0u;
            };
            const auto ref = [&](uint32_t parity, uint32_t other) { return g.ld32(refs + parity * 4 + other * 8); };
            if (motionType == 1 || (mbType & 8) == 0) // field motion
            {
                const uint32_t other = opposite(select(0, 0));
                predict(ref(select(0, 0), other), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
            }
            else if (motionType == 2) // 16x8 motion: upper and lower halves
            {
                uint32_t other = opposite(select(0, 0));
                predict(ref(select(0, 0), other), 0, 0, 0, 8, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
                other = opposite(select(1, 0));
                predict(ref(select(1, 0), other), 0, 0, 8, 8, PMV(1, 0, 0), PMV(1, 0, 1), 0, 0);
            }
            else if (motionType == 3) // dual prime: the same parity, then the opposite one
            {
                const uint32_t second = g.ld32(dec + 0x130) != 0 ? 1u : 0u;
                jal(rdram, ctx, runtime, 0x2FDE10u, {dec, dualVectors, dmvector, PMV(0, 0, 0), PMV(0, 0, 1)});
                predict(g.ld32(refs + bottom * 4), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
                predict(g.ld32(refs + (bottom != 0 ? second * 8 : second * 8 + 4)), 0, 0, 0, 16, g.ld32(dualVectors),
                        g.ld32(dualVectors + 4), 0, 1);
            }
            else
                jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07D0u, motionType});
        }
        average = 1;
    }
    if ((mbType & 4) == 0)
    {
        ret(ctx, 3); // a delay slot leaves 3 in v0
        return;
    }
    if (g.ld32(dec + 0x184) == kFrame)
    {
        const uint32_t ref = dec + 0x1CC;
        if (motionType == 2)
            predict(g.ld32(ref), 0, 0, 0, 16, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
        else // field motion (dual prime has no backward vectors)
        {
            predict(g.ld32(ref), select(0, 1), 0, 0, 8, PMV(0, 1, 0), half(PMV(0, 1, 1)), 1, average);
            predict(g.ld32(ref), select(1, 1), 1, 0, 8, PMV(1, 1, 0), half(PMV(1, 1, 1)), 1, average);
        }
    }
    else
    {
        const auto ref = [&](uint32_t parity) { return g.ld32(dec + (parity == 0 ? 0x1DC : 0x1EC)); };
        if (motionType == 1)
            predict(ref(select(0, 1)), 0, 0, 0, 16, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
        else if (motionType == 2)
        {
            predict(ref(select(0, 1)), 0, 0, 0, 8, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
            predict(ref(select(1, 1)), 0, 0, 8, 8, PMV(1, 1, 0), PMV(1, 1, 1), 0, average);
        }
        else
            jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07F0u, motionType});
    }
    retVoid(ctx); // v0: what the last callee left
}
} // namespace fn_002fdf98

// ===== 0x2FE6A0 SetupMacroblock (was 002fe6a0_SetupMacroblock.cpp) =====
// 0x2FE6A0 SetupMacroblock (dec, address, motion, flags, kind): row and column of the macroblock (address / and % the width +0x13C);
// intra (flags & 1) waits for the IPU (bit 8 of 0x1000D400) and marks the current slot (+0x820, 0x140 bytes each from +0x6C8) not
// predicted; else kinds 1-3 form the prediction (0x2FDF98 with the column and row in pixels, the caller's t0-t3 passed on), wait,
// and finish it (0x300948), marking the slot predicted; another kind is an error (0x2FDDC8 with 0x6B0810, +0x12C = 1, returns 0); then
// the slot gets the motion type (when 1 and flags & 2), intra, and its output address in the current frame ([+0x1D0], or [+0x1F0] /
// [+0x1E0] by the picture structure +0x184) at (column * stride + row) * 0x180; returns 1
#include "decomp_d.h"
namespace fn_002fe6a0 {
PS2X_DECOMP(0x2FE6A0, SetupMacroblock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), motion = arg(ctx, 2), flags = arg(ctx, 3), kind = arg(ctx, 4);
    const int32_t address = static_cast<int32_t>(arg(ctx, 1)), width = static_cast<int32_t>(g.ld32(dec + 0x13C));
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    int32_t row, column;
    if (width == 0)
    {
        runtime->handleBreak(rdram, ctx);
        row = address < 0 ? 1 : -1;
        column = address;
    }
    else if (width == -1 && address == INT32_MIN)
        row = address, column = 0;
    else
        row = address / width, column = address % width;
    const uint32_t intra = flags & 1;
    const auto slot = [&](uint32_t field) { return dec + field + g.ld32(dec + 0x820) * 0x140; };
    const auto waitIpu = [&] {
        while ((g.ld32(0x1000D400u) >> 8) & 1)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    if (intra)
    {
        const uint32_t current = slot(0x6D8);
        waitIpu();
        g.st32(current, 0);
    }
    else if (kind - 1 < 3)
    {
        jal(rdram, ctx, runtime, 0x2FDF98u, {dec, static_cast<uint32_t>(column) << 4, static_cast<uint32_t>(row) << 4, flags});
        waitIpu();
        jal(rdram, ctx, runtime, 0x300948u, {dec});
        g.st32(slot(0x6D8), 1);
    }
    else
    {
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0810u, kind});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 0);
        return;
    }
    g.st32(slot(0x6D4), motion == 1 && (flags & 2) ? motion : 0);
    g.st32(slot(0x6D0), intra);
    const uint32_t structure = g.ld32(dec + 0x184);
    const uint32_t picture = structure == 3 ? g.ld32(dec + 0x1D0) : structure == 2 ? g.ld32(dec + 0x1F0) : g.ld32(dec + 0x1E0);
    g.st32(slot(0x6C8), g.ld32(picture) + (static_cast<uint32_t>(column) * g.ld32(picture + 0x10) + static_cast<uint32_t>(row)) * 0x180);
    ret(ctx, 1);
}
} // namespace fn_002fe6a0

// ===== 0x2FE8F0 MpegAddPredictionBlock (was 002fe8f0_MpegAddPredictionBlock.cpp) =====
// 0x2FE8F0 MpegAddPredictionBlock (dec, ref, mbY, mbX, y, rows, x, yOffset, then on the stack dy, dx, half, dir)
// (libmpeg motion compensation): adds a prediction to the current picture's list (dec +0x820 picks the 0x140-byte
// picture record at +0x5A0; its count at +0x6CC): a luma entry of 0x1C bytes at +0x48 and a chroma one at +0xB8 get the
// source position inside its 16x16 (8x8) macroblock, the destination in the output buffer (+0x830), the rows to copy
// before and after a macroblock edge (field pictures count rows in halves), the source addresses (the reference picture's
// base +0 and width +0x10 in macroblocks of 0x180 bytes, or the work buffer at +0x5A0 when +0x87C is 0) and the
// interpolation routines from 0x686788 / 0x6867A8 by the half-pixel flags; returns the new count
#include "decomp_d.h"
namespace fn_002fe8f0 {
PS2X_DECOMP(0x2FE8F0, MpegAddPredictionBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), ref = arg(ctx, 1);
    const int32_t mbY = static_cast<int32_t>(arg(ctx, 2)), mbX = static_cast<int32_t>(arg(ctx, 3));
    const int32_t y = static_cast<int32_t>(arg(ctx, 4)), rows = static_cast<int32_t>(arg(ctx, 5));
    const int32_t x = static_cast<int32_t>(arg(ctx, 6)), yOffset = static_cast<int32_t>(arg(ctx, 7));
    const uint32_t sp = reg(ctx, 29);
    const int32_t dx = static_cast<int32_t>(g.ld32(sp + 0)), dy = static_cast<int32_t>(g.ld32(sp + 8));
    const uint32_t shift = g.ld32(sp + 0x10) & 31, dir = g.ld32(sp + 0x18);
    const uint32_t cur = g.ld32(dec + 0x820);
    const uint32_t pic = dec + cur * 0x140; // the picture record: +0x5A0 work buffer, +0x6CC count
    const uint32_t n = g.ld32(pic + 0x6CC);
    const uint32_t luma = pic + 0x5A0 + n * 0x1C + 0x48, chroma = pic + 0x5A0 + n * 0x1C + 0xB8;
    const uint32_t out = g.ld32(dec + 0x830);
    // luma: source macroblock and position inside it
    const int32_t lx = (dx >> 1) + x;
    const int32_t ly = (shift != 0 ? (dy >> 1) << 1 : dy >> 1) + yOffset + (y + mbY);
    const int32_t mbSrcX = lx >> 4, mbSrcY = ly >> 4;
    const uint32_t width = g.ld32(ref + 0x10), base = g.ld32(ref + 0);
    const uint32_t srcMb = static_cast<uint32_t>(mbSrcX) * width + static_cast<uint32_t>(mbSrcY);
    const uint32_t src = base + srcMb * 0x180, srcBelow = (srcMb + width) * 0x180 + base;
    const int32_t inX = lx - (mbSrcX << 4), inY = ly - (mbSrcY << 4);
    g.st32(luma + 4, static_cast<uint32_t>(inX));
    g.st32(pic + n * 4 + 0x5A8, src);
    g.st32(pic + n * 4 + 0x5B8, srcBelow);
    g.st32(luma + 0, out + ((static_cast<uint32_t>(mbX) + static_cast<uint32_t>(y)) << 5));
    // rows before / after the macroblock edge
    auto split = [&](uint32_t at, int32_t rows, int32_t inRow, int32_t size, bool half) {
        const int32_t reach = static_cast<int32_t>(static_cast<uint32_t>(rows) << shift) + inRow;
        if (reach < (half ? size : size + 1))
        {
            g.st32(at + 8, static_cast<uint32_t>(rows));
            g.st32(at + 0xC, 0);
            return;
        }
        const int32_t before = (size >> shift) - (inRow >> shift) - (half ? 1 : 0);
        g.st32(at + 8, static_cast<uint32_t>(before));
        g.st32(at + 0xC, static_cast<uint32_t>(rows - before));
    };
    split(luma, rows, inY, 0x10, (dy & 1) != 0);
    uint32_t work;
    if (g.ld32(dec + 0x87C) == 0)
    {
        work = g.ld32(dec + g.ld32(dec + 0x820) * 0x140 + 0x5A0) + n * 0x600;
        g.st32(luma + 0x14, work + (static_cast<uint32_t>(inY) << 4));
        g.st32(luma + 0x18, work + (static_cast<uint32_t>(inY) << 4) + 0x300);
    }
    else
    {
        work = src;
        g.st32(luma + 0x18, srcBelow + (static_cast<uint32_t>(inY) << 4));
        g.st32(luma + 0x14, src + (static_cast<uint32_t>(inY) << 4));
    }
    const uint32_t dirBits = dir << 2;
    const int32_t halfDx = (dx + static_cast<int32_t>(static_cast<uint32_t>(dx) >> 31)) >> 1; // dx / 2
    const int32_t sdy = dy + static_cast<int32_t>(static_cast<uint32_t>(dy) >> 31);
    const int32_t halfDy = sdy >> 1;
    const uint32_t lumaFilter = dirBits | ((static_cast<uint32_t>(dx) & 1) << 1) | (static_cast<uint32_t>(dy) & 1);
    g.st32(luma + 0x10, 0x10u << shift);
    // chroma: half the motion
    const int32_t cx = ((dx + static_cast<int32_t>(static_cast<uint32_t>(dx) >> 31)) >> 2) + (x >> 1);
    const int32_t cy = (shift != 0 ? (sdy >> 2) << 1 : sdy >> 2) + (yOffset >> 1) +
                       ((y >> 1) + mbY);
    const int32_t cmbX = cx >> 3, cmbY = cy >> 3;
    const int32_t cinX = cx - (cmbX << 3), cinY = cy - (cmbY << 3);
    g.st32(chroma + 4, static_cast<uint32_t>(cinX));
    g.st32(chroma + 0, out + (((static_cast<uint32_t>(mbX) + static_cast<uint32_t>(y >> 1)) << 4) + 0x200));
    split(chroma, rows >> 1, cinY, 8, (halfDy & 1) != 0);
    const uint32_t step = (static_cast<uint32_t>((cmbX - mbSrcX) * 2 + (cmbY - mbSrcY))) * 0x180;
    if (g.ld32(dec + 0x87C) == 0)
    {
        const uint32_t at = work + step;
        g.st32(chroma + 0x18, at + (static_cast<uint32_t>(cinY) << 3) + 0x400);
        g.st32(chroma + 0x14, at + (static_cast<uint32_t>(cinY) << 3) + 0x100);
    }
    else
    {
        const uint32_t row = (static_cast<uint32_t>(cinY) << 3) + 0x100;
        // the second chroma plane wraps into the macroblock below past 0x300
        const uint32_t first = step + row < 0x301 ? src + step + row : srcBelow + step + row - 0x300;
        g.st32(chroma + 0x14, first);
        g.st32(chroma + 0x18, srcBelow + step + row);
    }
    g.st32(chroma + 0x10, 8u << shift);
    const uint32_t chromaFilter = dirBits | ((static_cast<uint32_t>(halfDx) & 1) << 1) | (static_cast<uint32_t>(halfDy) & 1);
    const uint32_t lumaFn = g.ld32(0x686788u + lumaFilter * 4);
    const uint32_t rec = dec + g.ld32(dec + 0x820) * 0x140;
    const uint32_t count = g.ld32(rec + 0x6CC) + 1;
    g.st32(rec + n * 4 + 0x5C8, lumaFn);
    const uint32_t chromaFn = g.ld32(0x6867A8u + chromaFilter * 4);
    g.st32(rec + 0x6CC, count);
    g.st32(rec + n * 4 + 0x5D8, chromaFn);
    ret(ctx, count);
}
} // namespace fn_002fe8f0

// ===== 0x2FED78 FinishOutputChannel (was 002fed78_FinishOutputChannel.cpp) =====
// 0x2FED78 FinishOutputChannel (dec, ch): for the channel's 0x140-byte block at dec + ch * 0x140: when active (+0x6D8) runs each of its +0x6CC parts'
// two hooks (+0x5C8 / +0x5D8 tables) on the part's records (+0x5A0 + i * 0x1C, +0x48 and +0xB8); warns with 0x2FDD70(dec,
// 0x6B0838) when both +0x6D0 and +0x6DC are set; then hands the output +0x6C8 on: 0x300888(out, +0x5A4) when +0x6D0 is set,
// 0x300888(out, dec+0x830) when +0x6DC is, else 0x300798(out, dec+0x830, +0x5A4) (tail jumps)
#include "decomp_d.h"
namespace fn_002fed78 {
PS2X_DECOMP(0x2FED78, FinishOutputChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), ch = arg(ctx, 1), off = ch * 0x140;
    setReg(ctx, 5, off); // a1 = ch * 0x140, as the game leaves it for the first hook
    if (g.ld32(dec + off + 0x6D8) != 0 && static_cast<int32_t>(g.ld32(dec + 0x6CC + off)) > 0)
    {
        for (int32_t i = 0;;)
        {
            const uint32_t rec = dec + 0x5A0 + off + static_cast<uint32_t>(i) * 0x1C;
            const uint32_t hookA = g.ld32(dec + 0x5C8 + off + static_cast<uint32_t>(i) * 4);
            setReg(ctx, 4, rec + 0x48);
            jal(rdram, ctx, runtime, hookA);
            const uint32_t hookB = g.ld32(dec + 0x5D8 + off + static_cast<uint32_t>(i) * 4);
            setReg(ctx, 4, rec + 0xB8);
            jal(rdram, ctx, runtime, hookB);
            i++;
            if (i >= static_cast<int32_t>(g.ld32(dec + 0x6CC + off)))
                break;
        }
    }
    if (g.ld32(dec + 0x6D0 + off) != 0 && g.ld32(dec + off + 0x6DC) != 0)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0838u});
    if (g.ld32(dec + 0x6D0 + off) != 0)
    {
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        setReg(ctx, 5, g.ld32(dec + off + 0x5A4));
        tailJump(ctx, 0x300888u);
    }
    else if (g.ld32(dec + off + 0x6DC) != 0)
    {
        setReg(ctx, 5, g.ld32(dec + 0x830));
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        tailJump(ctx, 0x300888u);
    }
    else
    {
        setReg(ctx, 5, g.ld32(dec + 0x830));
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        setReg(ctx, 6, g.ld32(dec + off + 0x5A4));
        tailJump(ctx, 0x300798u);
    }
}
} // namespace fn_002fed78

// ===== 0x2FEF98 DecodeSlice (was 002fef98_DecodeSlice.cpp) =====
// 0x2FEF98 DecodeSlice (dec): clears the slot index +0x820 and +0x824, then decodes macroblocks with 0x2FF1D8(dec, count) (width *
// height +0x13C * +0x140, halved for a field picture, +0x184 not 3) while it answers 1 or 3; flushes the IPU twice (0x300698); while
// the IPU FIFO (0x1000B020) holds data and the IPU is not busy (bit 14 of 0x10002010), feeds it (0x2F9A20 with [+0x868], unless the
// DMA 0x1000B420 runs or 0x1000B400 bit 8 is set) until +0x878 reports an error (0x2FDC08, returns 0); keeps the bitstream top
// (0x10002030, +0x848) and the bits left in its word (+0x84C, 32 unless the top is valid); a busy IPU is reset (0x2FDCA8) and an
// error flag +0x878 then returns 4 (else counts as 2); waits for the IPU, finishes the picture (0x2FED78) on a 0 answer and reports
// 0x6B0850 through 0x2FDD70 on 1 or 2; returns 1 for 0, else 0
#include "decomp_d.h"
namespace fn_002fef98 {
PS2X_DECOMP(0x2FEF98, DecodeSlice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kIpuBp = 0x10002020u, kIpuTop = 0x10002030u;
    const uint32_t kFifo = 0x1000B020u, kDmaChcr = 0x1000B400u, kDmaQwc = 0x1000B420u;
    g.st32(dec + 0x820, 0);
    uint32_t count = g.ld32(dec + 0x13C) * g.ld32(dec + 0x140);
    g.st32(dec + 0x824, 0);
    if (g.ld32(dec + 0x184) != 3)
        count = static_cast<uint32_t>(static_cast<int32_t>(count) >> 1);
    uint32_t state;
    do
        state = jal(rdram, ctx, runtime, 0x2FF1D8u, {dec, count});
    while (state == 1 || state == 3);
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    bool ok = true;
    if (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000))
    {
        do
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            if (g.ld32(kDmaQwc) == 0 && !(g.ld32(kDmaChcr) & 0x100))
                jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
            if (g.ld32(dec + 0x878) != 0)
            {
                jal(rdram, ctx, runtime, 0x2FDC08u);
                ret(ctx, 0);
                return;
            }
        } while (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000));
    }
    const uint32_t bp = g.ld32(kIpuBp);
    const uint64_t top = g.ldu64(kIpuTop);
    g.st32(dec + 0x848, static_cast<uint32_t>(top));
    const uint32_t used = bp & 0x1F;
    g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : used != 0 ? 32 - used : 0u);
    if (g.ld32(kIpuCtrl) & 0x4000)
    {
        jal(rdram, ctx, runtime, 0x2FDCA8u, {dec});
        ok = false;
    }
    if (!ok)
    {
        if (g.ld32(dec + 0x878) != 0)
        {
            ret(ctx, 4);
            return;
        }
        state = 2;
    }
    while ((g.ld32(0x1000D400u) >> 8) & 1)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    if (state == 0)
        jal(rdram, ctx, runtime, 0x2FED78u, {dec, g.ld32(dec + 0x820) == 0 ? 1u : 0u});
    if (state - 1 < 2)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0850u});
    ret(ctx, state == 0 ? 1u : 0u);
}
} // namespace fn_002fef98

// ===== 0x2FF1D8 DecodeSliceMacroblocks (was 002ff1d8_DecodeSliceMacroblocks.cpp) =====
// 0x2FF1D8 DecodeSliceMacroblocks (dec, count): the slice header (0x301858 with the macroblock address and increment on the stack, its
// non-zero answer returned), then for each macroblock below count: clears the slot's +0x6DC, flushes the IPU (0x300698), feeds it
// while its FIFO holds data (as DecodeSlice; an error stops it with 0x2FDC08), keeps the bitstream top and bits left; a busy IPU is
// reset (0x2FDCA8) and returns 4 with an error flag +0x878, else 2; an increment of 0 reads the next one (0x300570 with 23 bits
// gone or +0x12C set: 3; 0x300028; +0x12C set: 1); past count reports 0x6B0870 (0x2FDD70) and returns 2; a skipped macroblock
// (increment above 1) is set up by 0x3006D8, a coded one decodes its modes with 0x2FFAD0 (0 answer: 1); then SetupMacroblock
// (0x2FE6A0, 0 answer: 2), after the first one 0x2FED78 for the other slot; the address goes up, the slot flips and the increment
// goes down; +0x12C is cleared on each early end
#include "decomp_d.h"
namespace fn_002ff1d8 {
PS2X_DECOMP(0x2FF1D8, DecodeSliceMacroblocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t address = sp + 0x40, increment = sp + 0x44, type = sp + 0x48, motion = sp + 0x4C, dct = sp + 0x50;
    const uint32_t vectors = sp, fields = sp + 0x20, select = sp + 0x30;
    const uint32_t kIpuCtrl = 0x10002010u, kFifo = 0x1000B020u, kDmaChcr = 0x1000B400u, kDmaQwc = 0x1000B420u;
    g.st32(address, 0);
    g.st32(increment, 0);
    const uint32_t header = jal(rdram, ctx, runtime, 0x301858u, {dec, static_cast<uint32_t>(count), address, increment, vectors});
    if (header != 0)
    {
        ret(ctx, header);
        return;
    }
    const auto end = [&](uint32_t v) {
        g.st32(dec + 0x12C, 0);
        ret(ctx, v);
    };
    g.st32(dec + 0x12C, 0);
    while (static_cast<int32_t>(g.ld32(address)) < count)
    {
        g.st32(dec + 0x6DC + g.ld32(dec + 0x820) * 0x140, 0);
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        bool ok = true;
        if (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000))
        {
            do
            {
                pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
                if (g.ld32(kDmaQwc) == 0 && !(g.ld32(kDmaChcr) & 0x100))
                    jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
                if (g.ld32(dec + 0x878) != 0)
                {
                    jal(rdram, ctx, runtime, 0x2FDC08u);
                    ok = false;
                    break;
                }
            } while (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000));
        }
        if (ok)
        {
            const uint32_t bp = g.ld32(0x10002020u);
            const uint64_t top = g.ldu64(0x10002030u);
            g.st32(dec + 0x848, static_cast<uint32_t>(top));
            const uint32_t used = bp & 0x1F;
            g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : used != 0 ? 32 - used : 0u);
            if (g.ld32(kIpuCtrl) & 0x4000)
            {
                jal(rdram, ctx, runtime, 0x2FDCA8u, {dec});
                ok = false;
            }
        }
        if (!ok)
        {
            ret(ctx, g.ld32(dec + 0x878) != 0 ? 4u : 2u);
            return;
        }
        if (g.ld32(increment) == 0)
        {
            // the next macroblock address increment
            if (jal(rdram, ctx, runtime, 0x300570u, {dec, 0x17}) == 0 || g.ld32(dec + 0x12C) != 0)
                return end(3);
            g.st32(increment, jal(rdram, ctx, runtime, 0x300028u, {dec}));
            if (g.ld32(dec + 0x12C) != 0)
                return end(1);
        }
        if (!(static_cast<int32_t>(g.ld32(address)) < count))
        {
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0870u});
            ret(ctx, 2);
            return;
        }
        if (g.ld32(increment) == 1)
        {
            if (jal(rdram, ctx, runtime, 0x2FFAD0u, {dec, type, motion, dct, vectors, fields, select}) == 0)
                return end(1);
        }
        else if (jal(rdram, ctx, runtime, 0x3006D8u, {dec, vectors, motion, fields, type}) == 0)
            return end(2);
        if (jal(rdram, ctx, runtime, 0x2FE6A0u,
                {dec, g.ld32(address), g.ld32(increment), g.ld32(type), g.ld32(motion), vectors, fields, select}) == 0)
            return end(2);
        if (g.ld32(address) != 0)
            jal(rdram, ctx, runtime, 0x2FED78u, {dec, g.ld32(dec + 0x820) ^ 1});
        g.st32(address, g.ld32(address) + 1);
        g.st32(dec + 0x820, g.ld32(dec + 0x820) ^ 1);
        g.st32(increment, g.ld32(increment) - 1);
    }
    ret(ctx, 0);
}
} // namespace fn_002ff1d8

// ===== 0x2FF508 DecodeMotionVector (was 002ff508_DecodeMotionVector.cpp) =====
// 0x2FF508 DecodeMotionVector (dec, pmv, dmvector, hRSize, vRSize, dmv, mvscale, fullPel): MPEG-2's motion_vector through the IPU's VDEC:
// for the horizontal then the vertical part, the motion code (command 0x38000000: flush 0x300698, start, result from 0x300308; the
// bitstream top and bits left kept in +0x848 / +0x84C, +0x12C set when the result is 0), the residual (0x300488 with the r_size) when
// both are non-zero, then the predictor (halved for full-pel, the vertical one also scaled by mvscale) moved and wrapped into
// [-16 << r_size, 16 << r_size) and stored back; with dmv, the dual-prime differential (command 0x3C000000) after each part; returns
// the last (+0x12C) flag with dmv, else the vertical vector
#include "decomp_d.h"
namespace fn_002ff508 {
PS2X_DECOMP(0x2FF508, DecodeMotionVector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t dec = arg(ctx, 0), pmv = arg(ctx, 1), dmvector = arg(ctx, 2), hRSize = arg(ctx, 3), vRSize = arg(ctx, 4);
    const uint32_t dmv = arg(ctx, 5), mvscale = arg(ctx, 6), fullPel = arg(ctx, 7);
    uint32_t last = 0;
    // one VDEC command: its 16-bit signed answer
    const auto vdec = [&](uint32_t command) {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, command);
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x30000000u);
        const uint32_t r = jal(rdram, ctx, runtime, 0x300308u, {dec});
        setReg(ctx, 6, r); // left in a2
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ldu64(0x10002030u);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : (0 - (bp & 0x1F)) & 0x1F);
        last = r == 0 ? 1u : 0u;
        g.st32(dec + 0x12C, last);
        return static_cast<int32_t>(static_cast<int16_t>(r & 0xFFFF));
    };
    // decode_motion_vector: the predictor moved by code and residual, wrapped into range
    const auto move = [&](int32_t pred, int32_t code, uint32_t residual, uint32_t rSize) {
        const int32_t limit = static_cast<int32_t>(16u << (rSize & 31));
        setReg(ctx, 6, static_cast<uint32_t>(limit));
        if (fullPel)
            pred >>= 1;
        if (code > 0)
        {
            pred += static_cast<int32_t>((static_cast<uint32_t>(code - 1) << (rSize & 31)) + residual) + 1;
            if (!(pred < limit))
                pred -= limit * 2;
        }
        else if (code < 0)
        {
            pred = pred - 1 - static_cast<int32_t>((static_cast<uint32_t>(~code) << (rSize & 31)) + residual);
            if (pred < -limit)
                pred += limit * 2;
        }
        return fullPel ? static_cast<uint32_t>(pred) << 1 : static_cast<uint32_t>(pred);
    };

    int32_t code = vdec(0x38000000u);
    uint32_t residual = hRSize != 0 && code != 0 ? jal(rdram, ctx, runtime, 0x300488u, {dec, hRSize}) : 0;
    g.st32(pmv, move(static_cast<int32_t>(g.ld32(pmv)), code, residual, hRSize));
    if (dmv)
        g.st32(dmvector, static_cast<uint32_t>(vdec(0x3C000000u)));

    code = vdec(0x38000000u);
    residual = vRSize != 0 && code != 0 ? jal(rdram, ctx, runtime, 0x300488u, {dec, vRSize}) : 0;
    if (mvscale)
        g.st32(pmv + 4, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pmv + 4)) >> 1));
    const int32_t pred = static_cast<int32_t>(g.ld32(pmv + 4));
    setReg(ctx, 7, pmv + 4); // left in a3
    g.st32(pmv + 4, move(pred, code, residual, vRSize));
    if (mvscale)
        g.st32(pmv + 4, g.ld32(pmv + 4) << 1);
    if (dmv)
    {
        g.st32(dmvector + 4, static_cast<uint32_t>(vdec(0x3C000000u)));
        ret(ctx, last);
        return;
    }
    ret(ctx, g.ld32(pmv + 4));
}
} // namespace fn_002ff508

// ===== 0x2FF930 MpegDecodeMotionVectors (was 002ff930_MpegDecodeMotionVectors.cpp) =====
// 0x2FF930 MpegDecodeMotionVectors (dec, vectors, a2, table, k, full, t2, t3, stack: s6, s3, fp) (MPEG motion vectors, 0xB0-byte
// stack frame): with full == 1 and t2 and the stack's second word both 0, one bit (0x300488(dec, 1)) goes to table[k] and
// table[k + 2], vector k is decoded by 0x2FF508(dec, &vectors[k * 2], a2, t3, s6, s3, fp, 0) and copied to vector k + 2 (its
// word is returned); with full == 1 otherwise only that decode and copy; else table[k] = a bit, vector k decoded,
// table[k + 2] = a bit and vector k + 2 decoded (that call's result is returned)
#include "decomp_d.h"
namespace fn_002ff930 {
PS2X_DECOMP(0x2FF930, MpegDecodeMotionVectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inArgs = reg(ctx, 29);
    const uint64_t dec = reg64(ctx, 4), a2 = reg64(ctx, 6), t3 = reg64(ctx, 11);
    const uint32_t vectors = arg(ctx, 1), table = arg(ctx, 3), k = arg(ctx, 4);
    const bool full = reg64(ctx, 9) == 1, t2Zero = reg64(ctx, 10) == 0;
    const uint32_t s6 = g.ld32(inArgs), s3 = g.ld32(inArgs + 8), fpArg = g.ld32(inArgs + 0x10);
    auto getBit = [&]() {
        setReg64(ctx, 4, dec);
        setReg(ctx, 5, 1);
        return jal(rdram, ctx, runtime, 0x300488u);
    };
    auto setDecodeArgs = [&](uint32_t at) {
        setReg64(ctx, 4, dec);
        setReg(ctx, 5, at);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, t3);
        setReg(ctx, 8, s6);
        setReg(ctx, 9, s3);
        setReg(ctx, 10, fpArg);
        setReg(ctx, 11, 0);
    };
    auto decode = [&](uint32_t at) {
        setDecodeArgs(at);
        jal(rdram, ctx, runtime, 0x2FF508u);
    };
    const uint32_t entry = table + k * 4, vector = vectors + k * 8;
    {
        const Frame frame(ctx, 0xB0);
        g.st32(frame.at(0), table);
        if (full)
        {
            if (t2Zero && s3 == 0)
            {
                const uint32_t bit = getBit();
                g.st32(entry + 8, bit);
                g.st32(entry, bit);
            }
            decode(vector);
            g.st32(vector + 0x10, g.ld32(vector));
            g.st32(vector + 0x14, g.ld32(vector + 4));
            ret(ctx, g.ld32(vector));
            return;
        }
        g.st32(entry, getBit());
        decode(vector);
        g.st32(entry + 8, getBit());
    }
    setDecodeArgs(vector + 0x10);
    tailJump(ctx, 0x2FF508u); // the game's tail call (j), made from the caller's stack
}
} // namespace fn_002ff930

// ===== 0x2FFAD0 DecodeMacroblockModes (was 002ffad0_DecodeMacroblockModes.cpp) =====
// 0x2FFAD0 DecodeMacroblockModes (dec, mbType, motionType, dctType, pmv, fieldSelect, dmvector): one macroblock's header through the IPU:
// the picture type into the IPU control (bits 24-26), the macroblock type (VDEC 0x34000000; 0 reports 0x6B08C0 and returns 0 with
// +0x12C set); the motion type (2 bits by 0x300488, or 2 for frame_pred_frame_dct, or the concealment default), from it the vector
// count, field format, dual-prime and mvscale; the DCT type bit (frame pictures, coded or intra, not frame_pred_frame_dct); the
// quantiser scale (5 bits into +0x1C4); forward then backward vectors (MPEG-2: 0x2FF930 with the f_codes - 1; MPEG-1: 0x2FF508 with the
// full-pel flag and r_size), each ending the call with 0 on +0x12C; the concealment marker bit; for coded / intra blocks the block
// buffer cleared (0x3017B8) and the IPU block decode started (0x20000000 command with intra, DCT type, intra-DC flag +0x1C0 and
// quantiser) and its output kind kept in +0x828 / +0x82C, else the slot marked skipped (+0x6DC); then the intra-DC reset flag, the
// predictors reset for intra without concealment, and in P pictures a block with no motion gets zero vectors and the default motion
// type; returns 1
#include "decomp_d.h"
namespace fn_002ffad0 {
PS2X_DECOMP(0x2FFAD0, DecodeMacroblockModes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), mbType = arg(ctx, 1), motionType = arg(ctx, 2), dctType = arg(ctx, 3);
    const uint32_t pmv = arg(ctx, 4), fieldSelect = arg(ctx, 5), dmvector = arg(ctx, 6);
    const uint32_t kIpuCtrl = 0x10002010u, kIpuCmd = 0x10002000u;
    g.st32(kIpuCtrl, (g.ld32(kIpuCtrl) & 0xF8FFFFFFu) | g.ld32(dec + 0x160) << 24);
    setReg(ctx, 11, kIpuCtrl); // left in t3
    // the macroblock type through VDEC
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    g.st32(kIpuCmd, 0x34000000u);
    g.st32(dec + 0x828, 0);
    g.st32(dec + 0x82C, 0x30000000u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x300308u, {dec});
    setReg(ctx, 6, r);
    {
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ldu64(0x10002030u);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : (0 - (bp & 0x1F)) & 0x1F);
    }
    g.st32(dec + 0x12C, r == 0 ? 1u : 0u);
    const uint32_t type = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(r & 0xFFFF)));
    g.st32(mbType, type);
    if (type == 0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B08C0u});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 0);
        return;
    }

    // motion type
    const uint32_t structure0 = g.ld32(dec + 0x184);
    if (type & 0xC)
    {
        if (structure0 == 3 && g.ld32(dec + 0x18C) != 0)
            g.st32(motionType, 2);
        else
            g.st32(motionType, jal(rdram, ctx, runtime, 0x300488u, {dec, 2}));
    }
    else if ((type & 1) && g.ld32(dec + 0x190) != 0)
        g.st32(motionType, g.ld32(dec + 0x184) == 3 ? 2u : 1u);
    const uint32_t structure = g.ld32(dec + 0x184), motion = g.ld32(motionType);
    setReg(ctx, 6, structure); // left in a2
    uint32_t count, fieldFormat;
    if (structure == 3)
    {
        count = motion == 1 ? 2 : 1;
        fieldFormat = motion == 2 ? 1 : 0;
    }
    else
    {
        count = motion == 2 ? 2 : 1;
        fieldFormat = 0;
    }
    const uint32_t dualPrime = motion == 3 ? 1 : 0;
    const uint32_t mvscale = fieldFormat == 0 && structure == 3 ? 1 : 0;

    // DCT type
    uint32_t dct = 0;
    if (structure == 3 && g.ld32(dec + 0x18C) == 0 && (g.ld32(mbType) & 3) != 0)
        dct = jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    g.st32(dctType, dct);
    // quantiser scale
    if (g.ld32(mbType) & 0x10)
        g.st32(dec + 0x1C4, jal(rdram, ctx, runtime, 0x300488u, {dec, 5}));

    // motion vectors: forward (direction 0), backward (1)
    const auto vectors = [&](uint32_t direction) {
        if (g.ld32(dec + 0x858) != 0)
        {
            const uint32_t fcode = direction == 0 ? 0x174 : 0x17C; // horizontal, then vertical at +4
            g.st32(sp, g.ld32(dec + fcode + 4) - 1);
            g.st32(sp + 8, direction == 0 ? dualPrime : 0);
            g.st32(sp + 0x10, mvscale);
            jal(rdram, ctx, runtime, 0x2FF930u,
                {dec, pmv, dmvector, fieldSelect, direction, count, fieldFormat, g.ld32(dec + fcode) - 1});
        }
        else
        {
            const uint32_t at = direction == 0 ? 0x164 : 0x16C; // full-pel flag, then the f_code
            const uint32_t rSize = g.ld32(dec + at + 4) - 1;
            jal(rdram, ctx, runtime, 0x2FF508u, {dec, pmv + direction * 8, dmvector, rSize, rSize, 0, 0, g.ld32(dec + at)});
        }
    };
    if ((g.ld32(mbType) & 8) || ((g.ld32(mbType) & 1) && g.ld32(dec + 0x190) != 0))
        vectors(0);
    if (g.ld32(dec + 0x12C) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(mbType) & 4)
    {
        vectors(1);
        if (g.ld32(dec + 0x12C) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if ((g.ld32(mbType) & 1) && g.ld32(dec + 0x190) != 0)
        jal(rdram, ctx, runtime, 0x3006D0u, {dec, 1}); // the marker bit

    // the block decode
    const uint32_t slot = g.ld32(dec + 0x820) * 0x140;
    if (g.ld32(mbType) & 3)
    {
        jal(rdram, ctx, runtime, 0x3017B8u, {g.ld32(dec + 0x5A4 + slot), 0x300});
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        const uint32_t command = (g.ld32(mbType) & 1) << 27 | g.ld32(dctType) << 25 | g.ld32(dec + 0x1C0) << 26 |
                                 g.ld32(dec + 0x1C4) << 16 | 0x20000000u;
        g.st32(kIpuCmd, command);
        const uint32_t kind = command & 0xF0000000u;
        g.st32(dec + 0x82C, kind);
        g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0u : 1u);
    }
    else
        g.st32(dec + 0x6DC + g.ld32(dec + 0x820) * 0x140, 1);

    const uint32_t failed = g.ld32(dec + 0x12C);
    g.st32(dec + 0x1C0, 0);
    if (failed != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (!(g.ld32(mbType) & 1))
        g.st32(dec + 0x1C0, 1);
    else if (g.ld32(dec + 0x190) == 0)
    {
        // intra without concealment vectors: the predictors start again
        for (uint32_t at : {0x14u, 0x10u, 4u, 0u, 0x1Cu, 0x18u, 0xCu, 8u})
            g.st32(pmv + at, 0);
    }
    const uint32_t pictureType = g.ld32(dec + 0x160);
    if (pictureType == 2 && !(g.ld32(mbType) & 9))
    {
        // a P-picture block with no motion: zero forward vectors, frame / field motion
        g.st32(pmv, 0);
        g.st32(pmv + 0x14, 0);
        g.st32(pmv + 0x10, 0);
        g.st32(pmv + 4, 0);
        if (g.ld32(dec + 0x184) == 3)
            g.st32(motionType, pictureType);
        else
        {
            g.st32(motionType, 1);
            g.st32(fieldSelect, g.ld32(dec + 0x184) == 2 ? 1u : 0u);
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002ffad0

// ===== 0x300028 IpuGetMbAddrInc (was 00300028_IpuGetMbAddrInc.cpp) =====
// 0x300028 IpuGetMbAddrInc (dec): the macroblock address increment by IPU VDEC (0x30000000) and 0x300308, summed over escapes
// (code 0x23 adds 0x21; stuffing 0x22 adds nothing) until an ordinary code; IPU_TOP's word and the bits left in it are
// kept (+0x848 / +0x84C) and +0x12C = "VDEC gave 0"; for 0 an 11-bit peek (0x300570): 0xF (stuffing) is skipped
// (0x3006D0(dec, 11)) when +0x858 is set, else the error 0x2FDDC8(dec, 0x6B08E0, 0) and 1
#include "decomp_d.h"
namespace fn_00300028 {
PS2X_DECOMP(0x300028, IpuGetMbAddrInc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    uint32_t total = 0;
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, 0x30000000u);
        g.st32(dec + 0x82C, 0x30000000u);
        g.st32(dec + 0x828, 0);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        const uint64_t result = reg64(ctx, 2);
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ld64(0x10002030u);
        setReg(ctx, 5, bp);
        setReg64(ctx, 6, result);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        // PS2RECOMP-QUIRK: bgez / bgezl on this 64-bit register test only its low 32 bits here; the real EE tests all 64
        if (static_cast<int32_t>(top) >= 0)
            g.st32(dec + 0x84C, 0x20);
        else
            g.st32(dec + 0x84C, (0x20 - (bp & 0x1F)) & 0x1F);
        const int32_t code = static_cast<int16_t>(result & 0xFFFF);
        g.st32(dec + 0x12C, static_cast<uint32_t>(result) == 0);
        if (code == 0x22)
            continue;
        if (code == 0x23)
        {
            total += 0x21;
            continue;
        }
        if (code != 0)
        {
            ret(ctx, total + code);
            return;
        }
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0xB});
        const uint64_t peek = reg64(ctx, 2);
        if (g.ld32(dec + 0x858) != 0 && peek == 0xF)
        {
            jal(rdram, ctx, runtime, 0x3006D0u, {dec, 0xB});
            continue;
        }
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B08E0u, 0});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 1);
        return;
    }
}
} // namespace fn_00300028

// ===== 0x3001A0 IpuSync (was 003001a0_IpuSync.cpp) =====
// 0x3001A0 IpuSync (dec): while the IPU is busy (IPU_CTRL bit 31) without an end of code (bit 14), keeps its input fed (see
// the feed check, every 0x1389th try a reload); then +0x82C = 0
#include "decomp_d.h"
namespace fn_003001a0 {
PS2X_DECOMP(0x3001A0, IpuSync, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    // the IPU input check: with fewer than 32 bits in the FIFO for a command that reads it (0x2/0x3/0x4 << 28) and
    // the to-IPU DMA idle (QWC 0x1000B420), the input callback 0x2F9A20 refills it; so does every 0x1389th try. When the
    // callback fails (+0x878), 0x2FDC08 and stop
    auto feed = [&](uint32_t &tries) -> bool {
        const uint32_t bp = g.ld32(0x10002020u);
        const uint32_t cmd = g.ld32(dec + 0x82C);
        const uint32_t have = ((bp & 0xFF00u) >> 1) + ((bp & 0x30000u) >> 9) - (bp & 0x7Fu);
        auto refill = [&]() {
            setReg(ctx, 5, cmd);
            setReg(ctx, 6, tries);
            setReg(ctx, 7, 0x30000u);
            jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
            tries = 0;
            return g.ld32(dec + 0x878) != 0;
        };
        if ((cmd == 0x20000000u || cmd == 0x30000000u || cmd == 0x40000000u) && have < 0x20 && g.ld32(0x1000B420u) == 0)
            if (refill())
                return false;
        const bool early = static_cast<int32_t>(tries) < 0x1389;
        ++tries;
        if (!early && refill())
            return false;
        return true;
    };
    auto fail = [&]() {
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x2FDC08u);
        g.st32(dec + 0x82C, 0);
    };
    uint32_t ctrl = g.ld32(0x10002010u) & 0x80004000u;
    setReg(ctx, 5, 0x80004000u);
    setReg(ctx, 6, 0);
    if (ctrl != 0x80000000u)
    {
        g.st32(dec + 0x82C, 0);
        setReg(ctx, 2, 0x80000000u);
        retVoid(ctx);
        return;
    }
    uint32_t tries = 0;
    while (ctrl == 0x80000000u)
    {
        if (!feed(tries))
        {
            fail();
            retVoid(ctx);
            return;
        }
        ctrl = g.ld32(0x10002010u) & 0x80004000u;
    }
    g.st32(dec + 0x82C, 0);
    setReg(ctx, 2, ctrl);
    retVoid(ctx);
}
} // namespace fn_003001a0

// ===== 0x300308 IpuWaitCmd (was 00300308_IpuWaitCmd.cpp) =====
// 0x300308 IpuWaitCmd (dec): reads IPU_CMD until its busy bit (63, tested as bit 31) clears or the IPU sees an end of code
// (IPU_CTRL bit 14), keeping its input fed meanwhile (every 0x1F5th try a reload); +0x82C = 0; returns IPU_CMD
#include "decomp_d.h"
namespace fn_00300308 {
PS2X_DECOMP(0x300308, IpuWaitCmd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    // the IPU input check: with fewer than 32 bits in the FIFO for a command that reads it (0x2/0x3/0x4 << 28) and
    // the to-IPU DMA idle (QWC 0x1000B420), the input callback 0x2F9A20 refills it; so does every 0x1F5th try. When the
    // callback fails (+0x878), 0x2FDC08 and stop
    auto feed = [&](uint32_t &tries) -> bool {
        const uint32_t bp = g.ld32(0x10002020u);
        const uint32_t cmd = g.ld32(dec + 0x82C);
        const uint32_t have = ((bp & 0xFF00u) >> 1) + ((bp & 0x30000u) >> 9) - (bp & 0x7Fu);
        auto refill = [&]() {
            setReg(ctx, 5, cmd);
            setReg(ctx, 6, tries);
            setReg(ctx, 7, 0x30000u);
            jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
            tries = 0;
            return g.ld32(dec + 0x878) != 0;
        };
        if ((cmd == 0x20000000u || cmd == 0x30000000u || cmd == 0x40000000u) && have < 0x20 && g.ld32(0x1000B420u) == 0)
            if (refill())
                return false;
        const bool early = static_cast<int32_t>(tries) < 0x1F5;
        ++tries;
        if (!early && refill())
            return false;
        return true;
    };
    auto fail = [&]() {
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x2FDC08u);
        g.st32(dec + 0x82C, 0);
    };
    uint32_t tries = 0;
    setReg(ctx, 6, 0);
    uint64_t result = g.ld64(0x10002000u);
    // PS2RECOMP-QUIRK: bgez / bgezl on this 64-bit register test only its low 32 bits here; the real EE tests all 64
    while (static_cast<int32_t>(result) < 0 && (g.ld32(0x10002010u) & 0x4000u) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        if (!feed(tries))
        {
            fail();
            setReg64(ctx, 2, result);
            retVoid(ctx);
            return;
        }
        result = g.ld64(0x10002000u);
    }
    g.st32(dec + 0x82C, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00300308

// ===== 0x300488 IpuGetBits (was 00300488_IpuGetBits.cpp) =====
// 0x300488 IpuGetBits (dec, n): after 0x300698, reloads IPU_TOP (FDEC 0, 0x300308) when +0x828 asks or fewer than n bits are
// left; then FDEC n (IPU_CMD 0x40000000 | n; +0x828 = 1 for a command other than 2/3/4 << 28), 32 bits left and
// IPU_TOP read again; returns the n bits it had
#include "decomp_d.h"
namespace fn_00300488 {
PS2X_DECOMP(0x300488, IpuGetBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x300698u);
    if (g.ld32(dec + 0x828) != 0 || static_cast<int64_t>(sext(g.ld32(dec + 0x84C))) < static_cast<int64_t>(n))
    {
        g.st32(0x10002000u, 0x40000000u); // FDEC 0: reload IPU_TOP
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x40000000u);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        g.st32(dec + 0x848, reg(ctx, 2));
    }
    const uint64_t cmd = n | 0x40000000u;
    const uint64_t kind = cmd & 0xFFFFFFFFF0000000ull;
    g.st32(dec + 0x84C, 0x20);
    const uint32_t top = g.ld32(dec + 0x848);
    g.st32(0x10002000u, static_cast<uint32_t>(cmd));
    g.st32(dec + 0x82C, static_cast<uint32_t>(kind));
    const uint32_t bits = top >> ((0x20 - static_cast<uint32_t>(n)) & 31);
    g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0 : 1);
    setReg64(ctx, 5, cmd);
    setReg(ctx, 6, top);
    setReg64(ctx, 7, kind);
    setReg(ctx, 8, 0x40000000u);
    jal(rdram, ctx, runtime, 0x300308u, {dec});
    g.st32(dec + 0x848, reg(ctx, 2));
    ret(ctx, bits);
}
} // namespace fn_00300488

// ===== 0x300570 IpuShowBits (was 00300570_IpuShowBits.cpp) =====
// 0x300570 IpuShowBits (dec, n): the next n bits without using them up: reloads IPU_TOP (0x300698, FDEC 0, 0x300308; 32 bits
// left) when +0x828 asks or fewer than n are left; returns the top n bits of +0x848
#include "decomp_d.h"
namespace fn_00300570 {
PS2X_DECOMP(0x300570, IpuShowBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    if (g.ld32(dec + 0x828) != 0 || static_cast<int64_t>(sext(g.ld32(dec + 0x84C))) < static_cast<int64_t>(n))
    {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, 0x40000000u); // FDEC 0: reload IPU_TOP
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x40000000u);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        g.st32(dec + 0x848, reg(ctx, 2));
        g.st32(dec + 0x84C, 0x20);
    }
    ret(ctx, g.ld32(dec + 0x848) >> ((0u - static_cast<uint32_t>(n)) & 31));
}
} // namespace fn_00300570

// ===== 0x300600 IpuSkipBits (was 00300600_IpuSkipBits.cpp) =====
// 0x300600 IpuSkipBits (dec, n): after 0x300698, FDEC n (IPU_CMD 0x40000000 | n; +0x828 = 1 for a command other than 2/3/4 << 28),
// then IPU_TOP again (0x300308): +0x848 its word, +0x84C 32 bits left; returns the word
#include "decomp_d.h"
namespace fn_00300600 {
PS2X_DECOMP(0x300600, IpuSkipBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x300698u);
    const uint64_t cmd = n | 0x40000000u;
    const uint64_t kind = cmd & 0xFFFFFFFFF0000000ull;
    g.st32(0x10002000u, static_cast<uint32_t>(cmd));
    g.st32(dec + 0x82C, static_cast<uint32_t>(kind));
    g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0 : 1);
    jal(rdram, ctx, runtime, 0x300308u, {dec});
    const uint32_t top = reg(ctx, 2);
    g.st32(dec + 0x84C, 0x20);
    g.st32(dec + 0x848, top);
    ret(ctx, top);
}
} // namespace fn_00300600

// ===== 0x300698 IpuSyncIfBusy (was 00300698_IpuSyncIfBusy.cpp) =====
// 0x300698 IpuSyncIfBusy (): when IPU_CTRL (0x10002010) is busy (bit 31) without an end-of-code (bit 14), a tail jump to 0x3001A0
#include "decomp_d.h"
namespace fn_00300698 {
PS2X_DECOMP(0x300698, IpuSyncIfBusy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ctrl = g.ld32(0x10002010u);
    setReg(ctx, 5, 0x80004000u);
    setReg(ctx, 3, ctrl & 0x80004000u);
    setReg(ctx, 2, 0x80000000u);
    if ((ctrl & 0x80004000u) == 0x80000000u)
    {
        tailJump(ctx, 0x3001A0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00300698

// ===== 0x3006D0 Jump300600_3006D0 (was 003006d0_Jump300600_3006D0.cpp) =====
// 0x3006D0 Jump300600_3006D0 (...): j 0x300600 with the same arguments
#include "decomp_d.h"
namespace fn_003006d0 {
PS2X_DECOMP(0x3006D0, Jump300600_3006D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x300600u);
}
} // namespace fn_003006d0

// ===== 0x3006D8 BeginField (was 003006d8_BeginField.cpp) =====
// 0x3006D8 BeginField (dec, out, &mode, pair, &flags): marks the current field (dec->+0x820) of dec (+0x6DC of its 0x140-byte record = 1)
// and +0x1C0 = 1; for a structure (+0x160) of 2 clears out's +0, +0x14, +0x10, +4; mode = 2 for picture type (+0x184)
// 3, else 1 and both words of pair = (type == 2); for structure 1, reports 0x6B0890 (0x2FDD70(dec, ...)) and returns 0,
// else 1; bit 0 of flags is cleared
#include "decomp_d.h"
namespace fn_003006d8 {
PS2X_DECOMP(0x3006D8, BeginField, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), out = arg(ctx, 1), mode = arg(ctx, 2), pair = arg(ctx, 3), flags = arg(ctx, 4);
    const uint32_t field = g.ld32(dec + 0x820) * 0x140u;
    g.st32(field + dec + 0x6DC, 1);
    g.st32(dec + 0x1C0, 1);
    if (g.ld32(dec + 0x160) == 2)
    {
        g.st32(out, 0);
        g.st32(out + 0x14, 0);
        g.st32(out + 0x10, 0);
        g.st32(out + 4, 0);
    }
    if (g.ld32(dec + 0x184) != 3)
    {
        g.st32(mode, 1);
        const uint32_t frame = g.ld32(dec + 0x184) == 2;
        g.st32(pair, frame);
        g.st32(pair + 4, frame);
    }
    else
        g.st32(mode, 2);
    uint32_t result = 1;
    if (g.ld32(dec + 0x160) == 1)
    {
        setReg(ctx, 8, 2); // the game's t0-t2 at this (variadic) call
        setReg(ctx, 9, 1);
        setReg(ctx, 10, field);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0890u});
        result = 0;
    }
    g.st32(flags, g.ld32(flags) & ~1u);
    ret(ctx, result);
}
} // namespace fn_003006d8
