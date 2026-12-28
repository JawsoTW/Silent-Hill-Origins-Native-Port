// IOP module sio2man, part 1 of 1 (49 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_sio2_ctrl_set
//   00014_sio2_ctrl_get
//   00028_sio2_stat6c_get
//   0003C_sio2_portN_ctrl1_set
//   00054_sio2_portN_ctrl1_get
//   0006C_sio2_portN_ctrl2_set
//   00084_sio2_portN_ctrl2_get
//   0009C_sio2_stat70_get
//   000B0_sio2_regN_set
//   000C8_sio2_regN_get
//   000E0_sio2_stat74_get
//   000F4_sio2_unkn78_set
//   00108_sio2_unkn78_get
//   0011C_sio2_unkn7c_set
//   00130_sio2_unkn7c_get
//   00144_sio2_data_out
//   00154_sio2_data_in
//   00164_sio2_stat_set
//   00178_sio2_stat_get
//   0018C_Sio2CtrlInit
//   001AC_Sio2CtrlReset
//   001D4_Sio2SendTransfer
//   002FC_Sio2CtrlStart
//   00324_Sio2RecvTransfer
//   0039C_Sio2BasicThread
//   00584_Sio2IntrHandler
//   005C0_Sio2CreateEventFlag
//   005EC_Sio2CreateThread
//   00634_start
//   0081C_shutdown
//   00874_sio2_pad_transfer_init_locked
//   008A4_sio2_mc_transfer_init_locked
//   008D4_sio2_transfer_reset_unlock
//   00904_sio2_pad_transfer_init
//   00954_sio2_mc_transfer_init
//   009A4_sio2_mtap_transfer_init
//   009F4_sio2_rm_transfer_init
//   00A44_sio2_unk_transfer_init
//   00A94_sio2_transfer
//   00AEC_sio2_transfer_reset
//   00B14_sio2_mtap_change_slot_set
//   00B24_sio2_mtap_get_slot_max_set
//   00B34_sio2_mtap_get_slot_max2_set
//   00B44_sio2_mtap_update_slots_set
//   00B54_sio2_mtap_change_slot
//   00BCC_sio2_mtap_get_slot_max
//   00C00_sio2_mtap_get_slot_max2
//   00C34_sio2_mtap_update_slots
//   00D78_ExportNop

// ===== 00000_sio2_ctrl_set (was 00000_sio2_ctrl_set.cpp) =====
// sio2man 0x0000 sio2_ctrl_set(value): writes the SIO2 control register.
#include "sio2man.h"
namespace fn_sio2man_00000_sio2_ctrl_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0000, sio2_ctrl_set)
{
    st32(c, hw::CTRL, arg(c, 0));
    ret(c, hw::CTRL); // v0 is left holding the register's address
}
} // namespace fn_sio2man_00000_sio2_ctrl_set

// ===== 00014_sio2_ctrl_get (was 00014_sio2_ctrl_get.cpp) =====
// sio2man 0x0014 sio2_ctrl_get(): the SIO2 control register.
#include "sio2man.h"
namespace fn_sio2man_00014_sio2_ctrl_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0014, sio2_ctrl_get)
{
    ret(c, ld32(c, hw::CTRL));
}
} // namespace fn_sio2man_00014_sio2_ctrl_get

// ===== 00028_sio2_stat6c_get (was 00028_sio2_stat6c_get.cpp) =====
// sio2man 0x0028 sio2_stat6c_get(): SIO2 status register 0x6C (per-port "device answered" bits).
#include "sio2man.h"
namespace fn_sio2man_00028_sio2_stat6c_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0028, sio2_stat6c_get)
{
    ret(c, ld32(c, hw::STAT6C));
}
} // namespace fn_sio2man_00028_sio2_stat6c_get

// ===== 0003C_sio2_portN_ctrl1_set (was 0003C_sio2_portN_ctrl1_set.cpp) =====
// sio2man 0x003C sio2_portN_ctrl1_set(port, value): port control word 1 of one of the 4 ports.
#include "sio2man.h"
namespace fn_sio2man_0003C_sio2_portN_ctrl1_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x003C, sio2_portN_ctrl1_set)
{
    st32(c, hw::PORT_CTRL1 + arg(c, 0) * 8, arg(c, 1));
}
} // namespace fn_sio2man_0003C_sio2_portN_ctrl1_set

// ===== 00054_sio2_portN_ctrl1_get (was 00054_sio2_portN_ctrl1_get.cpp) =====
// sio2man 0x0054 sio2_portN_ctrl1_get(port): port control word 1 of one of the 4 ports.
#include "sio2man.h"
namespace fn_sio2man_00054_sio2_portN_ctrl1_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0054, sio2_portN_ctrl1_get)
{
    ret(c, ld32(c, hw::PORT_CTRL1 + arg(c, 0) * 8));
}
} // namespace fn_sio2man_00054_sio2_portN_ctrl1_get

// ===== 0006C_sio2_portN_ctrl2_set (was 0006C_sio2_portN_ctrl2_set.cpp) =====
// sio2man 0x006C sio2_portN_ctrl2_set(port, value): port control word 2 of one of the 4 ports.
#include "sio2man.h"
namespace fn_sio2man_0006C_sio2_portN_ctrl2_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x006C, sio2_portN_ctrl2_set)
{
    st32(c, hw::PORT_CTRL2 + arg(c, 0) * 8, arg(c, 1));
}
} // namespace fn_sio2man_0006C_sio2_portN_ctrl2_set

// ===== 00084_sio2_portN_ctrl2_get (was 00084_sio2_portN_ctrl2_get.cpp) =====
// sio2man 0x0084 sio2_portN_ctrl2_get(port): port control word 2 of one of the 4 ports.
#include "sio2man.h"
namespace fn_sio2man_00084_sio2_portN_ctrl2_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0084, sio2_portN_ctrl2_get)
{
    ret(c, ld32(c, hw::PORT_CTRL2 + arg(c, 0) * 8));
}
} // namespace fn_sio2man_00084_sio2_portN_ctrl2_get

// ===== 0009C_sio2_stat70_get (was 0009C_sio2_stat70_get.cpp) =====
// sio2man 0x009C sio2_stat70_get(): SIO2 status register 0x70.
#include "sio2man.h"
namespace fn_sio2man_0009C_sio2_stat70_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x009C, sio2_stat70_get)
{
    ret(c, ld32(c, hw::STAT70));
}
} // namespace fn_sio2man_0009C_sio2_stat70_get

// ===== 000B0_sio2_regN_set (was 000B0_sio2_regN_set.cpp) =====
// sio2man 0x00B0 sio2_regN_set(n, value): entry n of the 16-word transfer command list.
#include "sio2man.h"
namespace fn_sio2man_000B0_sio2_regN_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00B0, sio2_regN_set)
{
    st32(c, hw::REGN + arg(c, 0) * 4, arg(c, 1));
}
} // namespace fn_sio2man_000B0_sio2_regN_set

// ===== 000C8_sio2_regN_get (was 000C8_sio2_regN_get.cpp) =====
// sio2man 0x00C8 sio2_regN_get(n): entry n of the 16-word transfer command list.
#include "sio2man.h"
namespace fn_sio2man_000C8_sio2_regN_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00C8, sio2_regN_get)
{
    ret(c, ld32(c, hw::REGN + arg(c, 0) * 4));
}
} // namespace fn_sio2man_000C8_sio2_regN_get

// ===== 000E0_sio2_stat74_get (was 000E0_sio2_stat74_get.cpp) =====
// sio2man 0x00E0 sio2_stat74_get(): SIO2 status register 0x74.
#include "sio2man.h"
namespace fn_sio2man_000E0_sio2_stat74_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00E0, sio2_stat74_get)
{
    ret(c, ld32(c, hw::STAT74));
}
} // namespace fn_sio2man_000E0_sio2_stat74_get

// ===== 000F4_sio2_unkn78_set (was 000F4_sio2_unkn78_set.cpp) =====
// sio2man 0x00F4 sio2_unkn78_set(value): SIO2 register 0x78.
#include "sio2man.h"
namespace fn_sio2man_000F4_sio2_unkn78_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00F4, sio2_unkn78_set)
{
    st32(c, hw::UNKN78, arg(c, 0));
    ret(c, hw::UNKN78);
}
} // namespace fn_sio2man_000F4_sio2_unkn78_set

// ===== 00108_sio2_unkn78_get (was 00108_sio2_unkn78_get.cpp) =====
// sio2man 0x0108 sio2_unkn78_get(): SIO2 register 0x78.
#include "sio2man.h"
namespace fn_sio2man_00108_sio2_unkn78_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0108, sio2_unkn78_get)
{
    ret(c, ld32(c, hw::UNKN78));
}
} // namespace fn_sio2man_00108_sio2_unkn78_get

// ===== 0011C_sio2_unkn7c_set (was 0011C_sio2_unkn7c_set.cpp) =====
// sio2man 0x011C sio2_unkn7c_set(value): SIO2 register 0x7C.
#include "sio2man.h"
namespace fn_sio2man_0011C_sio2_unkn7c_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x011C, sio2_unkn7c_set)
{
    st32(c, hw::UNKN7C, arg(c, 0));
    ret(c, hw::UNKN7C);
}
} // namespace fn_sio2man_0011C_sio2_unkn7c_set

// ===== 00130_sio2_unkn7c_get (was 00130_sio2_unkn7c_get.cpp) =====
// sio2man 0x0130 sio2_unkn7c_get(): SIO2 register 0x7C.
#include "sio2man.h"
namespace fn_sio2man_00130_sio2_unkn7c_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0130, sio2_unkn7c_get)
{
    ret(c, ld32(c, hw::UNKN7C));
}
} // namespace fn_sio2man_00130_sio2_unkn7c_get

// ===== 00144_sio2_data_out (was 00144_sio2_data_out.cpp) =====
// sio2man 0x0144 sio2_data_out(byte): pushes one byte into the SIO2 send FIFO.
#include "sio2man.h"
namespace fn_sio2man_00144_sio2_data_out {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0144, sio2_data_out)
{
    st8(c, hw::DATA_OUT, arg(c, 0));
}
} // namespace fn_sio2man_00144_sio2_data_out

// ===== 00154_sio2_data_in (was 00154_sio2_data_in.cpp) =====
// sio2man 0x0154 sio2_data_in(): pops one byte from the SIO2 receive FIFO.
#include "sio2man.h"
namespace fn_sio2man_00154_sio2_data_in {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0154, sio2_data_in)
{
    ret(c, ld8(c, hw::DATA_IN));
}
} // namespace fn_sio2man_00154_sio2_data_in

// ===== 00164_sio2_stat_set (was 00164_sio2_stat_set.cpp) =====
// sio2man 0x0164 sio2_stat_set(value): SIO2 interrupt status (writing the read value back acknowledges it).
#include "sio2man.h"
namespace fn_sio2man_00164_sio2_stat_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0164, sio2_stat_set)
{
    st32(c, hw::STAT, arg(c, 0));
    ret(c, hw::STAT);
}
} // namespace fn_sio2man_00164_sio2_stat_set

// ===== 00178_sio2_stat_get (was 00178_sio2_stat_get.cpp) =====
// sio2man 0x0178 sio2_stat_get(): SIO2 interrupt status.
#include "sio2man.h"
namespace fn_sio2man_00178_sio2_stat_get {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0178, sio2_stat_get)
{
    ret(c, ld32(c, hw::STAT));
}
} // namespace fn_sio2man_00178_sio2_stat_get

// ===== 0018C_Sio2CtrlInit (was 0018C_Sio2CtrlInit.cpp) =====
// sio2man 0x018C Sio2CtrlInit(): the control register's start-up value, 0x3BC.
#include "sio2man.h"
namespace fn_sio2man_0018C_Sio2CtrlInit {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x018C, Sio2CtrlInit)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), 0x3BC);
}
} // namespace fn_sio2man_0018C_Sio2CtrlInit

// ===== 001AC_Sio2CtrlReset (was 001AC_Sio2CtrlReset.cpp) =====
// sio2man 0x01AC Sio2CtrlReset(): sets control bits 0xC (reset the FIFOs) before a transfer.
#include "sio2man.h"
namespace fn_sio2man_001AC_Sio2CtrlReset {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x01AC, Sio2CtrlReset)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), call(c, mod(c, fn::sio2_ctrl_get)) | 0xC);
}
} // namespace fn_sio2man_001AC_Sio2CtrlReset

// ===== 001D4_Sio2SendTransfer (was 001D4_Sio2SendTransfer.cpp) =====
// sio2man 0x01D4 Sio2SendTransfer(td): loads a sio2_transfer_data into the SIO2: the port control words, the
// 16-entry command list, the bytes to send (through the FIFO), and DMA for the big in/out blocks when given.
#include "sio2man.h"
namespace fn_sio2man_001D4_Sio2SendTransfer {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x01D4, Sio2SendTransfer)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x28);
    for (uint32_t port = 0; port < 4; ++port)
    {
        call(c, mod(c, fn::sio2_portN_ctrl1_set), port, ld32(c, t + td::port_ctrl1 + port * 4));
        call(c, mod(c, fn::sio2_portN_ctrl2_set), port, ld32(c, t + td::port_ctrl2 + port * 4));
    }
    for (uint32_t n = 0; n < 16; ++n)
        call(c, mod(c, fn::sio2_regN_set), n, ld32(c, t + td::regdata + n * 4));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::in_size)); ++i)
        call(c, mod(c, fn::sio2_data_out), ld8(c, ld32(c, t + td::in) + i));
    if (ld32(c, t + td::in_dma_addr) != 0)
    {
        call(c, mod(c, stub::sceSetSliceDMA), IOP_DMAC_SIO2in, ld32(c, t + td::in_dma_addr),
             ld32(c, t + td::in_dma_size), ld32(c, t + td::in_dma_count), 1); // 1: to the device
        call(c, mod(c, stub::sceStartDMA), IOP_DMAC_SIO2in);
    }
    if (ld32(c, t + td::out_dma_addr) != 0)
    {
        call(c, mod(c, stub::sceSetSliceDMA), IOP_DMAC_SIO2out, ld32(c, t + td::out_dma_addr),
             ld32(c, t + td::out_dma_size), ld32(c, t + td::out_dma_count), 0); // 0: from the device
        call(c, mod(c, stub::sceStartDMA), IOP_DMAC_SIO2out);
    }
    else
        ret(c, 0); // v0 still holds the (zero) out_dma address
}
} // namespace fn_sio2man_001D4_Sio2SendTransfer

// ===== 002FC_Sio2CtrlStart (was 002FC_Sio2CtrlStart.cpp) =====
// sio2man 0x02FC Sio2CtrlStart(): sets control bit 0 (start the transfer).
#include "sio2man.h"
namespace fn_sio2man_002FC_Sio2CtrlStart {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x02FC, Sio2CtrlStart)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), call(c, mod(c, fn::sio2_ctrl_get)) | 1);
}
} // namespace fn_sio2man_002FC_Sio2CtrlStart

// ===== 00324_Sio2RecvTransfer (was 00324_Sio2RecvTransfer.cpp) =====
// sio2man 0x0324 Sio2RecvTransfer(td): after the transfer, stores the three status words in td and reads the
// device's answer bytes out of the FIFO into td->out.
#include "sio2man.h"
namespace fn_sio2man_00324_Sio2RecvTransfer {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0324, Sio2RecvTransfer)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    st32(c, t + td::stat6c, call(c, mod(c, fn::sio2_stat6c_get)));
    st32(c, t + td::stat70, call(c, mod(c, fn::sio2_stat70_get)));
    st32(c, t + td::stat74, call(c, mod(c, fn::sio2_stat74_get)));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::out_size)); ++i)
    {
        const uint32_t b = call(c, mod(c, fn::sio2_data_in));
        st8(c, ld32(c, t + td::out) + i, b);
        ret(c, 0); // v0 ends as the loop test (false) once the loop has run, else stays stat74
    }
}
} // namespace fn_sio2man_00324_Sio2RecvTransfer

// ===== 0039C_Sio2BasicThread (was 0039C_Sio2BasicThread.cpp) =====
// sio2man 0x039C Sio2BasicThread(): the SIO2 thread. It waits for a driver to ask for the port (pad, memory card,
// multitap, remote, ...: a request bit in g_eventFlag), grants it (the bit above), then runs that driver's transfers
// one by one (EV_TRANSFER: send, start, wait for the interrupt, read back, EV_TRANSFER_DONE) until the driver sends
// EV_RESET, and goes back to waiting. EV_UNLOCK hands the transfer lock on. An unknown wake-up ends the thread.
#include "sio2man.h"
namespace fn_sio2man_0039C_Sio2BasicThread {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x039C, Sio2BasicThread)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C); // next to the bits word the callee is given
    const uint32_t semaInfo = f + 0x10; // iop_sema_info_t; +0x10 = current count
    const uint32_t bitsOut = f + 0x30;
    const uint32_t evf = mod(c, g_eventFlag);

    for (;;)
    {
        // wait for a request
        call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), 0x4155, 1, bitsOut); // 1 = WEF_OR
        const uint32_t bits = ld32(c, bitsOut);
        uint32_t answer;
        if (bits & EV_UNLOCK)
        {
            call(c, mod(c, stub::ReferSemaStatus), ld32(c, mod(c, g_sema)), semaInfo);
            if (ld32(c, semaInfo + 0x10) == 0)
                call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_UNLOCK);
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            goto transfers;
        }
        if (bits & EV_PAD_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_PAD_REQ);
            answer = EV_PAD_ACK;
        }
        else if (bits & EV_RM_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_RM_REQ);
            answer = EV_RM_ACK;
        }
        else if (bits & EV_UNK_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_UNK_REQ);
            answer = EV_UNK_ACK;
        }
        else if (bits & EV_MC_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MC_REQ);
            answer = EV_MC_ACK;
        }
        else if (bits & EV_MTAP_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MTAP_REQ);
            answer = EV_MTAP_ACK;
        }
        else
        {
            call(c, mod(c, stub::printf), mod(c, s_wakeupWhy), bits);
            return;
        }
        call(c, mod(c, stub::SetEventFlag), ld32(c, evf), answer);

    transfers:
        for (;;)
        {
            call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_TRANSFER | EV_RESET, 1, bitsOut);
            if (ld32(c, bitsOut) & EV_RESET)
            {
                call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_RESET);
                break; // back to waiting for a request
            }
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_TRANSFER);
            call(c, mod(c, fn::Sio2CtrlReset));
            call(c, mod(c, fn::Sio2SendTransfer), ld32(c, mod(c, g_transfer)));
            call(c, mod(c, fn::Sio2CtrlStart));
            call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_INTR, 0, 0);
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_INTR);
            call(c, mod(c, fn::Sio2RecvTransfer), ld32(c, mod(c, g_transfer)));
            call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_TRANSFER_DONE);
        }
    }
}
} // namespace fn_sio2man_0039C_Sio2BasicThread

// ===== 00584_Sio2IntrHandler (was 00584_Sio2IntrHandler.cpp) =====
// sio2man 0x0584 Sio2IntrHandler(data): the SIO2 interrupt. Acknowledges it (status written back) and wakes the
// thread (EV_INTR in the event flag at data + 4). Returns 1 (keep the interrupt enabled).
#include "sio2man.h"
namespace fn_sio2man_00584_Sio2IntrHandler {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0584, Sio2IntrHandler)
{
    const uint32_t data = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_stat_set), call(c, mod(c, fn::sio2_stat_get)));
    call(c, mod(c, stub::iSetEventFlag), ld32(c, data + 4), EV_INTR);
    ret(c, 1);
}
} // namespace fn_sio2man_00584_Sio2IntrHandler

// ===== 005C0_Sio2CreateEventFlag (was 005C0_Sio2CreateEventFlag.cpp) =====
// sio2man 0x05C0 Sio2CreateEventFlag(): CreateEventFlag with attr 2 (several waiters allowed), no bits set.
#include "sio2man.h"
namespace fn_sio2man_005C0_Sio2CreateEventFlag {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x05C0, Sio2CreateEventFlag)
{
    const uint32_t params = frame(c, 0x28) + 0x10; // iop_event_t: attr, option (left unset), bits
    saveRa(c, 0x20);
    st32(c, params + 0x0, 2);
    st32(c, params + 0x8, 0);
    call(c, mod(c, stub::CreateEventFlag), params);
}
} // namespace fn_sio2man_005C0_Sio2CreateEventFlag

// ===== 005EC_Sio2CreateThread (was 005EC_Sio2CreateThread.cpp) =====
// sio2man 0x05EC Sio2CreateThread(): creates the SIO2 thread (Sio2BasicThread, 2 KB stack, g_threadPriority).
#include "sio2man.h"
namespace fn_sio2man_005EC_Sio2CreateThread {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x05EC, Sio2CreateThread)
{
    const uint32_t params = frame(c, 0x30) + 0x10; // iop_thread_t: attr, option (left unset), thread, stack, priority
    saveRa(c, 0x28);
    st32(c, params + 0x0, 0x02000000);             // TH_C
    st32(c, params + 0x8, mod(c, fn::Sio2BasicThread));
    st32(c, params + 0xC, 0x800);
    st32(c, params + 0x10, ld32(c, mod(c, g_threadPriority)));
    call(c, mod(c, stub::CreateThread), params);
}
} // namespace fn_sio2man_005EC_Sio2CreateThread

// ===== 00634_start (was 00634_start.cpp) =====
// sio2man 0x0634 _start(argc, argv): module entry. Registers the sio2man library, reads "thpri=N" (thread
// priority 9..123, default 0x10) from the arguments, sets up the hardware, event flag, thread, interrupt, DMA
// channels and the transfer lock, and starts the thread. Returns 0 (stay resident) or 1 (failed / already loaded,
// or a bad priority, which it prints).
#include "sio2man.h"
namespace fn_sio2man_00634_start {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0634, start)
{
    const uint32_t argc = arg(c, 0), argv = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        return ret(c, 1);
    if (ld32(c, mod(c, g_loaded)) != 0)
        return ret(c, 1);
    st32(c, mod(c, g_loaded), 1);
    st32(c, mod(c, g_threadPriority), 0x10);
    for (int32_t i = 1; i < static_cast<int32_t>(argc); ++i)
    {
        const uint32_t argp = argv + i * 4;
        if (call(c, mod(c, stub::strncmp), mod(c, s_thpri), ld32(c, argp), 6) != 0)
            continue;
        int32_t priority = -1;
        const uint32_t number = ld32(c, argp) + 6;
        if (call(c, mod(c, stub::look_ctype_table), static_cast<int32_t>(lds8(c, number))) & 4) // a digit
            priority = static_cast<int32_t>(call(c, mod(c, stub::strtol), number, 0, 10));
        if (static_cast<uint32_t>(priority - 9) >= 0x73)
        {
            call(c, mod(c, stub::printf), mod(c, s_invalidPriority), priority);
            return ret(c, 1);
        }
        st32(c, mod(c, g_threadPriority), priority);
    }
    for (uint32_t hook = g_mtapChangeSlot; hook <= g_mtapUpdateSlots; hook += 4)
        st32(c, mod(c, hook), 0);
    call(c, mod(c, fn::Sio2CtrlInit));
    st32(c, mod(c, g_eventFlag), call(c, mod(c, fn::Sio2CreateEventFlag)));
    st32(c, mod(c, g_threadId), call(c, mod(c, fn::Sio2CreateThread)));
    const uint32_t state = f + 0x20;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::RegisterIntrHandler), IOP_IRQ_SIO2, 1, mod(c, fn::Sio2IntrHandler), mod(c, g_intrData));
    call(c, mod(c, stub::EnableIntr), IOP_IRQ_SIO2);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::sceSetDMAPriority), IOP_DMAC_SIO2in, 3);
    call(c, mod(c, stub::sceSetDMAPriority), IOP_DMAC_SIO2out, 3);
    call(c, mod(c, stub::sceEnableDMAChannel), IOP_DMAC_SIO2in);
    call(c, mod(c, stub::sceEnableDMAChannel), IOP_DMAC_SIO2out);
    const uint32_t sema = f + 0x10; // iop_sema_t: attr 0, option (left unset), initial 1, max 0x40
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_threadId)), 0);
    ret(c, 0);
}
} // namespace fn_sio2man_00634_start

// ===== 0081C_shutdown (was 0081C_shutdown.cpp) =====
// sio2man 0x081C shutdown (export 2, called when the IOP reboots): takes down the SIO2 interrupt and DMA channels.
#include "sio2man.h"
namespace fn_sio2man_0081C_shutdown {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x081C, shutdown)
{
    const uint32_t state = frame(c, 0x20) + 0x10;
    saveRa(c, 0x18);
    call(c, mod(c, stub::GetThreadId)); // result unused
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::DisableIntr), IOP_IRQ_SIO2, 0);
    call(c, mod(c, stub::ReleaseIntrHandler), IOP_IRQ_SIO2);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::sceDisableDMAChannel), IOP_DMAC_SIO2in);
    call(c, mod(c, stub::sceDisableDMAChannel), IOP_DMAC_SIO2out);
}
} // namespace fn_sio2man_0081C_shutdown

// ===== 00874_sio2_pad_transfer_init_locked (was 00874_sio2_pad_transfer_init_locked.cpp) =====
// sio2man 0x0874 sio2_pad_transfer_init (export 61, the locking one): takes the transfer lock, then asks the thread
// for the port for the controllers.
#include "sio2man.h"
namespace fn_sio2man_00874_sio2_pad_transfer_init_locked {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0874, sio2_pad_transfer_init_locked)
{
    frame(c, 0x18);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    call(c, mod(c, fn::sio2_pad_transfer_init));
}
} // namespace fn_sio2man_00874_sio2_pad_transfer_init_locked

// ===== 008A4_sio2_mc_transfer_init_locked (was 008A4_sio2_mc_transfer_init_locked.cpp) =====
// sio2man 0x08A4 sio2_mc_transfer_init (export 63, the locking one): takes the transfer lock, then asks the thread
// for the port for the memory cards.
#include "sio2man.h"
namespace fn_sio2man_008A4_sio2_mc_transfer_init_locked {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x08A4, sio2_mc_transfer_init_locked)
{
    frame(c, 0x18);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    call(c, mod(c, fn::sio2_mc_transfer_init));
}
} // namespace fn_sio2man_008A4_sio2_mc_transfer_init_locked

// ===== 008D4_sio2_transfer_reset_unlock (was 008D4_sio2_transfer_reset_unlock.cpp) =====
// sio2man 0x08D4 sio2_transfer_reset (export 62, the unlocking one): gives the port back, then releases the lock.
#include "sio2man.h"
namespace fn_sio2man_008D4_sio2_transfer_reset_unlock {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x08D4, sio2_transfer_reset_unlock)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_transfer_reset));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
}
} // namespace fn_sio2man_008D4_sio2_transfer_reset_unlock

// ===== 00904_sio2_pad_transfer_init (was 00904_sio2_pad_transfer_init.cpp) =====
// sio2man 0x0904 sio2_pad_transfer_init(): asks the SIO2 thread for the port for the controllers: sets EV_PAD_REQ and waits for the thread's answer, EV_PAD_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
namespace fn_sio2man_00904_sio2_pad_transfer_init {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0904, sio2_pad_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_PAD_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_PAD_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_PAD_ACK);
}
} // namespace fn_sio2man_00904_sio2_pad_transfer_init

// ===== 00954_sio2_mc_transfer_init (was 00954_sio2_mc_transfer_init.cpp) =====
// sio2man 0x0954 sio2_mc_transfer_init(): asks the SIO2 thread for the port for the memory cards: sets EV_MC_REQ and waits for the thread's answer, EV_MC_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
namespace fn_sio2man_00954_sio2_mc_transfer_init {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0954, sio2_mc_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_MC_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_MC_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MC_ACK);
}
} // namespace fn_sio2man_00954_sio2_mc_transfer_init

// ===== 009A4_sio2_mtap_transfer_init (was 009A4_sio2_mtap_transfer_init.cpp) =====
// sio2man 0x09A4 sio2_mtap_transfer_init(): asks the SIO2 thread for the port for the multitap: sets EV_MTAP_REQ and waits for the thread's answer, EV_MTAP_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
namespace fn_sio2man_009A4_sio2_mtap_transfer_init {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x09A4, sio2_mtap_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_MTAP_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_MTAP_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MTAP_ACK);
}
} // namespace fn_sio2man_009A4_sio2_mtap_transfer_init

// ===== 009F4_sio2_rm_transfer_init (was 009F4_sio2_rm_transfer_init.cpp) =====
// sio2man 0x09F4 sio2_rm_transfer_init(): asks the SIO2 thread for the port for the remote control: sets EV_RM_REQ and waits for the thread's answer, EV_RM_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
namespace fn_sio2man_009F4_sio2_rm_transfer_init {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x09F4, sio2_rm_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_RM_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_RM_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_RM_ACK);
}
} // namespace fn_sio2man_009F4_sio2_rm_transfer_init

// ===== 00A44_sio2_unk_transfer_init (was 00A44_sio2_unk_transfer_init.cpp) =====
// sio2man 0x0A44 sio2_unk_transfer_init(): asks the SIO2 thread for the port for a fifth kind of device: sets EV_UNK_REQ and waits for the thread's answer, EV_UNK_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
namespace fn_sio2man_00A44_sio2_unk_transfer_init {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0A44, sio2_unk_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_UNK_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_UNK_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_UNK_ACK);
}
} // namespace fn_sio2man_00A44_sio2_unk_transfer_init

// ===== 00A94_sio2_transfer (was 00A94_sio2_transfer.cpp) =====
// sio2man 0x0A94 sio2_transfer(td): has the SIO2 thread run one transfer (EV_TRANSFER) and waits until it has
// (EV_TRANSFER_DONE); the results are then in td. Returns 1.
#include "sio2man.h"
namespace fn_sio2man_00A94_sio2_transfer {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0A94, sio2_transfer)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    st32(c, mod(c, g_transfer), arg(c, 0));
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_TRANSFER);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_TRANSFER_DONE, 0, 0);
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_TRANSFER_DONE);
    ret(c, 1);
}
} // namespace fn_sio2man_00A94_sio2_transfer

// ===== 00AEC_sio2_transfer_reset (was 00AEC_sio2_transfer_reset.cpp) =====
// sio2man 0x0AEC sio2_transfer_reset(): gives the port back (EV_RESET); the thread goes back to waiting for a
// request.
#include "sio2man.h"
namespace fn_sio2man_00AEC_sio2_transfer_reset {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0AEC, sio2_transfer_reset)
{
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_eventFlag)), EV_RESET);
}
} // namespace fn_sio2man_00AEC_sio2_transfer_reset

// ===== 00B14_sio2_mtap_change_slot_set (was 00B14_sio2_mtap_change_slot_set.cpp) =====
// sio2man 0x0B14 sio2_mtap_change_slot_set(fn): installs the multitap hook behind sio2_mtap_change_slot (0 = none).
#include "sio2man.h"
namespace fn_sio2man_00B14_sio2_mtap_change_slot_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B14, sio2_mtap_change_slot_set)
{
    st32(c, mod(c, g_mtapChangeSlot), arg(c, 0));
}
} // namespace fn_sio2man_00B14_sio2_mtap_change_slot_set

// ===== 00B24_sio2_mtap_get_slot_max_set (was 00B24_sio2_mtap_get_slot_max_set.cpp) =====
// sio2man 0x0B24 sio2_mtap_get_slot_max_set(fn): installs the multitap hook behind sio2_mtap_get_slot_max (0 = none).
#include "sio2man.h"
namespace fn_sio2man_00B24_sio2_mtap_get_slot_max_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B24, sio2_mtap_get_slot_max_set)
{
    st32(c, mod(c, g_mtapGetSlotMax), arg(c, 0));
}
} // namespace fn_sio2man_00B24_sio2_mtap_get_slot_max_set

// ===== 00B34_sio2_mtap_get_slot_max2_set (was 00B34_sio2_mtap_get_slot_max2_set.cpp) =====
// sio2man 0x0B34 sio2_mtap_get_slot_max2_set(fn): installs the multitap hook behind sio2_mtap_get_slot_max2 (0 = none).
#include "sio2man.h"
namespace fn_sio2man_00B34_sio2_mtap_get_slot_max2_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B34, sio2_mtap_get_slot_max2_set)
{
    st32(c, mod(c, g_mtapGetSlotMax2), arg(c, 0));
}
} // namespace fn_sio2man_00B34_sio2_mtap_get_slot_max2_set

// ===== 00B44_sio2_mtap_update_slots_set (was 00B44_sio2_mtap_update_slots_set.cpp) =====
// sio2man 0x0B44 sio2_mtap_update_slots_set(fn): installs the multitap hook behind sio2_mtap_update_slots (0 = none).
#include "sio2man.h"
namespace fn_sio2man_00B44_sio2_mtap_update_slots_set {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B44, sio2_mtap_update_slots_set)
{
    st32(c, mod(c, g_mtapUpdateSlots), arg(c, 0));
}
} // namespace fn_sio2man_00B44_sio2_mtap_update_slots_set

// ===== 00B54_sio2_mtap_change_slot (was 00B54_sio2_mtap_change_slot.cpp) =====
// sio2man 0x0B54 sio2_mtap_change_slot(slots): selects multitap slots. slots holds 4 requested slots (one per port)
// followed by 4 results. With a multitap hook installed the hook does it. Without one only slot 0 (or -1, "don't
// care") can be chosen: each port's result is 1 for those and 0 otherwise. Returns 1 when every port succeeded.
#include "sio2man.h"
namespace fn_sio2man_00B54_sio2_mtap_change_slot {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0B54, sio2_mtap_change_slot)
{
    const uint32_t slots = arg(c, 0);
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapChangeSlot)))
    {
        call(c, hook, slots);
        return;
    }
    uint32_t allOk = 1;
    for (uint32_t port = 0; port < 4; ++port)
    {
        const uint32_t slot = ld32(c, slots + port * 4);
        if (slot + 1 < 2) // 0 or -1
            st32(c, slots + 0x10 + port * 4, 1);
        else
        {
            st32(c, slots + 0x10 + port * 4, 0);
            allOk = 0;
        }
    }
    ret(c, allOk);
}
} // namespace fn_sio2man_00B54_sio2_mtap_change_slot

// ===== 00BCC_sio2_mtap_get_slot_max (was 00BCC_sio2_mtap_get_slot_max.cpp) =====
// sio2man 0x0BCC sio2_mtap_get_slot_max(port): how many slots the port has; 1 without a multitap hook.
#include "sio2man.h"
namespace fn_sio2man_00BCC_sio2_mtap_get_slot_max {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0BCC, sio2_mtap_get_slot_max)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapGetSlotMax)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 1);
}
} // namespace fn_sio2man_00BCC_sio2_mtap_get_slot_max

// ===== 00C00_sio2_mtap_get_slot_max2 (was 00C00_sio2_mtap_get_slot_max2.cpp) =====
// sio2man 0x0C00 sio2_mtap_get_slot_max2(port): the same as sio2_mtap_get_slot_max through the second hook;
// 1 without one.
#include "sio2man.h"
namespace fn_sio2man_00C00_sio2_mtap_get_slot_max2 {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0C00, sio2_mtap_get_slot_max2)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapGetSlotMax2)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 1);
}
} // namespace fn_sio2man_00C00_sio2_mtap_get_slot_max2

// ===== 00C34_sio2_mtap_update_slots (was 00C34_sio2_mtap_update_slots.cpp) =====
// sio2man 0x0C34 sio2_mtap_update_slots(): runs the multitap update hook if there is one. Returns the hook's
// result, or 0 without one (v0 still holds the empty hook).
#include "sio2man.h"
namespace fn_sio2man_00C34_sio2_mtap_update_slots {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0C34, sio2_mtap_update_slots)
{
    frame(c, 0x18);
    if (const uint32_t hook = ld32(c, mod(c, g_mtapUpdateSlots)))
    {
        c.v0 = hook; // the original loads the hook into v0: a hook that sets no v0 returns its own address
        call(c, hook, arg(c, 0));
    }
    else
        ret(c, 0);
}
} // namespace fn_sio2man_00C34_sio2_mtap_update_slots

// ===== 00D78_ExportNop (was 00D78_ExportNop.cpp) =====
// sio2man 0x0D78 ExportNop(): the library's reserved entries 1 and 3; does nothing.
#include "sio2man.h"
namespace fn_sio2man_00D78_ExportNop {
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0D78, ExportNop)
{
}
} // namespace fn_sio2man_00D78_ExportNop
