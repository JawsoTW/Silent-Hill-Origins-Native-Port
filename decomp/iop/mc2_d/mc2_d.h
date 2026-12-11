// mc2_d.irx (Sony memory card driver, "PsIImc2_d 3020"): runs the memory cards in ports 2 and 3 for the
// newer "mc2" interface. It registers a driver with sio2d (which tells it when a card turns up) and a "dep"
// with dbcman (through which the EE sends it requests: read/write/erase pages, get the card's spec, ...).
// Every card command is one or more SIO2 transfers (sio2man's sio2_transfer2): the command bytes go in
// g_cmdBuf (0x90 bytes per command), the card's answer comes back in g_reply; a card answers 0x55 when a
// command went through. Pages carry 3 ECC bytes per 128 bytes. Writes into the middle of an erase block are
// made safe with a backup block (copy the block there first, then rewrite it page by page).
// Module offsets: text 0, rodata 0x3420, data 0x34C0, sbss 0x3620, bss 0x3630-0x4D00. Symbols are stripped;
// the names are ours (command bytes after the standard PS2 memory card protocol).
#pragma once
#include "iop_decomp.h"

namespace mc2_d
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t Kprintf                 = 0x03214; // sysmem 14
        constexpr uint32_t memcmp                  = 0x03238; // sysclib 11
        constexpr uint32_t memcpy                  = 0x03240; // sysclib 12
        constexpr uint32_t memset                  = 0x03248; // sysclib 14
        constexpr uint32_t CreateThread            = 0x0326C; // thbase 4
        constexpr uint32_t DeleteThread            = 0x03274; // thbase 5
        constexpr uint32_t StartThread             = 0x0327C; // thbase 6
        constexpr uint32_t ExitThread              = 0x03284; // thbase 8
        constexpr uint32_t TerminateThread         = 0x0328C; // thbase 10
        constexpr uint32_t DelayThread             = 0x03294; // thbase 33
        constexpr uint32_t CreateSema              = 0x032B8; // thsemap 4
        constexpr uint32_t DeleteSema              = 0x032C0; // thsemap 5
        constexpr uint32_t SignalSema              = 0x032C8; // thsemap 6
        constexpr uint32_t WaitSema                = 0x032D0; // thsemap 8
        constexpr uint32_t WaitVblankEnd           = 0x032F4; // vblank 5
        constexpr uint32_t sio2_transfer2          = 0x03318; // sio2man 51
        constexpr uint32_t sio2_transfer_reset3    = 0x03320; // sio2man 62
        constexpr uint32_t sio2_mc2_transfer_init  = 0x03328; // sio2man 63
        constexpr uint32_t SecrSetMcCommandHandler = 0x0334C; // secrman 4
        constexpr uint32_t SecrSetMcDevIDHandler   = 0x03354; // secrman 5
        constexpr uint32_t sceCdReadClock          = 0x03378; // cdvdman 24
        constexpr uint32_t DbcRegisterDep          = 0x0339C; // dbcman 4 (dbcman 0x0158)
        constexpr uint32_t DbcUnregisterDep        = 0x033A4; // dbcman 5 (0x0188)
        constexpr uint32_t DbcConnect              = 0x033AC; // dbcman 6 (0x01BC)
        constexpr uint32_t DbcDisconnect           = 0x033B4; // dbcman 7 (0x0280)
        constexpr uint32_t DbcSignalData           = 0x033BC; // dbcman 8 (0x031C)
        constexpr uint32_t DbcSignalData2          = 0x033C4; // dbcman 9 (0x0428)
        constexpr uint32_t Sio2dRegisterDriver     = 0x033E8; // sio2d 6 (sio2d 0x03AC)
        constexpr uint32_t Sio2dUnregisterDriver   = 0x033F0; // sio2d 7 (0x06C8)
        constexpr uint32_t Sio2dGetDevInfo         = 0x033F8; // sio2d 9 (0x0070): 0 type, 1 port, 2 slot
        constexpr uint32_t Sio2dDevReset           = 0x03400; // sio2d 10 (0x014C)
        constexpr uint32_t Sio2dSecrAuthCard       = 0x03408; // sio2d 12 (0x10F8)
    }

    // The module's own functions that others call.
    namespace fn
    {
        constexpr uint32_t Mc2Init            = 0x00140;
        constexpr uint32_t Mc2Shutdown        = 0x00210;
        constexpr uint32_t Mc2CardCheck       = 0x00344;
        constexpr uint32_t Mc2CardThread      = 0x0043C;
        constexpr uint32_t Mc2GetFlag         = 0x00568;
        constexpr uint32_t Mc2SetFlag         = 0x0058C;
        constexpr uint32_t Mc2TransferInit    = 0x005B0;
        constexpr uint32_t Mc2SecrHandlersOff = 0x00648;
        constexpr uint32_t Mc2Probe           = 0x00670;
        constexpr uint32_t Mc2ProbeOnce       = 0x006D0;
        constexpr uint32_t BuildCmd           = 0x00794;
        constexpr uint32_t SetCmdCount        = 0x00854;
        constexpr uint32_t Transfer           = 0x0087C;
        constexpr uint32_t AuthReset          = 0x008F8;
        constexpr uint32_t SetAuthReset       = 0x0094C;
        constexpr uint32_t CardProbe          = 0x0098C;
        constexpr uint32_t SetCardProbe       = 0x009E0;
        constexpr uint32_t CardReady          = 0x00A20;
        constexpr uint32_t SetCardReady       = 0x00A74;
        constexpr uint32_t EraseBlock         = 0x00AB8;
        constexpr uint32_t EraseBlockOnce     = 0x00B28;
        constexpr uint32_t SetEraseAddr       = 0x00C18;
        constexpr uint32_t ReadPage           = 0x00CAC;
        constexpr uint32_t ReadPageOnce       = 0x00D3C;
        constexpr uint32_t SetReadAddr        = 0x00F24;
        constexpr uint32_t ReadData           = 0x00FB8;
        constexpr uint32_t WritePage          = 0x00FFC;
        constexpr uint32_t WritePageOnce      = 0x0108C;
        constexpr uint32_t SetWriteAddr       = 0x011F4;
        constexpr uint32_t WriteData          = 0x01288;
        constexpr uint32_t Cmd24              = 0x01330;
        constexpr uint32_t SetCmd24           = 0x01384;
        constexpr uint32_t GetSpec            = 0x013C8;
        constexpr uint32_t GetSpecOnce        = 0x01438;
        constexpr uint32_t SetGetSpec         = 0x01500;
        constexpr uint32_t SetTerminator      = 0x01540;
        constexpr uint32_t SetSetTerminator   = 0x01594;
        constexpr uint32_t Cmd25              = 0x015D8;
        constexpr uint32_t SetCmd25           = 0x0162C;
        constexpr uint32_t GetTerminator      = 0x0166C;
        constexpr uint32_t GetTerminatorOnce  = 0x016CC;
        constexpr uint32_t SetGetTerminator   = 0x01738;
        constexpr uint32_t SetRwEnd           = 0x01778;
        constexpr uint32_t SetEraseCmd        = 0x017B4;
        constexpr uint32_t CmdBF              = 0x017F4;
        constexpr uint32_t SetCmdBF           = 0x01848;
        constexpr uint32_t Checksum           = 0x0188C;
        constexpr uint32_t SecrCommandHandler = 0x018B8;
        constexpr uint32_t SecrDevIdHandler   = 0x018F0;
        constexpr uint32_t DevInit            = 0x01900;
        constexpr uint32_t DevExit            = 0x01978;
        constexpr uint32_t DevGet             = 0x019C8;
        constexpr uint32_t DevReset           = 0x01A24;
        constexpr uint32_t DriverProbe        = 0x01A70;
        constexpr uint32_t DriverAttach       = 0x01B14;
        constexpr uint32_t DepRegister        = 0x01BF0;
        constexpr uint32_t DepUnregister      = 0x01CF8;
        constexpr uint32_t DepConnect         = 0x01D40;
        constexpr uint32_t DepDisconnect      = 0x01DC8;
        constexpr uint32_t DepReply           = 0x01DFC;
        constexpr uint32_t DepSend            = 0x01E3C;
        constexpr uint32_t DepOpNop1          = 0x01E5C;
        constexpr uint32_t DepOpNop2          = 0x01E64;
        constexpr uint32_t DepOpNop3          = 0x01E6C;
        constexpr uint32_t DepOpTrue          = 0x01E74;
        constexpr uint32_t DepOpRequest       = 0x01E7C;
        constexpr uint32_t DepOpRequest2      = 0x01F14;
        constexpr uint32_t Mc2Request         = 0x01F94;
        constexpr uint32_t EccMake            = 0x02B1C;
        constexpr uint32_t EccCheck           = 0x02BB8;
        constexpr uint32_t BackupCheck        = 0x02D50;
        constexpr uint32_t BackupRestore      = 0x02EAC;
        constexpr uint32_t BackupRecover      = 0x02F54;
        constexpr uint32_t CopyBlock          = 0x02FB8;
        constexpr uint32_t FindPort           = 0x031B0;
    }

    // Data and globals.
    constexpr uint32_t s_badPortNum   = 0x03438; // "mc2man: Invalid port num (%d)\n"
    constexpr uint32_t s_badPortNo    = 0x03458; // "mc2man: Invald Port No.[%d]\n"
    constexpr uint32_t g_requestCases = 0x03480; // Mc2Request's jump table (13 cases)
    constexpr uint32_t g_driver       = 0x034E0; // the sio2d driver: +8 name "mc2man", +0xC probe, +0x10 attach
    constexpr uint32_t g_signalFlip   = 0x03510; // alternates 0/1 on every DbcSignalData
    constexpr uint32_t g_eccTable     = 0x03514; // 256 bytes: column parity of a byte (bit 7: odd bit count)
    constexpr uint32_t g_sema         = 0x03620; // guards the cards (requests, the card threads)

    // Two cards (ports 2 and 3), 0x18 bytes each.
    constexpr uint32_t g_cards = 0x03630;
    namespace card
    {
        constexpr uint32_t type = 0x00, port = 0x04, slot = 0x08, thread = 0x0C, check = 0x14, size = 0x18;
    }
    constexpr uint32_t g_flags = 0x03660; // per card: 1 = new card (requests other than 4/13 answer 2)

    // sio2man transfer (sio2_transfer_data, 0x94 bytes)
    constexpr uint32_t g_td = 0x03670;
    namespace td
    {
        constexpr uint32_t stat6c = 0x00, ctrl1 = 0x04, ctrl2 = 0x14, regdata = 0x28, inDma = 0x7C, outDma = 0x88;
        // a dma part: +0 address, +4 size (words), +8 count
    }
    constexpr uint32_t g_ctrl1   = 0x03704; // port control words copied into the transfer
    constexpr uint32_t g_ctrl2   = 0x03708;
    constexpr uint32_t g_cmdBuf  = 0x03710; // command bytes, 0x90 per command of a transfer
    constexpr uint32_t g_reply   = 0x03D40; // the card's answer, 0x90 per command
    constexpr uint32_t kCmdSize  = 0x90;

    // Cards as sio2d reports them (0x18 bytes each, indexed port - 2).
    constexpr uint32_t g_devs = 0x04370;
    namespace dev
    {
        constexpr uint32_t device = 0x00, type = 0x04, port = 0x08, slot = 0x0C, attached = 0x10, thread = 0x14,
                           size = 0x18;
    }
    constexpr uint32_t g_deps     = 0x043A0; // dbcman deps (0xC each, port - 2): {2, 0, ops}
    constexpr uint32_t g_links    = 0x043B8; // dbcman connect records (0x18 each, port - 2): {port, 0, byte 0}
    constexpr uint32_t g_depIds   = 0x043E8; // [2] dbcman ids of the deps (-1 when none)
    constexpr uint32_t g_depOps   = 0x043F0; // the dep's 16 functions
    constexpr uint32_t g_request  = 0x04430; // the EE request being run (see req::)
    constexpr uint32_t g_answer   = 0x04438; // 0x80-byte answer to the EE: +0 sequence, +4 dep id, +8 status, +0xC data
    constexpr uint32_t g_status   = 0x04440; //   (its status word)
    constexpr uint32_t g_page     = 0x044B8; // a page plus its ECC
    constexpr uint32_t g_verify   = 0x048D8; // a page read back to compare
    constexpr uint32_t g_eccSize  = 0x04CF8; // ECC bytes per page (3 per 128 bytes, when the request uses ECC)
    constexpr uint32_t g_pageSize = 0x04CFC; // page bytes plus the ECC bytes

    // An EE request (in the dbcman socket's buffer).
    namespace req
    {
        constexpr uint32_t page = 0x00, count = 0x04, pageSize = 0x08, blockSize = 0x0C, cardSize = 0x10,
                           backupBlock = 0x14, backupBlock2 = 0x18, from = 0x1C, to = 0x20, ecc = 0x24, data = 0x28;
    }

    // signed division as the compiler emits it: break 7 on a zero divisor, break 6 on INT_MIN / -1
    inline int32_t sdiv(Ctx &c, int32_t a, int32_t b)
    {
        if (b == 0)
            return brk(c, 7), 0;
        if (b == -1 && a == INT32_MIN)
            return brk(c, 6), 0;
        return a / b;
    }
    inline int32_t smod(Ctx &c, int32_t a, int32_t b)
    {
        if (b == 0)
            return brk(c, 7), 0;
        if (b == -1 && a == INT32_MIN)
            return brk(c, 6), 0;
        return a % b;
    }
}
