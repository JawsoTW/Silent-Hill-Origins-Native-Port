// IOP module mc2_d, part 1 of 2 (38 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_Mc2Start
//   00140_Mc2Init
//   00210_Mc2Shutdown
//   00344_Mc2CardCheck
//   0043C_Mc2CardThread
//   00568_Mc2GetFlag
//   0058C_Mc2SetFlag
//   005B0_Mc2TransferInit
//   00648_Mc2SecrHandlersOff
//   00670_Mc2Probe
//   006D0_Mc2ProbeOnce
//   00794_BuildCmd
//   00854_SetCmdCount
//   0087C_Transfer
//   008F8_AuthReset
//   0094C_SetAuthReset
//   0098C_CardProbe
//   009E0_SetCardProbe
//   00A20_CardReady
//   00A74_SetCardReady
//   00AB8_EraseBlock
//   00B28_EraseBlockOnce
//   00C18_SetEraseAddr
//   00CAC_ReadPage
//   00D3C_ReadPageOnce
//   00F24_SetReadAddr
//   00FB8_ReadData
//   00FFC_WritePage
//   0108C_WritePageOnce
//   011F4_SetWriteAddr
//   01288_WriteData
//   01330_Cmd24
//   01384_SetCmd24
//   013C8_GetSpec
//   01438_GetSpecOnce
//   01500_SetGetSpec
//   01540_SetTerminator
//   01594_SetSetTerminator

// ===== 00000_Mc2Start (was 00000_Mc2Start.cpp) =====
// mc2_d 0x0000 Mc2Start(): (argc, argv): the module entry. argc < 0 is the unload: Mc2Shutdown, then each card thread
// is deleted (terminated first when it is still running) and the semaphore deleted; returns 1. Else creates the
// two card threads (Mc2CardThread, priority 0x68, 0x800 bytes of stack; 1 when one can't be made) and the
// semaphore (count 1, max 0x40), and runs Mc2Init: 2 (resident, removable) when it worked, else 1.
#include "mc2_d.h"
namespace fn_mc2_d_00000_Mc2Start {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0000, Mc2Start)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x50); // next to the semaphore parameters given to CreateSema
    const uint32_t cards = mod(c, g_cards);
    if (static_cast<int32_t>(arg(c, 0)) < 0)
    {
        call(c, mod(c, fn::Mc2Shutdown));
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t t = cards + i * card::size + card::thread;
            if (call(c, mod(c, stub::DeleteThread), ld32(c, t)) != 0)
            {
                call(c, mod(c, stub::TerminateThread), ld32(c, t));
                call(c, mod(c, stub::DeleteThread), ld32(c, t));
            }
            st32(c, t, 0);
        }
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_sema)));
        return ret(c, 1);
    }
    const uint32_t th = f + 0x10; // {attr, option, entry, stack size, priority}
    for (uint32_t i = 0; i < 2; ++i)
    {
        st32(c, th + 0x00, 0x2000000);
        st32(c, th + 0x08, mod(c, fn::Mc2CardThread));
        st32(c, th + 0x10, 0x68);
        st32(c, th + 0x0C, 0x800);
        const uint32_t id = call(c, mod(c, stub::CreateThread), th);
        st32(c, cards + i * card::size + card::thread, id);
        if (id == 0)
            return ret(c, 1);
    }
    const uint32_t sema = f + 0x28; // {attr, option, initial, max}
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    ret(c, call(c, mod(c, fn::Mc2Init)) != 0 ? 2 : 1);
}
} // namespace fn_mc2_d_00000_Mc2Start

// ===== 00140_Mc2Init (was 00140_Mc2Init.cpp) =====
// mc2_d 0x0140 Mc2Init(): sets up the transfer, then for both cards (ports 2 and 3, slot 0): marks it to be checked and
// new, registers its dbcman dep (0 when that fails) and its sio2d entry. Returns 1.
#include "mc2_d.h"
namespace fn_mc2_d_00140_Mc2Init {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0140, Mc2Init)
{
    frame(c, 0x28);
    call(c, mod(c, fn::Mc2TransferInit));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t k = mod(c, g_cards) + i * card::size;
        st32(c, k + card::port, i + 2);
        st32(c, k + card::slot, 0);
        st32(c, k + card::check, 1);
        st32(c, mod(c, g_flags) + i * 4, 1);
        if (call(c, mod(c, fn::DepRegister), ld32(c, k + card::port), ld32(c, k + card::slot)) == 0)
            return ret(c, 0);
        call(c, mod(c, fn::DevInit), ld32(c, k + card::port), ld32(c, k + card::slot), ld32(c, k + card::thread));
    }
    ret(c, 1);
}
} // namespace fn_mc2_d_00140_Mc2Init

// ===== 00210_Mc2Shutdown (was 00210_Mc2Shutdown.cpp) =====
// mc2_d 0x0210 Mc2Shutdown(): under the semaphore, for both cards: takes its sio2d entry away; when a card is in, disconnects
// its dep, resets the device and terminates its thread; unregisters the dep. Then takes the authentication handlers
// back. Returns 1.
#include "mc2_d.h"
namespace fn_mc2_d_00210_Mc2Shutdown {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0210, Mc2Shutdown)
{
    const uint32_t f = frame(c, 0x38);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t k = mod(c, g_cards) + i * card::size;
        call(c, mod(c, fn::DevExit), ld32(c, k + card::port), ld32(c, k + card::slot));
        call(c, mod(c, fn::DevGet), k + card::type, k + card::port, k + card::slot, f + 0x10);
        if (ld32(c, f + 0x10) != 0)
        {
            call(c, mod(c, fn::DepDisconnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, fn::DevReset), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::TerminateThread), ld32(c, k + card::thread));
        }
        call(c, mod(c, fn::DepUnregister), ld32(c, k + card::port), ld32(c, k + card::slot));
    }
    call(c, mod(c, fn::Mc2SecrHandlersOff));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 1);
}
} // namespace fn_mc2_d_00210_Mc2Shutdown

// ===== 00344_Mc2CardCheck (was 00344_Mc2CardCheck.cpp) =====
// mc2_d 0x0344 Mc2CardCheck(): (i): a card turned up in card i's port: under the semaphore, authentication reset and probe;
// when both work, marks the card new if the probe said so, connects its dep and returns 1. Else 0.
#include "mc2_d.h"
namespace fn_mc2_d_00344_Mc2CardCheck {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0344, Mc2CardCheck)
{
    frame(c, 0x20);
    const uint32_t i = arg(c, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t k = mod(c, g_cards) + i * card::size;
    if (call(c, mod(c, fn::AuthReset), ld32(c, k + card::port), ld32(c, k + card::slot)) != 0)
    {
        const uint32_t r = call(c, mod(c, fn::Mc2Probe), ld32(c, k + card::port), ld32(c, k + card::slot));
        if (r != 0)
        {
            if (r == 2)
                st32(c, mod(c, g_flags) + (i << 2), 1);
            call(c, mod(c, fn::DepConnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            return ret(c, 1);
        }
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
} // namespace fn_mc2_d_00344_Mc2CardCheck

// ===== 0043C_Mc2CardThread (was 0043C_Mc2CardThread.cpp) =====
// mc2_d 0x043C Mc2CardThread(): (i): card i's thread, started when the card turns up: takes the card's port/slot from its
// sio2d entry, then every 30 vblanks asks the card for its terminator under the semaphore. When the card no longer
// answers: disconnects its dep, resets the device and exits.
#include "mc2_d.h"
namespace fn_mc2_d_0043C_Mc2CardThread {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x043C, Mc2CardThread)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t k = mod(c, g_cards) + arg(c, 0) * card::size;
    call(c, mod(c, fn::DevGet), k + card::type, k + card::port, k + card::slot, f + 0x10);
    for (int32_t n = 0;;)
    {
        do
        {
            call(c, mod(c, stub::WaitVblankEnd));
            ++n;
        } while (n % 30 != 0);
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
        if (call(c, mod(c, fn::GetTerminator), ld32(c, k + card::port), ld32(c, k + card::slot)) == 0)
        {
            call(c, mod(c, fn::DepDisconnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, fn::DevReset), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            call(c, mod(c, stub::ExitThread));
        }
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
}
} // namespace fn_mc2_d_0043C_Mc2CardThread

// ===== 00568_Mc2GetFlag (was 00568_Mc2GetFlag.cpp) =====
// mc2_d 0x0568 Mc2GetFlag(): (port, slot): 2 when the card in the port is marked new, else 0.
#include "mc2_d.h"
namespace fn_mc2_d_00568_Mc2GetFlag {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0568, Mc2GetFlag)
{
    ret(c, (ld32(c, mod(c, g_flags) + ((arg(c, 0) - 2) << 2)) != 0) << 1);
}
} // namespace fn_mc2_d_00568_Mc2GetFlag

// ===== 0058C_Mc2SetFlag (was 0058C_Mc2SetFlag.cpp) =====
// mc2_d 0x058C Mc2SetFlag(): (port, slot, value): sets the port's "new card" mark.
#include "mc2_d.h"
namespace fn_mc2_d_0058C_Mc2SetFlag {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x058C, Mc2SetFlag)
{
    st32(c, mod(c, g_flags) + ((arg(c, 0) - 2) << 2), arg(c, 2));
}
} // namespace fn_mc2_d_0058C_Mc2SetFlag

// ===== 005B0_Mc2TransferInit (was 005B0_Mc2TransferInit.cpp) =====
// mc2_d 0x05B0 Mc2TransferInit(): clears the SIO2 transfer, sets the port control words copied into every transfer, and gives
// secrman the module's command and device-id handlers for card authentication.
#include "mc2_d.h"
namespace fn_mc2_d_005B0_Mc2TransferInit {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x05B0, Mc2TransferInit)
{
    frame(c, 0x18);
    call(c, mod(c, stub::memset), mod(c, g_td), 0, 0x94);
    const uint32_t ctrl1 = mod(c, g_ctrl1), ctrl2 = mod(c, g_ctrl2);
    st8(c, ctrl1 + 1, 4);
    st8(c, ctrl1 + 2, 2);
    st8(c, ctrl1 + 0, 5);
    st16(c, ctrl2, 0xFFFF);
    st8(c, ctrl2 + 2, 5);
    const uint32_t w = ld32(c, ctrl2);
    st8(c, ctrl1 + 3, 0xFF);
    st32(c, ctrl2, w & 0xFCFFFFFF);
    call(c, mod(c, stub::SecrSetMcCommandHandler), mod(c, fn::SecrCommandHandler));
    call(c, mod(c, stub::SecrSetMcDevIDHandler), mod(c, fn::SecrDevIdHandler));
}
} // namespace fn_mc2_d_005B0_Mc2TransferInit

// ===== 00648_Mc2SecrHandlersOff (was 00648_Mc2SecrHandlersOff.cpp) =====
// mc2_d 0x0648 Mc2SecrHandlersOff(): takes the authentication handlers back from secrman.
#include "mc2_d.h"
namespace fn_mc2_d_00648_Mc2SecrHandlersOff {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0648, Mc2SecrHandlersOff)
{
    frame(c, 0x18);
    call(c, mod(c, stub::SecrSetMcCommandHandler), 0);
    call(c, mod(c, stub::SecrSetMcDevIDHandler), 0);
}
} // namespace fn_mc2_d_00648_Mc2SecrHandlersOff

// ===== 00670_Mc2Probe (was 00670_Mc2Probe.cpp) =====
// mc2_d 0x0670 Mc2Probe(): (port, slot): Mc2ProbeOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_00670_Mc2Probe {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0670, Mc2Probe)
{
    frame(c, 0x20);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::Mc2ProbeOnce), arg(c, 0), arg(c, 1));
        if (r != 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_00670_Mc2Probe

// ===== 006D0_Mc2ProbeOnce (was 006D0_Mc2ProbeOnce.cpp) =====
// mc2_d 0x06D0 Mc2ProbeOnce(): (port, slot): wakes a card up: authentication reset, authentication (secrman through sio2d),
// get terminator, set terminator 0x55, command 0xBF. 0 when a step fails, else 2 when the terminator query said 2
// (a card that is new to us), else 1.
#include "mc2_d.h"
namespace fn_mc2_d_006D0_Mc2ProbeOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x06D0, Mc2ProbeOnce)
{
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    if (call(c, mod(c, fn::AuthReset), port, slot) == 0)
        return ret(c, 0);
    const uint32_t cnum = call(c, mod(c, fn::SecrDevIdHandler), port, slot);
    if (call(c, mod(c, stub::Sio2dSecrAuthCard), port, slot, cnum) == 0)
        return ret(c, 0);
    const uint32_t t = call(c, mod(c, fn::GetTerminator), port, slot);
    if (t == 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::SetTerminator), port, slot, 0x55) == 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::CmdBF), port, slot, 0x55) == 0)
        return ret(c, 0);
    ret(c, t == 2 ? 2 : 1);
}
} // namespace fn_mc2_d_006D0_Mc2ProbeOnce

// ===== 00794_BuildCmd (was 00794_BuildCmd.cpp) =====
// mc2_d 0x0794 BuildCmd(): (port, slot, bytes, n, i, answer): makes the bytes command i of the transfer: sets the
// transfer's DMA parts (commands from g_cmdBuf, answers to g_reply, 0x24 words each, i of them), the port's
// control words, register word i (port | 0x70, the answer length at bits 8 and 18) and copies the n bytes to
// command i's buffer. The slot is not used.
#include "mc2_d.h"
namespace fn_mc2_d_00794_BuildCmd {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0794, BuildCmd)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = arg(c, 4), answer = arg(c, 5) & 0x1FF;
    const uint32_t t = mod(c, g_td);
    st32(c, t + td::outDma + 0, mod(c, g_reply));
    st32(c, t + td::inDma + 0, mod(c, g_cmdBuf));
    st32(c, t + td::outDma + 4, 0x24);
    st32(c, t + td::inDma + 4, 0x24);
    const uint32_t reg = (port & 3) | 0x70 | answer << 18 | answer << 8;
    st32(c, t + td::inDma + 8, i);
    st32(c, t + td::ctrl1 + port * 4, ld32(c, mod(c, g_ctrl1)));
    st32(c, t + td::ctrl2 + port * 4, ld32(c, mod(c, g_ctrl2)));
    st32(c, t + td::regdata + i * 4, reg);
    call(c, mod(c, stub::memcpy), mod(c, g_cmdBuf) + i * kCmdSize, arg(c, 2), arg(c, 3));
}
} // namespace fn_mc2_d_00794_BuildCmd

// ===== 00854_SetCmdCount (was 00854_SetCmdCount.cpp) =====
// mc2_d 0x0854 SetCmdCount(): (n): the transfer has n commands: both DMA counts, and register word n = 0 ends the list.
#include "mc2_d.h"
namespace fn_mc2_d_00854_SetCmdCount {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0854, SetCmdCount)
{
    const uint32_t n = arg(c, 0), t = mod(c, g_td);
    st32(c, t + td::inDma + 8, n);
    st32(c, t + td::outDma + 8, n);
    st32(c, t + td::regdata + n * 4, 0);
    ret(c, t + td::inDma + 8); // v0 still holds the address it stored through
}
} // namespace fn_mc2_d_00854_SetCmdCount

// ===== 0087C_Transfer (was 0087C_Transfer.cpp) =====
// mc2_d 0x087C Transfer(): sends the transfer through sio2man, up to five times, until the SIO2 status says it went
// through (bits 12-15 = 1). 1 then, else 0.
#include "mc2_d.h"
namespace fn_mc2_d_0087C_Transfer {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x087C, Transfer)
{
    frame(c, 0x20);
    for (int n = 0;;)
    {
        call(c, mod(c, stub::sio2_mc2_transfer_init));
        call(c, mod(c, stub::sio2_transfer2), mod(c, g_td));
        call(c, mod(c, stub::sio2_transfer_reset3));
        if ((ld32(c, mod(c, g_td) + td::stat6c) & 0xF000) == 0x1000)
            return ret(c, 1);
        if (++n >= 5)
            return ret(c, 0);
    }
}
} // namespace fn_mc2_d_0087C_Transfer

// ===== 008F8_AuthReset (was 008F8_AuthReset.cpp) =====
// mc2_d 0x08F8 AuthReset(): (port, slot): sends SetAuthReset alone; 1 when the transfer went through and answer byte 0x3 is 0x2B.
#include "mc2_d.h"
namespace fn_mc2_d_008F8_AuthReset {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x08F8, AuthReset)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetAuthReset), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x3)) == 0x2B);
}
} // namespace fn_mc2_d_008F8_AuthReset

// ===== 0094C_SetAuthReset (was 0094C_SetAuthReset.cpp) =====
// mc2_d 0x094C SetAuthReset(): (port, slot, i): puts {0x81, 0xF3} in the transfer as command i.
// The authentication reset (0xF3).
#include "mc2_d.h"
namespace fn_mc2_d_0094C_SetAuthReset {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x094C, SetAuthReset)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0xF3);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x5);
}
} // namespace fn_mc2_d_0094C_SetAuthReset

// ===== 0098C_CardProbe (was 0098C_CardProbe.cpp) =====
// mc2_d 0x098C CardProbe(): (port, slot): sends SetCardProbe alone; 1 when the transfer went through and answer byte 0x3 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_0098C_CardProbe {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x098C, CardProbe)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCardProbe), arg(c, 0), arg(c, 1), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x3)) == 0x55);
}
} // namespace fn_mc2_d_0098C_CardProbe

// ===== 009E0_SetCardProbe (was 009E0_SetCardProbe.cpp) =====
// mc2_d 0x09E0 SetCardProbe(): (port, slot, i): puts {0x81, 0x11} in the transfer as command i.
// The card probe (0x11).
#include "mc2_d.h"
namespace fn_mc2_d_009E0_SetCardProbe {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x09E0, SetCardProbe)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x11);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0x4);
}
} // namespace fn_mc2_d_009E0_SetCardProbe

// ===== 00A20_CardReady (was 00A20_CardReady.cpp) =====
// mc2_d 0x0A20 CardReady(): (port, slot, value): sends SetCardReady alone; 1 when the transfer went through and answer byte 0x3 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_00A20_CardReady {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0A20, CardReady)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCardReady), arg(c, 0), arg(c, 1), arg(c, 2), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x3)) == 0x55);
}
} // namespace fn_mc2_d_00A20_CardReady

// ===== 00A74_SetCardReady (was 00A74_SetCardReady.cpp) =====
// mc2_d 0x0A74 SetCardReady(): (port, slot, value, i): puts {0x81, 0x12, value} in the transfer as command i.
// The "ready?" query (0x12).
#include "mc2_d.h"
namespace fn_mc2_d_00A74_SetCardReady {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0A74, SetCardReady)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x12);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x4);
}
} // namespace fn_mc2_d_00A74_SetCardReady

// ===== 00AB8_EraseBlock (was 00AB8_EraseBlock.cpp) =====
// mc2_d 0x0AB8 EraseBlock(): (port, slot, page): EraseBlockOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_00AB8_EraseBlock {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0AB8, EraseBlock)
{
    frame(c, 0x28);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::EraseBlockOnce), arg(c, 0), arg(c, 1), arg(c, 2));
        if (r != 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_00AB8_EraseBlock

// ===== 00B28_EraseBlockOnce (was 00B28_EraseBlockOnce.cpp) =====
// mc2_d 0x0B28 EraseBlockOnce(): (port, slot, page): set erase address + erase in one transfer; when both answered 0x55, asks
// "ready?" up to ten times, 1 ms apart. 1 once the card says it is ready, else 0.
#include "mc2_d.h"
namespace fn_mc2_d_00B28_EraseBlockOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0B28, EraseBlockOnce)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    call(c, mod(c, fn::SetEraseAddr), port, slot, arg(c, 2), 0);
    call(c, mod(c, fn::SetEraseCmd), port, slot, 1);
    call(c, mod(c, fn::SetCmdCount), 2);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t r = mod(c, g_reply);
    if (ld8(c, r + 8) != 0x55 || ld8(c, r + kCmdSize + 3) != 0x55)
        return ret(c, 0);
    for (int n = 0; n < 10; ++n)
    {
        call(c, mod(c, stub::DelayThread), 1000);
        if (call(c, mod(c, fn::CardReady), port, slot, 0) == 1 && ld8(c, r + 3) == 0x55)
            return ret(c, 1);
    }
    ret(c, 0);
}
} // namespace fn_mc2_d_00B28_EraseBlockOnce

// ===== 00C18_SetEraseAddr (was 00C18_SetEraseAddr.cpp) =====
// mc2_d 0x0C18 SetEraseAddr(): (port, slot, page, i): puts {0x81, 0x21, page bytes 0-3, their xor} in the transfer as
// command i: the page the next erase works on.
#include "mc2_d.h"
namespace fn_mc2_d_00C18_SetEraseAddr {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0C18, SetEraseAddr)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x2C);
    const uint32_t page = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x21);
    st8(c, f + 0x1B, page >> 8);
    st8(c, f + 0x1A, page);
    st8(c, f + 0x1C, page >> 16);
    st8(c, f + 0x1D, page >> 24);
    st8(c, f + 0x1E, call(c, mod(c, fn::Checksum), f + 0x1A, 4));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 7, arg(c, 3), 9);
}
} // namespace fn_mc2_d_00C18_SetEraseAddr

// ===== 00CAC_ReadPage (was 00CAC_ReadPage.cpp) =====
// mc2_d 0x0CAC ReadPage(): (port, slot, page, size, buffer): ReadPageOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_00CAC_ReadPage {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0CAC, ReadPage)
{
    frame(c, 0x38);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::ReadPageOnce), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), arg(c, 4));
        if (r != 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_00CAC_ReadPage

// ===== 00D3C_ReadPageOnce (was 00D3C_ReadPageOnce.cpp) =====
// mc2_d 0x0D3C ReadPageOnce(): (port, slot, page, size, buffer): probe, then one transfer: set read address, a read of
// each 128 bytes, end. Checks every piece's xor byte and 0x55 and copies it to the buffer. 1 when all is well and
// the end answered 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_00D3C_ReadPageOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0D3C, ReadPageOnce)
{
    const uint32_t f = frame(c, 0x40);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), page = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 3));
    uint32_t buffer = arg(c, 4);
    if (call(c, mod(c, fn::CardProbe), port, slot) != 1)
        return ret(c, 0);
    call(c, mod(c, fn::SetReadAddr), port, slot, page, 0);
    uint32_t i = 1;
    for (int32_t left = size; left > 0; left -= 0x80)
        call(c, mod(c, fn::ReadData), port, slot, left < 0x81 ? left : 0x80, i++);
    call(c, mod(c, fn::SetRwEnd), port, slot, i++);
    call(c, mod(c, fn::SetCmdCount), i);
    const uint32_t r = mod(c, g_reply);
    if (call(c, mod(c, fn::Transfer)) == 0 || ld8(c, r + 8) != 0x55)
        return ret(c, 0);
    if (1 < static_cast<int32_t>(i - 1))
    {
        st32(c, f + 0x10, i - 1); // the read commands are 1 .. i - 2
        int32_t left = size;
        for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, f + 0x10)); ++k)
        {
            const uint32_t n = left < 0x81 ? left : 0x80;
            const uint32_t data = r + k * kCmdSize + 4;
            const uint8_t sum = ld8(c, data + n);
            if (call(c, mod(c, fn::Checksum), data, n) != sum)
                return ret(c, 0);
            if (ld8(c, data + n + 1) != 0x55)
                return ret(c, 0);
            call(c, mod(c, stub::memcpy), buffer, data, n);
            buffer += 0x80;
            left -= 0x80;
        }
    }
    ret(c, ld8(c, r + (i - 1) * kCmdSize + 3) == 0x55);
}
} // namespace fn_mc2_d_00D3C_ReadPageOnce

// ===== 00F24_SetReadAddr (was 00F24_SetReadAddr.cpp) =====
// mc2_d 0x0F24 SetReadAddr(): (port, slot, page, i): puts {0x81, 0x23, page bytes 0-3, their xor} in the transfer as
// command i: the page the next read works on.
#include "mc2_d.h"
namespace fn_mc2_d_00F24_SetReadAddr {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0F24, SetReadAddr)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x2C);
    const uint32_t page = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x23);
    st8(c, f + 0x1B, page >> 8);
    st8(c, f + 0x1A, page);
    st8(c, f + 0x1C, page >> 16);
    st8(c, f + 0x1D, page >> 24);
    st8(c, f + 0x1E, call(c, mod(c, fn::Checksum), f + 0x1A, 4));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 7, arg(c, 3), 9);
}
} // namespace fn_mc2_d_00F24_SetReadAddr

// ===== 00FB8_ReadData (was 00FB8_ReadData.cpp) =====
// mc2_d 0x0FB8 ReadData(): (port, slot, n, i): puts {0x81, 0x43, n} (read n bytes) in the transfer as command i.
#include "mc2_d.h"
namespace fn_mc2_d_00FB8_ReadData {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0FB8, ReadData)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t n = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x1A, n);
    st8(c, f + 0x19, 0x43);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), n + 6);
}
} // namespace fn_mc2_d_00FB8_ReadData

// ===== 00FFC_WritePage (was 00FFC_WritePage.cpp) =====
// mc2_d 0x0FFC WritePage(): (port, slot, page, data, size): WritePageOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_00FFC_WritePage {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0FFC, WritePage)
{
    frame(c, 0x38);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::WritePageOnce), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), arg(c, 4));
        if (r != 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_00FFC_WritePage

// ===== 0108C_WritePageOnce (was 0108C_WritePageOnce.cpp) =====
// mc2_d 0x108C WritePageOnce(): (port, slot, page, data, size): one transfer: set write address, a write of each 128 bytes,
// end. 1 when the address, every piece and the end answered 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_0108C_WritePageOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x108C, WritePageOnce)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), page = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 4));
    uint32_t data = arg(c, 3);
    call(c, mod(c, fn::SetWriteAddr), port, slot, page, 0);
    uint32_t i = 1;
    for (int32_t left = size; left > 0; left -= 0x80, data += 0x80)
        call(c, mod(c, fn::WriteData), port, slot, data, left < 0x81 ? left : 0x80, i++);
    call(c, mod(c, fn::SetRwEnd), port, slot, i++);
    call(c, mod(c, fn::SetCmdCount), i);
    const uint32_t r = mod(c, g_reply);
    if (call(c, mod(c, fn::Transfer)) == 0 || ld8(c, r + 8) != 0x55)
        return ret(c, 0);
    int32_t left = size;
    for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(i - 1); ++k, left -= 0x80)
    {
        const uint32_t n = left < 0x81 ? left : 0x80;
        if (ld8(c, r + k * kCmdSize + 5 + n) != 0x55)
            return ret(c, 0);
    }
    ret(c, ld8(c, r + (i - 1) * kCmdSize + 3) == 0x55);
}
} // namespace fn_mc2_d_0108C_WritePageOnce

// ===== 011F4_SetWriteAddr (was 011F4_SetWriteAddr.cpp) =====
// mc2_d 0x11F4 SetWriteAddr(): (port, slot, page, i): puts {0x81, 0x22, page bytes 0-3, their xor} in the transfer as
// command i: the page the next write works on.
#include "mc2_d.h"
namespace fn_mc2_d_011F4_SetWriteAddr {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x11F4, SetWriteAddr)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x2C);
    const uint32_t page = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x22);
    st8(c, f + 0x1B, page >> 8);
    st8(c, f + 0x1A, page);
    st8(c, f + 0x1C, page >> 16);
    st8(c, f + 0x1D, page >> 24);
    st8(c, f + 0x1E, call(c, mod(c, fn::Checksum), f + 0x1A, 4));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 7, arg(c, 3), 9);
}
} // namespace fn_mc2_d_011F4_SetWriteAddr

// ===== 01288_WriteData (was 01288_WriteData.cpp) =====
// mc2_d 0x1288 WriteData(): (port, slot, data, n, i): puts {0x81, 0x42, n, the n bytes, their xor} (write n bytes) in
// the transfer as command i.
#include "mc2_d.h"
namespace fn_mc2_d_01288_WriteData {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1288, WriteData)
{
    const uint32_t f = frame(c, 0xB8);
    saveRa(c, 0xB4);
    const uint32_t data = arg(c, 2), n = arg(c, 3);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x42);
    st8(c, f + 0x1A, n);
    call(c, mod(c, stub::memcpy), f + 0x1B, data, n);
    const uint32_t sum = call(c, mod(c, fn::Checksum), data, n);
    st8(c, f + 0x18 + n + 3, sum);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, n + 4, arg(c, 4), n + 6);
}
} // namespace fn_mc2_d_01288_WriteData

// ===== 01330_Cmd24 (was 01330_Cmd24.cpp) =====
// mc2_d 0x1330 Cmd24(): (port, slot, value): sends SetCmd24 alone; 1 when the transfer went through and answer byte 0x85 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_01330_Cmd24 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1330, Cmd24)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetCmd24), arg(c, 0), arg(c, 1), arg(c, 2), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x85)) == 0x55);
}
} // namespace fn_mc2_d_01330_Cmd24

// ===== 01384_SetCmd24 (was 01384_SetCmd24.cpp) =====
// mc2_d 0x1384 SetCmd24(): (port, slot, value, i): puts {0x81, 0x24, value} in the transfer as command i.
// Command 0x24 (its answer is 0x86 bytes).
#include "mc2_d.h"
namespace fn_mc2_d_01384_SetCmd24 {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1384, SetCmd24)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x24);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x86);
}
} // namespace fn_mc2_d_01384_SetCmd24

// ===== 013C8_GetSpec (was 013C8_GetSpec.cpp) =====
// mc2_d 0x13C8 GetSpec(): (port, slot, out): GetSpecOnce up to three times, until it gives nonzero. Returns its last result.
#include "mc2_d.h"
namespace fn_mc2_d_013C8_GetSpec {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x13C8, GetSpec)
{
    frame(c, 0x28);
    uint32_t r = 0;
    for (int i = 0; i < 3; ++i)
    {
        r = call(c, mod(c, fn::GetSpecOnce), arg(c, 0), arg(c, 1), arg(c, 2));
        if (r != 0)
            break;
    }
    ret(c, r);
}
} // namespace fn_mc2_d_013C8_GetSpec

// ===== 01438_GetSpecOnce (was 01438_GetSpecOnce.cpp) =====
// mc2_d 0x1438 GetSpecOnce(): (port, slot, out): the spec query; when its xor byte (checked twice) and 0x55 are right,
// copies the 8 spec bytes (answer bytes 3..10: page size, block size, card size) to out. 1 then, else 0.
#include "mc2_d.h"
namespace fn_mc2_d_01438_GetSpecOnce {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1438, GetSpecOnce)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), out = arg(c, 2);
    call(c, mod(c, fn::SetGetSpec), port, slot, 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t spec = mod(c, g_reply) + 3;
    uint8_t sum = ld8(c, spec + 8);
    if (call(c, mod(c, fn::Checksum), spec, 8) != sum)
        return ret(c, 0);
    if (ld8(c, spec + 9) != 0x55)
        return ret(c, 0);
    sum = ld8(c, spec + 8);
    if (call(c, mod(c, fn::Checksum), spec, 8) != sum)
        return ret(c, 0);
    // PS2RECOMP-QUIRK: the 8 bytes are copied with lwl/lwr pairs from an address 3 mod 4. PS2Recomp's IOP has no
    // lwl->lwr forwarding, so each lwr merges into the register as it was before the lwl: only the lowest byte
    // comes from the card, the other three are what the registers held (a3 = 2 from SetGetSpec's length, t0 =
    // 0x0D00 from BuildCmd's answer length). The R3000 copies spec[0..7] straight.
    st8(c, out + 0, ld8(c, spec + 0));
    st8(c, out + 1, 0);
    st8(c, out + 2, 0);
    st8(c, out + 3, 0);
    st8(c, out + 4, ld8(c, spec + 4));
    st8(c, out + 5, 0x0D);
    st8(c, out + 6, 0);
    st8(c, out + 7, 0);
    ret(c, 1);
}
} // namespace fn_mc2_d_01438_GetSpecOnce

// ===== 01500_SetGetSpec (was 01500_SetGetSpec.cpp) =====
// mc2_d 0x1500 SetGetSpec(): (port, slot, i): puts {0x81, 0x26} in the transfer as command i.
// The card spec query (0x26).
#include "mc2_d.h"
namespace fn_mc2_d_01500_SetGetSpec {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1500, SetGetSpec)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x26);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 2, arg(c, 2), 0xD);
}
} // namespace fn_mc2_d_01500_SetGetSpec

// ===== 01540_SetTerminator (was 01540_SetTerminator.cpp) =====
// mc2_d 0x1540 SetTerminator(): (port, slot, value): sends SetSetTerminator alone; 1 when the transfer went through and answer byte 0x4 is 0x55.
#include "mc2_d.h"
namespace fn_mc2_d_01540_SetTerminator {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1540, SetTerminator)
{
    frame(c, 0x18);
    call(c, mod(c, fn::SetSetTerminator), arg(c, 0), arg(c, 1), arg(c, 2), 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    ret(c, ld8(c, mod(c, g_reply + 0x4)) == 0x55);
}
} // namespace fn_mc2_d_01540_SetTerminator

// ===== 01594_SetSetTerminator (was 01594_SetSetTerminator.cpp) =====
// mc2_d 0x1594 SetSetTerminator(): (port, slot, value, i): puts {0x81, 0x27, value} in the transfer as command i.
// The "set terminator" command (0x27).
#include "mc2_d.h"
namespace fn_mc2_d_01594_SetSetTerminator {
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1594, SetSetTerminator)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x27);
    st8(c, f + 0x1A, arg(c, 2));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), 0x5);
}
} // namespace fn_mc2_d_01594_SetSetTerminator
