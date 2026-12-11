// cdvdstm 0x289C EeCddaStreamHandler(request, size, out): the EE CD-DA stream (devctl 0x4398): EeStreamHandler's
// commands on the same EE ring, with sectors of g_cddaSectorBytes (2352, or 2368 / 2448 for read mode
// datapattern 1 / 2, chosen by init) and EeCddaStreamIntr as the stream-1 callback. Differences:
//   start (1, and 4 with arg2 0) prefills ceil(arg2 sectors / bank) banks itself with sceCdReadCDDA + sceCdSync(3),
//     every one into the start of the buffer (bank 0), marking banks 0, 1, ... used; a failed read gives 0.
//     It doesn't call sceCdSC(-23).
//   init divides twice (once for the bank sectors, once for the bank bytes).
//   counts are in CD-DA sectors (unsigned division by g_cddaSectorBytes).
// v0 is left as the original leaves it on each path.
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_eeUsed) + bank); }
    void FreeAllBanks(Ctx &c, uint32_t i)
    {
        st32(c, i, 0);
        if (G(c, g_eeBankMax) != 0)
            do
            {
                st8(c, mod(c, g_eeUsed) + ld32(c, i), 0);
                st32(c, i, ld32(c, i) + 1);
            } while (ld32(c, i) < G(c, g_eeBankMax));
    }
    void CancelIntr(Ctx &c, uint32_t intrState)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeCddaStreamIntr), mod(c, g_eeClock));
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    void OverRunMessage(Ctx &c)
    {
        const uint32_t used = mod(c, g_eeUsed);
        const uint32_t u0 = ld8(c, used + 0), u1 = ld8(c, used + 1), u2 = ld8(c, used + 2), u3 = ld8(c, used + 3),
                       u4 = ld8(c, used + 4);
        call(c, mod(c, stub::Kprintf), mod(c, str_EeOverRun), u0, u1, u2, u3, u4, G(c, g_eeBankGp), G(c, g_eeBankCur));
    }
    // divu with the original's divide-by-zero break (the quotient is then all ones, as on the R3000)
    uint32_t Div(Ctx &c, uint32_t a, uint32_t b)
    {
        if (b == 0)
        {
            brk(c, 7);
            return 0xFFFFFFFFu;
        }
        return a / b;
    }
}

IOP_DECOMP(cdvdstm, 0x289C, EeCddaStreamHandler)
{
    const uint32_t request = arg(c, 0), out = arg(c, 2);
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x54);
    const uint32_t result = f + 0x20, intrState = f + 0x24, i = f + 0x28;
    uint32_t bytes = ld32(c, request + 4) * G(c, g_cddaSectorBytes);
    uint32_t dest = ld32(c, request + 8);
    uint32_t command = ld32(c, request + 0xC);
    const uint32_t arg1 = ld32(c, request + 0);
    bool started = false;
    const auto finish = [&](uint32_t value) {
        st32(c, result, value);
        StoreUnaligned(c, out, ld32(c, result));
    };
    const auto fail = [&]() { // sceCdSC(0), *out = 0
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
        finish(0);
    };

    if (G(c, g_eeStmStart) == 2 && command != 9 && command != 3)
    {
        finish(0);
        c.v0 = 3;
        return;
    }
    switch (command)
    {
    case 8:
        call(c, mod(c, stub::sceCdSC), 2, mod(c, g_eeLastError));
        if (call(c, mod(c, stub::sceCdNop)) == 0)
        {
            fail();
            return;
        }
        finish(1);
        c.v0 = 1;
        return;
    case 7:
        CancelIntr(c, intrState);
        call(c, mod(c, stub::sceCdSync), 0);
        finish(1);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        return;
    case 6:
    {
        const uint32_t cur = G(c, g_eeBankCur), gp = G(c, g_eeBankGp);
        uint32_t bank = cur;
        if (Used(c, cur) == 0)
        {
            bank = cur + 1;
            if (!(bank < G(c, g_eeBankMax)))
                bank = 0;
            if (Used(c, bank) == 0)
                bank = cur;
        }
        st32(c, i, 0);
        if (G(c, g_eeBankMax) != 0)
            while (Used(c, bank) != 0 && gp != bank)
            {
                ++bank;
                if (!(bank < G(c, g_eeBankMax)))
                    bank = 0;
                st32(c, i, ld32(c, i) + 1);
                if (!(ld32(c, i) < G(c, g_eeBankMax)))
                    break;
            }
        const uint32_t perBank = Div(c, G(c, g_eeBankBytes), G(c, g_cddaSectorBytes));
        const uint32_t count = ld32(c, i);
        st32(c, i, count * perBank);
        StoreUnaligned(c, out, ld32(c, i));
        c.v0 = count;
        return;
    }
    case 5:
    {
        call(c, mod(c, stub::sceCdstm1Cb), mod(c, fn_EeCddaStreamIntr));
        const uint32_t pattern = ld8(c, request + 0x12);
        S(c, g_cddaSectorBytes, pattern == 1 ? 0x940u : pattern == 2 ? 0x990u : 0x930u);
        const uint32_t sectors = Div(c, arg1, ld32(c, request + 4));
        const uint32_t sectors2 = Div(c, arg1, ld32(c, request + 4));
        const uint32_t bankBytes = sectors2 * G(c, g_cddaSectorBytes);
        S(c, g_eeBufSize, arg1);
        S(c, g_eeBankSectors, sectors);
        const uint32_t banks = ld32(c, request + 4);
        S(c, g_eeBankBytes, bankBytes);
        S(c, g_eeBuffer, dest);
        S(c, g_eeBankMax, banks);
        call(c, mod(c, stub::printf), mod(c, str_CddaBuffer), G(c, g_eeBankBytes), G(c, g_eeBankMax),
             G(c, g_eeBankBytes) * G(c, g_eeBankMax));
        finish(1);
        c.v0 = 1;
        return;
    }
    case 3:
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        S(c, g_eeStmStart, 0);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeCddaStreamIntr), mod(c, g_eeClock));
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        call(c, mod(c, stub::sceCdBreak));
        FreeAllBanks(c, i);
        S(c, g_eeBankOffs, 0);
        S(c, g_eeBankCur, 0);
        S(c, g_eeBankGp, 0);
        finish(1);
        call(c, mod(c, stub::sceCdSync), 0);
        S(c, g_eeLastError, 0);
        call(c, mod(c, stub::sceCdSC), 0xFFFFFFFEu, mod(c, g_eeLastError));
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        return;
    case 1:
        st8(c, mod(c, g_eeMode) + 2, ld8(c, request + 0x12));
        st8(c, mod(c, g_eeMode) + 0, ld8(c, request + 0x10));
        st8(c, mod(c, g_eeMode) + 1, ld8(c, request + 0x11));
        S(c, g_eeRetryError, 0);
        break;
    case 9:
        if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_eeLastError)) == 0)
        {
            finish(0);
            return;
        }
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        S(c, g_eeLsn, arg1);
        FreeAllBanks(c, i);
        S(c, g_eeStmStart, 2);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        finish(1);
        c.v0 = 1;
        return;
    case 4:
        started = true;
        CancelIntr(c, intrState);
        bytes = 0;
        command = 1;
        S(c, g_eeLsn, arg1);
        S(c, g_eeBankOffs, 0);
        S(c, g_eeBankCur, 0);
        S(c, g_eeBankGp, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        break;
    default:
        break;
    }

    if (command == 1)
    {
        CancelIntr(c, intrState);
        started = true;
        FreeAllBanks(c, i);
        S(c, g_eeLsn, arg1);
        S(c, g_eeBankOffs, 0);
        S(c, g_eeBankCur, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        // prefill the banks the request covers
        const uint32_t bankBytes = G(c, g_eeBankBytes);
        uint32_t rem;
        if (bankBytes == 0)
        {
            brk(c, 7);
            rem = bytes;
        }
        else
            rem = bytes % bankBytes;
        int32_t banks = static_cast<int32_t>(Div(c, bytes, bankBytes));
        if (rem != 0)
            ++banks;
        S(c, g_eeBankGp, 0);
        while (static_cast<int32_t>(G(c, g_eeBankGp)) < banks)
        {
            st32(c, result, call(c, mod(c, stub::sceCdReadCDDA), G(c, g_eeLsn), G(c, g_eeBankSectors),
                                 G(c, g_eeBuffer), mod(c, g_eeMode)));
            call(c, mod(c, stub::sceCdSync), 3);
            call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_eeLastError));
            if (G(c, g_eeLastError) != 0 || ld32(c, result) == 0)
            {
                fail();
                return;
            }
            S(c, g_eeLsn, G(c, g_eeLsn) + G(c, g_eeBankSectors));
            st8(c, mod(c, g_eeUsed) + G(c, g_eeBankGp), 1);
            S(c, g_eeBankGp, G(c, g_eeBankGp) + 1);
        }
        S(c, g_eeStmStart, 1);
        call(c, mod(c, stub::sceCdSC), 2, mod(c, g_eeLastError));
        if (call(c, mod(c, stub::sceCdNop)) == 0)
        {
            fail();
            return;
        }
    }

    // read: send banks to the EE
    st32(c, result, 0xFFFFFFFFu);
    uint32_t left = bytes;
    const uint32_t dma = mod(c, g_cddaDma);
    while (left != 0)
    {
        if (Used(c, G(c, g_eeBankCur)) == 0)
        {
            if (Verbose(c))
                OverRunMessage(c);
            call(c, mod(c, stub::CpuSuspendIntr), intrState);
            const uint32_t cur = G(c, g_eeBankCur);
            S(c, g_eeBankCur, G(c, g_eeBankCur) + 1);
            if (!(G(c, g_eeBankCur) < G(c, g_eeBankMax)))
                S(c, g_eeBankCur, 0);
            if (Used(c, G(c, g_eeBankCur)) == 0)
                S(c, g_eeBankCur, cur);
            st32(c, result, bytes - left);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
            break;
        }
        const uint32_t room = G(c, g_eeBankBytes) - G(c, g_eeBankOffs);
        const uint32_t piece = room < left ? room : left;
        const uint32_t product = G(c, g_eeBankCur) * G(c, g_eeBankBytes);
        st32(c, dma + 4, dest);
        st32(c, dma + 8, piece);
        st32(c, dma + 0xC, 0);
        st32(c, dma + 0, G(c, g_eeBuffer) + product + G(c, g_eeBankOffs));
        if (piece != 0)
        {
            uint32_t id;
            for (;;)
            {
                call(c, mod(c, stub::CpuSuspendIntr), intrState);
                id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
                if (id != 0)
                    break;
                call(c, mod(c, stub::DelayThread), 500);
            }
            S(c, g_eeBankOffs, G(c, g_eeBankOffs) + piece);
            while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0)
            {
            }
        }
        if (!(G(c, g_eeBankOffs) < G(c, g_eeBankBytes)))
        {
            call(c, mod(c, stub::CpuSuspendIntr), intrState);
            S(c, g_eeBankOffs, 0);
            st8(c, mod(c, g_eeUsed) + G(c, g_eeBankCur), 0);
            const uint32_t cur = G(c, g_eeBankCur);
            S(c, g_eeBankCur, G(c, g_eeBankCur) + 1);
            if (!(G(c, g_eeBankCur) < G(c, g_eeBankMax)))
                S(c, g_eeBankCur, 0);
            if (Used(c, G(c, g_eeBankCur)) == 0 || G(c, g_eeBankGp) == G(c, g_eeBankCur))
            {
                S(c, g_eeBankCur, cur);
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
                if (Verbose(c))
                    OverRunMessage(c);
                left -= piece;
                st32(c, result, bytes - left);
                break;
            }
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        }
        left -= piece;
        dest += piece;
    }
    if (ld32(c, result) == 0xFFFFFFFFu)
        st32(c, result, bytes);
    st32(c, result, Div(c, ld32(c, result), G(c, g_cddaSectorBytes)));
    if (started)
    {
        finish(1);
        c.v0 = 1;
        return;
    }
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_eeLastError)) != 2 && ld32(c, result) == 0 &&
        G(c, g_eeRetryError) == 0)
        S(c, g_eeRetryError, 0x111);
    c.v0 = G(c, g_eeRetryError);
    if (c.v0 != 0)
    {
        const uint32_t low = ld16(c, result);
        c.v0 = G(c, g_eeRetryError) << 16;
        S(c, g_eeRetryError, 0);
        st32(c, result, low);
        st32(c, result, low | c.v0);
    }
    StoreUnaligned(c, out, ld32(c, result));
}
