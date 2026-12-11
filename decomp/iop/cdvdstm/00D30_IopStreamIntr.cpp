// cdvdstm 0x0D30 IopStreamIntr(unused): the IOP stream's engine, run as cdvdman's stream-0 callback when a read
// finishes, and as its own alarm. Cancels both alarms, takes the read's error (0xFD when the disc isn't a CD/DVD
// the stream accepts), then:
//   an error 0x30 (read) or 1 (aborted) retries 3 times (counting down, each retry 16 sectors further from the
//     target), any other error once; the error is kept as g_iopRetryError (for a retry after a retry).
//   a retry reads the bank again (sceCdRE) from the target -/+ 16 * retries left, with the timeout alarm; when
//     sceCdRE fails, tries again in 0x708000 cycles.
//   otherwise (the bank read): marks it used and moves to the next bank; when that one is still used (or being read
//     out) the stream is full: undo, and look again in 0x48000 cycles. Else reads the next bank from g_iopLsn (a
//     pending seek, g_iopStmStart 2, empties the ring first) and moves g_iopLsn on.
// The alarm's time is 0x20F58000 cycles while starting or retrying, else sceCdSC(-17) ms. Returns 0 (the alarm
// isn't repeated).
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_iopUsed) + bank); }
    // try again later: the intr alarm in `cycles`; when it was set but the read chain can't start, the stream is off
    void Again(Ctx &c, uint32_t cycles, uint32_t err)
    {
        S(c, g_iopClock, cycles);
        if (call(c, mod(c, stub::iSetAlarm), mod(c, g_iopClock), mod(c, fn_IopStreamIntr), mod(c, g_iopClock)) != 0 &&
            call(c, mod(c, stub::sceCdNop)) == 0)
            call(c, mod(c, stub::sceCdSC), 0, err);
    }
    // read the bank being filled from `sector`; false when sceCdRE failed
    bool ReadBank(Ctx &c, uint32_t sector)
    {
        const uint32_t dest = G(c, g_iopBuffer) + G(c, g_iopBankGp) * G(c, g_iopBankBytes);
        if (call(c, mod(c, stub::sceCdRE), sector, G(c, g_iopBankSectors), dest, mod(c, g_iopMode)) == 0)
            return false;
        call(c, mod(c, stub::iSetAlarm), mod(c, g_iopClock), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
        return true;
    }
}

IOP_DECOMP(cdvdstm, 0x0D30, IopStreamIntr)
{
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34);
    const uint32_t err = f + 0x28;
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_IopIntr));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_IopReadTimeout), mod(c, g_iopClock));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_IopStreamIntr), mod(c, g_iopClock));
    call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, err);
    const uint32_t type = call(c, mod(c, stub::sceCdGetDiskType));
    if (ld32(c, err) == 0 && !StreamDisc(type))
        st32(c, err, 0xFD);
    st32(c, mod(c, g_iopClock) + 4, 0);
    if (G(c, g_iopStmStart) != 0)
        S(c, g_iopRetryCount, 0);
    if (G(c, g_iopStmStart) != 0 || ld32(c, err) != 0 || G(c, g_iopRetryCount) != 0)
    {
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_IopRetry), G(c, g_iopStmStart), ld32(c, err),
                 G(c, g_iopRetryCount));
        S(c, g_iopClock, 0x20F58000);
    }
    else
        S(c, g_iopClock, call(c, mod(c, stub::sceCdSC), 0xFFFFFFEFu, err) * 0x9000);

    uint32_t e = ld32(c, err);
    if (e != 0)
    {
        if (Verbose(c))
        {
            call(c, mod(c, stub::Kprintf), mod(c, str_IopError), e, G(c, g_iopRetryCount));
            e = ld32(c, err);
        }
        if (e == 0x30 || e == 1)
        {
            if (Verbose(c))
                call(c, mod(c, stub::Kprintf), mod(c, str_OnError), e);
            if (G(c, g_iopRetryCount) != 0)
                S(c, g_iopRetryError, ld32(c, err));
            S(c, g_iopRetryCount, 3);
        }
        else
        {
            S(c, g_iopRetryError, e);
            S(c, g_iopRetryCount, 1);
        }
    }

    if (G(c, g_iopRetryCount) != 0)
    {
        const uint32_t left = G(c, g_iopRetryCount) - 1;
        S(c, g_iopRetryCount, left);
        const uint32_t target = G(c, g_iopTarget), step = left << 4;
        const uint32_t sector = target < step ? target + step : target - step;
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_RetryStart), G(c, g_iopTarget), sector);
        if (!ReadBank(c, sector))
        {
            Again(c, 0x708000, err);
            S(c, g_iopRetryCount, G(c, g_iopRetryCount) + 1);
        }
        ret(c, 0);
        return;
    }

    if (G(c, g_iopStmStart) == 0)
    {
        st8(c, mod(c, g_iopUsed) + G(c, g_iopBankGp), 1);
        const uint32_t gp = G(c, g_iopBankGp);
        S(c, g_iopBankGp, G(c, g_iopBankGp) + 1);
        if (!(G(c, g_iopBankGp) < G(c, g_iopBankMax)))
            S(c, g_iopBankGp, 0);
        if (Used(c, G(c, g_iopBankGp)) != 0 || G(c, g_iopBankCur) == G(c, g_iopBankGp))
        {
            S(c, g_iopBankGp, gp);
            st8(c, mod(c, g_iopUsed) + G(c, g_iopBankGp), 0);
            if (Verbose(c))
            {
                const uint32_t used = mod(c, g_iopUsed);
                const uint32_t u0 = ld8(c, used + 0), u1 = ld8(c, used + 1), u2 = ld8(c, used + 2),
                               u3 = ld8(c, used + 3), u4 = ld8(c, used + 4);
                const uint32_t bankGp = G(c, g_iopBankGp), bankCur = G(c, g_iopBankCur);
                const uint32_t spindle = ld8(c, mod(c, g_iopMode) + 1);
                call(c, mod(c, stub::Kprintf), mod(c, str_IopFull), u0, u1, u2, u3, u4, bankGp, bankCur, spindle);
            }
            Again(c, 0x48000, err);
            ret(c, 0);
            return;
        }
    }
    if (G(c, g_iopStmStart) == 2)
    {
        S(c, g_iopBankOffs, 0);
        S(c, g_iopBankCur, 0);
        S(c, g_iopBankGp, 0);
        for (uint32_t i = 0; i < G(c, g_iopBankMax); ++i)
            st8(c, mod(c, g_iopUsed) + i, 0);
    }
    S(c, g_iopStmStart, 0);
    S(c, g_iopTarget, G(c, g_iopLsn));
    if (!ReadBank(c, G(c, g_iopLsn)))
    {
        Again(c, 0x708000, err);
        S(c, g_iopRetryCount, 1);
    }
    S(c, g_iopLsn, G(c, g_iopLsn) + G(c, g_iopBankSectors));
    ret(c, 0);
}
