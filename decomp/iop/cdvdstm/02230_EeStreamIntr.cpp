// cdvdstm 0x2230 EeStreamIntr(unused): the EE stream's engine (cdvdman's stream-1 callback, and its own alarm):
// IopStreamIntr on the EE ring, except that the read's error is kept in g_eeLastError (sceCdSC(-1) fills it, and
// sceCdSC(-17) gets its address too), its messages differ (an error retried after a retry keeps the error only
// then), and a failed sceCdRE says so. Returns 0.
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_eeUsed) + bank); }
    void Again(Ctx &c, uint32_t cycles)
    {
        S(c, g_eeClock, cycles);
        if (call(c, mod(c, stub::iSetAlarm), mod(c, g_eeClock), mod(c, fn_EeStreamIntr), mod(c, g_eeClock)) != 0 &&
            call(c, mod(c, stub::sceCdNop)) == 0)
            call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
    }
    bool ReadBank(Ctx &c, uint32_t sector)
    {
        const uint32_t dest = G(c, g_eeBuffer) + G(c, g_eeBankGp) * G(c, g_eeBankBytes);
        if (call(c, mod(c, stub::sceCdRE), sector, G(c, g_eeBankSectors), dest, mod(c, g_eeMode)) == 0)
            return false;
        call(c, mod(c, stub::iSetAlarm), mod(c, g_eeClock), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        return true;
    }
}

IOP_DECOMP(cdvdstm, 0x2230, EeStreamIntr)
{
    frame(c, 0x30);
    saveRa(c, 0x2C);
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_EeIntr));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_EeStreamIntr), mod(c, g_eeClock));
    call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_eeLastError));
    const uint32_t type = call(c, mod(c, stub::sceCdGetDiskType));
    if (G(c, g_eeLastError) == 0 && !StreamDisc(type))
        S(c, g_eeLastError, 0xFD);
    st32(c, mod(c, g_eeClock) + 4, 0);
    if (G(c, g_eeStmStart) != 0)
        S(c, g_eeRetryCount, 0);
    if (G(c, g_eeStmStart) != 0 || G(c, g_eeLastError) != 0 || G(c, g_eeRetryCount) != 0)
        S(c, g_eeClock, 0x20F58000);
    else
        S(c, g_eeClock, call(c, mod(c, stub::sceCdSC), 0xFFFFFFEFu, mod(c, g_eeLastError)) * 0x9000);

    uint32_t e = G(c, g_eeLastError);
    if (e != 0)
    {
        if (Verbose(c))
        {
            call(c, mod(c, stub::Kprintf), mod(c, str_EeError), G(c, g_eeTarget), e, G(c, g_eeRetryCount));
            e = G(c, g_eeLastError);
        }
        if (e == 0x30 || e == 1)
        {
            const uint32_t count = G(c, g_eeRetryCount);
            if (count != 0)
            {
                if (Verbose(c))
                    call(c, mod(c, stub::Kprintf), mod(c, str_OnRetry), count, e);
                S(c, g_eeRetryError, G(c, g_eeLastError));
            }
            S(c, g_eeRetryCount, 3);
        }
        else
        {
            S(c, g_eeRetryError, e);
            S(c, g_eeRetryCount, 1);
        }
    }

    if (G(c, g_eeRetryCount) != 0)
    {
        const uint32_t left = G(c, g_eeRetryCount) - 1;
        const uint32_t target = G(c, g_eeTarget), step = left << 4;
        S(c, g_eeRetryCount, left);
        const uint32_t sector = target < step ? target + step : target - step;
        if (!ReadBank(c, sector))
        {
            if (Verbose(c))
                call(c, mod(c, stub::Kprintf), mod(c, str_ReadFail));
            Again(c, 0x708000);
            S(c, g_eeRetryCount, G(c, g_eeRetryCount) + 1);
        }
        ret(c, 0);
        return;
    }

    if (G(c, g_eeStmStart) == 0)
    {
        st8(c, mod(c, g_eeUsed) + G(c, g_eeBankGp), 1);
        const uint32_t gp = G(c, g_eeBankGp);
        S(c, g_eeBankGp, G(c, g_eeBankGp) + 1);
        if (!(G(c, g_eeBankGp) < G(c, g_eeBankMax)))
            S(c, g_eeBankGp, 0);
        if (Used(c, G(c, g_eeBankGp)) != 0 || G(c, g_eeBankCur) == G(c, g_eeBankGp))
        {
            S(c, g_eeBankGp, gp);
            st8(c, mod(c, g_eeUsed) + G(c, g_eeBankGp), 0);
            if (Verbose(c))
            {
                const uint32_t used = mod(c, g_eeUsed);
                const uint32_t u0 = ld8(c, used + 0), u1 = ld8(c, used + 1), u2 = ld8(c, used + 2),
                               u3 = ld8(c, used + 3), u4 = ld8(c, used + 4);
                const uint32_t bankGp = G(c, g_eeBankGp), bankCur = G(c, g_eeBankCur);
                const uint32_t spindle = ld8(c, mod(c, g_eeMode) + 1);
                call(c, mod(c, stub::Kprintf), mod(c, str_EeFull), u0, u1, u2, u3, u4, bankGp, bankCur, spindle);
            }
            Again(c, 0x48000);
            ret(c, 0);
            return;
        }
    }
    if (G(c, g_eeStmStart) == 2)
    {
        S(c, g_eeBankOffs, 0);
        S(c, g_eeBankCur, 0);
        S(c, g_eeBankGp, 0);
        for (uint32_t i = 0; i < G(c, g_eeBankMax); ++i)
            st8(c, mod(c, g_eeUsed) + i, 0);
    }
    S(c, g_eeStmStart, 0);
    S(c, g_eeTarget, G(c, g_eeLsn));
    if (!ReadBank(c, G(c, g_eeLsn)))
    {
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_ReadFail1));
        Again(c, 0x708000);
        S(c, g_eeRetryCount, 1);
    }
    S(c, g_eeLsn, G(c, g_eeLsn) + G(c, g_eeBankSectors));
    ret(c, 0);
}
