// cdvdstm 0x0384 IopStreamHandler(arg1, arg2, buffer, command, mode, error): the IOP stream. The stream reads
// sectors into a ring of banks (g_iopBuffer, g_iopBankMax banks of g_iopBankSectors sectors); IopStreamIntr fills
// bank g_iopBankGp and marks it used, the read command copies out of bank g_iopBankCur. *error is set (0 first).
// While a seek is pending (g_iopStmStart 2) only commands 9 and 3 run; the rest return 0.
//   8 resume: sceCdSC(1), sceCdNop to restart the chain; 1 if it started, else sceCdSC(0) and 0.
//   7 pause: cancel the intr alarm, sceCdSC(0), sceCdSync, cancel the timeout alarm; 1.
//   6 how many sectors are buffered (counting used banks from the current one up to the one being filled).
//   5 init (arg1 = buffer bytes, arg2 = banks, buffer): registers IopStreamIntr as cdvdman's stream-0 callback and
//     sets the ring up; 1.
//   3 stop: as 7, then sceCdBreak, all banks free, sceCdSync, last error 0 and sceCdSC(-2); 1.
//   9 seek (arg1 = sector): unless the stream is stopped (sceCdSC(-1) 0: returns 0), frees all banks, sets the
//     sector and g_iopStmStart 2 (IopStreamIntr restarts there); 1.
//   1 start (arg1 = sector, mode = the read mode) and 4 (seek and start: as 1 with arg2 0, keeping the read mode):
//     free all banks, set the sector (also sceCdSC(-23, &arg1)), g_iopStmStart 1, sceCdSC(1) and start the chain
//     with sceCdNop (failing: sceCdSC(0), return 0). Then on as a read of arg2 bytes, returning 1.
//   anything else (2) read: copies up to arg2 bytes (2048-byte pieces) out of the ring into buffer, freeing banks as
//     they empty; stops early when the next bank isn't filled yet ("over run"). Returns the bytes copied, and in
//     *error the retry error (0x111 when nothing was copied while the stream isn't running).
// The original keeps arg1 in its caller's argument slot (sceCdSC(-23) gets that slot's address).
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_iopUsed) + bank); }
    void FreeAllBanks(Ctx &c)
    {
        for (uint32_t i = 0; i < G(c, g_iopBankMax); ++i)
            st8(c, mod(c, g_iopUsed) + i, 0);
    }
    // the stream callback's alarm is cancelled and cdvdman told the stream is off, with interrupts off
    void CancelIntr(Ctx &c, uint32_t intrState)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopStreamIntr), mod(c, g_iopClock));
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_iopLastError));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    void OverRunMessage(Ctx &c)
    {
        const uint32_t used = mod(c, g_iopUsed);
        const uint32_t u0 = ld8(c, used + 0), u1 = ld8(c, used + 1), u2 = ld8(c, used + 2), u3 = ld8(c, used + 3),
                       u4 = ld8(c, used + 4);
        call(c, mod(c, stub::Kprintf), mod(c, str_IopOverRun), u0, u1, u2, u3, u4, G(c, g_iopBankGp),
             G(c, g_iopBankCur));
    }
}

IOP_DECOMP(cdvdstm, 0x0384, IopStreamHandler)
{
    st32(c, c.sp + 0, arg(c, 0));
    uint32_t size = arg(c, 1), command = arg(c, 3);
    const uint32_t buffer = arg(c, 2), mode = arg(c, 4), error = arg(c, 5);
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x4C);
    const uint32_t intrState = f + 0x20, arg1 = c.sp + 0;
    bool started = false;
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_StreamCall), command);
    st32(c, error, 0);
    if (G(c, g_iopStmStart) == 2 && command != 9 && command != 3)
    {
        ret(c, 0);
        return;
    }
    switch (command)
    {
    case 8:
        call(c, mod(c, stub::sceCdSC), 1, mod(c, g_iopLastError));
        if (call(c, mod(c, stub::sceCdNop)) != 0)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_iopLastError));
        ret(c, 0);
        return;
    case 7:
        CancelIntr(c, intrState);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
        ret(c, 1);
        return;
    case 6:
    {
        const uint32_t cur = G(c, g_iopBankCur), gp = G(c, g_iopBankGp);
        uint32_t bank = cur;
        if (Used(c, cur) == 0)
        {
            bank = cur + 1;
            if (!(bank < G(c, g_iopBankMax)))
                bank = 0;
            if (Used(c, bank) == 0)
                bank = cur;
        }
        uint32_t n = 0;
        if (G(c, g_iopBankMax) != 0)
            while (Used(c, bank) != 0 && gp != bank)
            {
                ++bank;
                if (!(bank < G(c, g_iopBankMax)))
                    bank = 0;
                if (!(++n < G(c, g_iopBankMax)))
                    break;
            }
        ret(c, n * (G(c, g_iopBankBytes) >> 11));
        return;
    }
    case 5:
    {
        call(c, mod(c, stub::sceCdstm0Cb), mod(c, fn_IopStreamIntr));
        const uint32_t bytes = ld32(c, arg1);
        uint32_t sectors;
        if (size == 0)
        {
            brk(c, 7);
            sectors = 0xFFFFFFFFu;
        }
        else
            sectors = bytes / size;
        S(c, g_iopBufMax, bytes);
        S(c, g_iopBankSectors, sectors);
        S(c, g_iopBankBytes, G(c, g_iopBankSectors) << 11);
        S(c, g_iopBuffer, buffer);
        S(c, g_iopBankMax, size);
        call(c, mod(c, stub::Kprintf), mod(c, str_IopBuffer), G(c, g_iopBankBytes), G(c, g_iopBankMax),
             G(c, g_iopBuffer), G(c, g_iopBankBytes) * G(c, g_iopBankMax));
        ret(c, 1);
        return;
    }
    case 3:
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        S(c, g_iopStmStart, 0);
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopStreamIntr), mod(c, g_iopClock));
        call(c, mod(c, stub::sceCdSC), 0, mod(c, g_iopLastError));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        call(c, mod(c, stub::sceCdBreak));
        FreeAllBanks(c);
        S(c, g_iopBankOffs, 0);
        S(c, g_iopBankCur, 0);
        S(c, g_iopBankGp, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        S(c, g_iopLastError, 0);
        call(c, mod(c, stub::sceCdSC), 0xFFFFFFFEu, mod(c, g_iopLastError));
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
        ret(c, 1);
        return;
    case 1:
        st8(c, mod(c, g_iopMode) + 2, ld8(c, mode + 2));
        st8(c, mod(c, g_iopMode) + 0, ld8(c, mode + 0));
        st8(c, mod(c, g_iopMode) + 1, ld8(c, mode + 1));
        S(c, g_iopRetryError, 0);
        break;
    case 9:
        if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_iopLastError)) == 0)
        {
            ret(c, 0);
            return;
        }
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        S(c, g_iopLsn, ld32(c, arg1));
        FreeAllBanks(c);
        S(c, g_iopStmStart, 2);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        ret(c, 1);
        return;
    case 4:
        CancelIntr(c, intrState);
        started = true;
        size = 0;
        command = 1;
        S(c, g_iopLsn, ld32(c, arg1));
        S(c, g_iopBankOffs, 0);
        S(c, g_iopBankCur, 0);
        S(c, g_iopBankGp, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
        break;
    default:
        break;
    }

    if (command == 1)
    {
        started = true;
        CancelIntr(c, intrState);
        FreeAllBanks(c);
        S(c, g_iopLsn, ld32(c, arg1));
        call(c, mod(c, stub::sceCdSC), 0xFFFFFFE9u, arg1);
        S(c, g_iopBankOffs, 0);
        S(c, g_iopBankCur, 0);
        S(c, g_iopBankGp, 0);
        call(c, mod(c, stub::sceCdSync), 0);
        call(c, mod(c, fn_vCancelAlarm), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
        S(c, g_iopStmStart, 1);
        call(c, mod(c, stub::sceCdSC), 1, mod(c, g_iopLastError));
        if (call(c, mod(c, stub::sceCdNop)) == 0)
        {
            call(c, mod(c, stub::sceCdSC), 0, mod(c, g_iopLastError));
            ret(c, 0);
            return;
        }
    }

    // read: copy out of the ring
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    uint32_t copied = 0xFFFFFFFFu, done = 0, left = size, dest = buffer;
    while (done < size)
    {
        if (Used(c, G(c, g_iopBankCur)) == 0)
        {
            if (Verbose(c))
                OverRunMessage(c);
            const uint32_t cur = G(c, g_iopBankCur);
            S(c, g_iopBankCur, G(c, g_iopBankCur) + 1);
            if (!(G(c, g_iopBankCur) < G(c, g_iopBankMax)))
                S(c, g_iopBankCur, 0);
            if (Used(c, G(c, g_iopBankCur)) == 0)
                S(c, g_iopBankCur, cur);
            copied = done;
            break;
        }
        if (!(G(c, g_iopBankOffs) < G(c, g_iopBankBytes)))
        {
            S(c, g_iopBankOffs, 0);
            st8(c, mod(c, g_iopUsed) + G(c, g_iopBankCur), 0);
            const uint32_t cur = G(c, g_iopBankCur);
            S(c, g_iopBankCur, G(c, g_iopBankCur) + 1);
            if (!(G(c, g_iopBankCur) < G(c, g_iopBankMax)))
                S(c, g_iopBankCur, 0);
            if (Used(c, G(c, g_iopBankCur)) == 0 || G(c, g_iopBankGp) == G(c, g_iopBankCur))
            {
                S(c, g_iopBankCur, cur);
                copied = done;
                if (Verbose(c))
                    OverRunMessage(c);
                break;
            }
        }
        const uint32_t piece = left < 0x800 ? left : 0x800;
        const uint32_t src = G(c, g_iopBuffer) + G(c, g_iopBankCur) * G(c, g_iopBankBytes) + G(c, g_iopBankOffs);
        call(c, mod(c, fn_CopyMemory), dest, src, 0x800);
        done += piece;
        dest += piece;
        S(c, g_iopBankOffs, G(c, g_iopBankOffs) + piece);
        left -= piece;
    }
    if (copied == 0xFFFFFFFFu)
        copied = size;
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (started)
    {
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_iopLastError)) != 1 && copied == 0 &&
        G(c, g_iopRetryError) == 0)
        S(c, g_iopRetryError, 0x111);
    st32(c, error, G(c, g_iopRetryError) != 0 ? G(c, g_iopRetryError) : 0);
    S(c, g_iopRetryError, 0);
    ret(c, copied);
}
