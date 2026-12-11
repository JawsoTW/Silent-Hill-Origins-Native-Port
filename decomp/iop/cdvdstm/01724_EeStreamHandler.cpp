// cdvdstm 0x1724 EeStreamHandler(request, size, out): the EE stream (devctl 0x4396): IopStreamHandler's commands
// on the EE stream's own ring (g_ee*), arg2 counted in sectors, the data sent to EE memory by SIF DMA. *out gets
// the result (stored with swl/swr, so out may be unaligned):
//   8 resume (sceCdSC(2)), 7 pause, 6 sectors buffered, 5 init (registers EeStreamIntr as the stream-1 callback),
//   3 stop, 9 seek, 1 start / 4 seek and start: as the IOP stream (start doesn't reset g_eeBankGp; sceCdSC(-23)
//   gets the address of a local copy of arg1), each giving 1 (or 0 when it fails).
//   anything else (2) read: sends up to arg2 sectors out of the ring to request->buffer (a bank at a time, waiting
//   for each DMA; DelayThread(500) while SIF DMA is full). *out = the sectors sent | the retry error << 16.
// v0 is left as the original leaves it on each path.
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_eeUsed) + bank); }
    // free every bank, counting in the stack slot `i` as the original does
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
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeStreamIntr), mod(c, g_eeClock));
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
}

IOP_DECOMP(cdvdstm, 0x1724, EeStreamHandler)
{
    const uint32_t request = arg(c, 0), out = arg(c, 2);
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x54);
    const uint32_t result = f + 0x20, intrState = f + 0x24, i = f + 0x28, arg1 = f + 0x2C;
    uint32_t dest = ld32(c, request + 8);
    uint32_t bytes = ld32(c, request + 4) << 11;
    uint32_t command = ld32(c, request + 0xC);
    st32(c, arg1, ld32(c, request + 0));
    bool started = false;
    const auto finish = [&](uint32_t value) {
        st32(c, result, value);
        StoreUnaligned(c, out, ld32(c, result));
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
        if (call(c, mod(c, stub::sceCdNop)) != 0)
        {
            finish(1);
            c.v0 = 1;
            return;
        }
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
        finish(0);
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
        const uint32_t perBank = G(c, g_eeBankBytes) >> 11;
        st32(c, i, ld32(c, i) * perBank);
        StoreUnaligned(c, out, ld32(c, i));
        c.v0 = perBank;
        return;
    }
    case 5:
    {
        call(c, mod(c, stub::sceCdstm1Cb), mod(c, fn_EeStreamIntr));
        const uint32_t total = ld32(c, arg1), banks = bytes >> 11;
        uint32_t sectors;
        if (banks == 0)
        {
            brk(c, 7);
            sectors = 0xFFFFFFFFu;
        }
        else
            sectors = total / banks;
        S(c, g_eeBufSize, total);
        S(c, g_eeBankSectors, sectors);
        S(c, g_eeBankBytes, sectors << 11);
        S(c, g_eeBuffer, dest);
        S(c, g_eeBankMax, banks);
        call(c, mod(c, stub::printf), mod(c, str_EeBuffer), G(c, g_eeBankBytes), G(c, g_eeBankMax),
             G(c, g_eeBankBytes) * G(c, g_eeBankMax));
        finish(1);
        c.v0 = 1;
        return;
    }
    case 3:
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        S(c, g_eeStmStart, 0);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeStreamIntr), mod(c, g_eeClock));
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
        S(c, g_eeLsn, ld32(c, arg1));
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
        S(c, g_eeLsn, ld32(c, arg1));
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
        S(c, g_eeLsn, ld32(c, arg1));
        call(c, mod(c, stub::sceCdSC), 0xFFFFFFE9u, arg1);
        S(c, g_eeBankOffs, 0);
        S(c, g_eeBankCur, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, stub::CancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        S(c, g_eeStmStart, 1);
        call(c, mod(c, stub::sceCdSC), 2, mod(c, g_eeLastError));
        if (call(c, mod(c, stub::sceCdNop)) == 0)
        {
            call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
            finish(0);
            return;
        }
    }

    // read: send banks to the EE
    st32(c, result, 0xFFFFFFFFu);
    uint32_t left = bytes;
    const uint32_t dma = mod(c, g_eeDma);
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
    st32(c, result, static_cast<uint32_t>(static_cast<int32_t>(ld32(c, result)) / 2048));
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
