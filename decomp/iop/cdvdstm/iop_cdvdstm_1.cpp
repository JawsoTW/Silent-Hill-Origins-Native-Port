// IOP module cdvdstm, part 1 of 1 (23 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_vCancelAlarm
//   00050_vSetEventFlag
//   000A0_vClearEventFlag
//   000F0_DummyEntry
//   00124_TermCall
//   00174_IopReadTimeout
//   001B8_Stream0Bytes
//   00358_sceCdStream0
//   00384_IopStreamHandler
//   00D30_IopStreamIntr
//   01374_DevInit
//   013B0_DevDeinit
//   013E8_DevCtl
//   01588_NullDev
//   015B0_NullDev64
//   015DC_CdvdstmStart
//   016D0_EeReadTimeout
//   01724_EeStreamHandler
//   02230_EeStreamIntr
//   0289C_EeCddaStreamHandler
//   03530_EeCddaStreamIntr
//   03C10_CopyMemory
//   0403C_ExportNop

// ===== 00000_vCancelAlarm (was 00000_vCancelAlarm.cpp) =====
// cdvdstm 0x0000 vCancelAlarm(handler, arg): CancelAlarm, or iCancelAlarm when called from an interrupt.
#include "cdvdstm.h"
namespace fn_cdvdstm_00000_vCancelAlarm {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0000, vCancelAlarm)
{
    const uint32_t handler = arg(c, 0), argument = arg(c, 1);
    frame(c, 0x20);
    saveRa(c, 0x18);
    if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        call(c, mod(c, stub::iCancelAlarm), handler, argument);
    else
        call(c, mod(c, stub::CancelAlarm), handler, argument);
}
} // namespace fn_cdvdstm_00000_vCancelAlarm

// ===== 00050_vSetEventFlag (was 00050_vSetEventFlag.cpp) =====
// cdvdstm 0x0050 vSetEventFlag(): sets bit 3 of cdvdman's interrupt event flag (from a thread or an interrupt).
#include "cdvdstm.h"
namespace fn_cdvdstm_00050_vSetEventFlag {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0050, vSetEventFlag)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    const bool intr = call(c, mod(c, stub::QueryIntrContext)) != 0;
    call(c, mod(c, intr ? stub::iSetEventFlag : stub::SetEventFlag), ld32(c, mod(c, g_cdIntrEvent)), 8);
}
} // namespace fn_cdvdstm_00050_vSetEventFlag

// ===== 000A0_vClearEventFlag (was 000A0_vClearEventFlag.cpp) =====
// cdvdstm 0x00A0 vClearEventFlag(): clears bit 3 of cdvdman's interrupt event flag (from a thread or an interrupt).
#include "cdvdstm.h"
namespace fn_cdvdstm_000A0_vClearEventFlag {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x00A0, vClearEventFlag)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    const bool intr = call(c, mod(c, stub::QueryIntrContext)) != 0;
    call(c, mod(c, intr ? stub::iClearEventFlag : stub::ClearEventFlag), ld32(c, mod(c, g_cdIntrEvent)), ~8u);
}
} // namespace fn_cdvdstm_000A0_vClearEventFlag

// ===== 000F0_DummyEntry (was 000F0_DummyEntry.cpp) =====
// cdvdstm 0x00F0 DummyEntry(): export 4 (and Sony's "dummy" slot): a debug message; returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_000F0_DummyEntry {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x00F0, DummyEntry)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    if (Verbose(c))
        call(c, mod(c, stub::printf), mod(c, str_DummyEntry));
    ret(c, 0);
}
} // namespace fn_cdvdstm_000F0_DummyEntry

// ===== 00124_TermCall (was 00124_TermCall.cpp) =====
// cdvdstm 0x0124 TermCall(): export 2, run when the IOP is reset: stops the EE stream (EeStreamHandler command 3,
// a request built on the stack with every other field 0) and cdvdman's own stream. Returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_00124_TermCall {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0124, TermCall)
{
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x48);
    const uint32_t request = f + 0x10, result = f + 0x28;
    st32(c, request + 0x0, 0);
    st32(c, request + 0x4, 0);
    st32(c, request + 0x8, 0);
    st32(c, request + 0xC, 3);  // command: stop
    st8(c, request + 0x12, 0); // read mode: datapattern
    st8(c, request + 0x11, 0); //   spindlctrl
    st8(c, request + 0x10, 0); //   trycount
    call(c, mod(c, fn_EeStreamHandler), request, 0x14, result);
    call(c, mod(c, stub::sceCdStStop));
    ret(c, 0);
}
} // namespace fn_cdvdstm_00124_TermCall

// ===== 00174_IopReadTimeout (was 00174_IopReadTimeout.cpp) =====
// cdvdstm 0x0174 IopReadTimeout(clock): the IOP stream's read timeout alarm: reports the time (clock->lo / 0x9000
// = milliseconds) and breaks off the read. Returns 1 when sceCdBreak failed (the alarm then runs again), else 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_00174_IopReadTimeout {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0174, IopReadTimeout)
{
    const uint32_t clock = arg(c, 0);
    frame(c, 0x18);
    saveRa(c, 0x10);
    const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(ld32(c, clock)) * 0x38E38E39u) >> 32);
    call(c, mod(c, stub::Kprintf), mod(c, str_IopTimeout), hi >> 13, hi); // (a2: what the division leaves there)
    ret(c, call(c, mod(c, stub::sceCdBreak)) == 0);
}
} // namespace fn_cdvdstm_00174_IopReadTimeout

// ===== 001B8_Stream0Bytes (was 001B8_Stream0Bytes.cpp) =====
// cdvdstm 0x01B8 Stream0Bytes(bytes, buffer, mode, error): sceCdStream0 in bytes: reads from the IOP stream into
// buffer. mode 0: whatever is there (IopStreamHandler command 2 once; error is set by it). Otherwise blocks until
// all bytes are read, waiting on bit 3 of cdvdman's event flag between tries, and leaves in *error the last error
// seen (0 if none). Returns the bytes read; 0 when the stream isn't running (sceCdSC(-1)).
#include "cdvdstm.h"
namespace fn_cdvdstm_001B8_Stream0Bytes {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x01B8, Stream0Bytes)
{
    const uint32_t bytes = arg(c, 0), buffer = arg(c, 1), mode = arg(c, 2), error = arg(c, 3);
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x4C);
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_Stream0Call), bytes, mode, buffer);
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, f + 0x18) == 0)
    {
        ret(c, 0);
        return;
    }
    if (mode == 0)
    {
        call(c, mod(c, fn_IopStreamHandler), 0, bytes, buffer, 2, mod(c, g_stream0Mode), error);
        return; // v0: the handler's result
    }
    call(c, mod(c, fn_vSetEventFlag));
    const uint32_t err = f + 0x20;
    uint32_t done = 0, lastError = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_cdIntrEvent)), 8, 0, f + 0x1C);
        const uint32_t want = bytes - done;
        const uint32_t got = call(c, mod(c, fn_IopStreamHandler), 0, want, buffer + done, 2, mod(c, g_stream0Mode), err);
        if (want != got)
            call(c, mod(c, fn_vClearEventFlag));
        const uint32_t e = ld32(c, err);
        done += got;
        if (e != 0)
            lastError = e;
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_Stream0Blk), done, bytes, e);
        if (done == bytes)
            break;
        if (ld32(c, err) != 0 && got == 0)
            break;
    }
    st32(c, error, lastError);
    ret(c, done);
}
} // namespace fn_cdvdstm_001B8_Stream0Bytes

// ===== 00358_sceCdStream0 (was 00358_sceCdStream0.cpp) =====
// cdvdstm 0x0358 sceCdStream0(sectors, buffer, mode, error): Stream0Bytes in 2048-byte sectors (the byte count
// returned is divided rounding toward 0).
#include "cdvdstm.h"
namespace fn_cdvdstm_00358_sceCdStream0 {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0358, sceCdStream0)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    const int32_t bytes = static_cast<int32_t>(
        call(c, mod(c, fn_Stream0Bytes), arg(c, 0) << 11, arg(c, 1), arg(c, 2), arg(c, 3)));
    ret(c, static_cast<uint32_t>(bytes / 2048));
}
} // namespace fn_cdvdstm_00358_sceCdStream0

// ===== 00384_IopStreamHandler (was 00384_IopStreamHandler.cpp) =====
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
namespace fn_cdvdstm_00384_IopStreamHandler {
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
} // namespace fn_cdvdstm_00384_IopStreamHandler

// ===== 00D30_IopStreamIntr (was 00D30_IopStreamIntr.cpp) =====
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
namespace fn_cdvdstm_00D30_IopStreamIntr {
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
} // namespace fn_cdvdstm_00D30_IopStreamIntr

// ===== 01374_DevInit (was 01374_DevInit.cpp) =====
// cdvdstm 0x1374 DevInit(device): the device's init: creates devctl's semaphore (attr 1, count 1 of 1). Returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_01374_DevInit {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x1374, DevInit)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t param = f + 0x10;
    st32(c, param + 0x0, 1);   // attr
    st32(c, param + 0x8, 1);   // initial
    st32(c, param + 0xC, 1);   // max
    st32(c, param + 0x4, 0);   // option
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), param));
    ret(c, 0);
}
} // namespace fn_cdvdstm_01374_DevInit

// ===== 013B0_DevDeinit (was 013B0_DevDeinit.cpp) =====
// cdvdstm 0x13B0 DevDeinit(device): the device's deinit: releases and deletes devctl's semaphore. Returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_013B0_DevDeinit {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x13B0, DevDeinit)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
} // namespace fn_cdvdstm_013B0_DevDeinit

// ===== 013E8_DevCtl (was 013E8_DevCtl.cpp) =====
// cdvdstm 0x13E8 DevCtl(file, name, command, in, inSize, out, outSize): the device's devctl, one call at a time
// (semaphore). in is a request {u32 arg1, arg2; void *buffer; u32 command; sceCdRMode mode; u32 error}:
//   0x4393 *out = IopStreamHandler(arg1, arg2, buffer, command, &mode, &error) (commands 3, 5, 7, 8 first set bit 3
//          of cdvdman's event flag, waking a blocked sceCdStream0)
//   0x4394 *out = sceCdStream0(arg2, buffer, command (the mode), &error)
//   0x4396 EeStreamHandler(in, inSize, out)    0x4398 EeCddaStreamHandler(in, inSize, out)
// Returns 0, or -5 (EIO) for other commands or while the module is being unloaded.
#include "cdvdstm.h"
namespace fn_cdvdstm_013E8_DevCtl {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x13E8, DevCtl)
{
    const uint32_t command = arg(c, 2), in = arg(c, 3), inSize = arg(c, 4), out = arg(c, 5);
    frame(c, 0x38);
    saveRa(c, 0x30);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    if (ld32(c, mod(c, g_inDelDrv)) != 0)
    {
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
        ret(c, static_cast<uint32_t>(-5));
        return;
    }
    uint32_t result = 0;
    switch (command)
    {
    case 0x4393:
    {
        const uint32_t cmd = ld32(c, in + 0xC);
        if (cmd - 7 < 2 || cmd == 5 || cmd == 3)
            call(c, mod(c, fn_vSetEventFlag));
        st32(c, out, call(c, mod(c, fn_IopStreamHandler), ld32(c, in + 0), ld32(c, in + 4), ld32(c, in + 8),
                          ld32(c, in + 0xC), in + 0x10, in + 0x14));
        break;
    }
    case 0x4394:
        st32(c, out, call(c, mod(c, fn_sceCdStream0), ld32(c, in + 4), ld32(c, in + 8), ld32(c, in + 0xC), in + 0x14));
        break;
    case 0x4396:
        call(c, mod(c, fn_EeStreamHandler), in, inSize, out);
        break;
    case 0x4398:
        call(c, mod(c, fn_EeCddaStreamHandler), in, inSize, out);
        break;
    default:
        call(c, mod(c, stub::printf), mod(c, str_UnsupportedDevctl), command);
        result = static_cast<uint32_t>(-5);
        break;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, result);
}
} // namespace fn_cdvdstm_013E8_DevCtl

// ===== 01588_NullDev (was 01588_NullDev.cpp) =====
// cdvdstm 0x1588 NullDev(): every device operation the module doesn't have: a message; returns -5 (EIO).
#include "cdvdstm.h"
namespace fn_cdvdstm_01588_NullDev {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x1588, NullDev)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::printf), mod(c, str_NullDev));
    ret(c, static_cast<uint32_t>(-5));
}
} // namespace fn_cdvdstm_01588_NullDev

// ===== 015B0_NullDev64 (was 015B0_NullDev64.cpp) =====
// cdvdstm 0x15B0 NullDev64(): the device's lseek64: a message; returns -5 (EIO) as a 64-bit value (v0 = -5,
// v1 = -1; the kit compares v0 only, and the Ctx has no v1, so the high word isn't written here).
#include "cdvdstm.h"
namespace fn_cdvdstm_015B0_NullDev64 {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x15B0, NullDev64)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::printf), mod(c, str_NullDev));
    ret(c, static_cast<uint32_t>(-5));
}
} // namespace fn_cdvdstm_015B0_NullDev64

// ===== 015DC_CdvdstmStart (was 015DC_CdvdstmStart.cpp) =====
// cdvdstm 0x15DC CdvdstmStart(argc, ...): the module's entry point (export 0).
//   argc >= 0 (load): registers the "cdvdstm" exports and the "cdrom_stm" device (removing an old one first), then
//      gets cdvdman's interrupt event flag (sceCdSC(-11)). Returns 2 (resident), or 1 when either registration
//      failed (a failed AddDrv also runs DevDeinit).
//   argc < 0 (unload): refused (2) while sceCdSC(-1) says a stream is running; otherwise removes the device and
//      releases the exports (returns 1, unloaded; or 2, and the unloading mark cleared, when that failed with
//      anything but -213 "library not found").
#include "cdvdstm.h"
namespace fn_cdvdstm_015DC_CdvdstmStart {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x15DC, CdvdstmStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C);
    if (argc >= 0)
    {
        if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, stub::DelDrv), mod(c, str_DevName));
        if (call(c, mod(c, stub::AddDrv), mod(c, g_device)) != 0)
        {
            call(c, mod(c, fn_DevDeinit), static_cast<uint32_t>(-11)); // (a0: left over, unused)
            ret(c, 1);
            return;
        }
        st32(c, mod(c, g_cdIntrEvent), call(c, mod(c, stub::sceCdSC), 0xFFFFFFF5u, f + 0x10));
        ret(c, 2);
        return;
    }
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, f + 0x10) != 0)
    {
        ret(c, 2);
        return;
    }
    st32(c, mod(c, g_inDelDrv), 1);
    call(c, mod(c, stub::DelDrv), mod(c, str_DevName));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x14);
    const uint32_t released = call(c, mod(c, stub::ReleaseLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x14));
    if (released == 0 || released == static_cast<uint32_t>(-213))
    {
        ret(c, 1);
        return;
    }
    st32(c, mod(c, g_inDelDrv), 0);
    ret(c, 2);
}
} // namespace fn_cdvdstm_015DC_CdvdstmStart

// ===== 016D0_EeReadTimeout (was 016D0_EeReadTimeout.cpp) =====
// cdvdstm 0x16D0 EeReadTimeout(clock): the EE stream's read timeout alarm: reports the time (clock->lo / 0x9000 =
// milliseconds), hands it to cdvdman (sceCdSC(-18)) and breaks off the read. Returns 1 when sceCdBreak failed.
#include "cdvdstm.h"
namespace fn_cdvdstm_016D0_EeReadTimeout {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x16D0, EeReadTimeout)
{
    const uint32_t clock = arg(c, 0);
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x18);
    const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(ld32(c, clock)) * 0x38E38E39u) >> 32);
    const uint32_t ms = hi >> 13;
    st32(c, f + 0x10, ms);
    call(c, mod(c, stub::Kprintf), mod(c, str_EeTimeout), ms, hi); // (a2: what the division leaves there)
    call(c, mod(c, stub::sceCdSC), 0xFFFFFFEEu, f + 0x10);
    ret(c, call(c, mod(c, stub::sceCdBreak)) == 0);
}
} // namespace fn_cdvdstm_016D0_EeReadTimeout

// ===== 01724_EeStreamHandler (was 01724_EeStreamHandler.cpp) =====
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
namespace fn_cdvdstm_01724_EeStreamHandler {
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
} // namespace fn_cdvdstm_01724_EeStreamHandler

// ===== 02230_EeStreamIntr (was 02230_EeStreamIntr.cpp) =====
// cdvdstm 0x2230 EeStreamIntr(unused): the EE stream's engine (cdvdman's stream-1 callback, and its own alarm):
// IopStreamIntr on the EE ring, except that the read's error is kept in g_eeLastError (sceCdSC(-1) fills it, and
// sceCdSC(-17) gets its address too), its messages differ (an error retried after a retry keeps the error only
// then), and a failed sceCdRE says so. Returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_02230_EeStreamIntr {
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
} // namespace fn_cdvdstm_02230_EeStreamIntr

// ===== 0289C_EeCddaStreamHandler (was 0289C_EeCddaStreamHandler.cpp) =====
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
namespace fn_cdvdstm_0289C_EeCddaStreamHandler {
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
} // namespace fn_cdvdstm_0289C_EeCddaStreamHandler

// ===== 03530_EeCddaStreamIntr (was 03530_EeCddaStreamIntr.cpp) =====
// cdvdstm 0x3530 EeCddaStreamIntr(unused): the EE CD-DA stream's engine (stream-1 callback and alarm):
// EeStreamIntr with sceCdReadCDDA, and its own retry rules:
//   the disc types accepted are 0x11, 0x13, 0x21 and 0xFD (others: error 0xFD).
//   no error clears g_cddaRetryCount; error 0x30 / 1 gives 4 tries, others 1 (the error kept as for the EE stream).
//   a retry reads again from g_cddaTarget; on the last one, after a 0x30 / 1 error, the target moves on to 29
//     sectors past g_eeLsn less a bank (when a bank is under 29 sectors; else g_eeLsn) and g_eeLsn a bank past that.
// Returns 0.
#include "cdvdstm.h"
namespace fn_cdvdstm_03530_EeCddaStreamIntr {
using namespace cdvdstm;

namespace
{
    uint32_t G(Ctx &c, uint32_t offset) { return ld32(c, mod(c, offset)); }
    void S(Ctx &c, uint32_t offset, uint32_t v) { st32(c, mod(c, offset), v); }
    uint32_t Used(Ctx &c, uint32_t bank) { return ld8(c, mod(c, g_eeUsed) + bank); }
    void Again(Ctx &c, uint32_t cycles)
    {
        S(c, g_eeClock, cycles);
        if (call(c, mod(c, stub::iSetAlarm), mod(c, g_eeClock), mod(c, fn_EeCddaStreamIntr), mod(c, g_eeClock)) != 0 &&
            call(c, mod(c, stub::sceCdNop)) == 0)
            call(c, mod(c, stub::sceCdSC), 0, mod(c, g_eeLastError));
    }
    bool ReadBank(Ctx &c, uint32_t sector)
    {
        const uint32_t dest = G(c, g_eeBuffer) + G(c, g_eeBankGp) * G(c, g_eeBankBytes);
        if (call(c, mod(c, stub::sceCdReadCDDA), sector, G(c, g_eeBankSectors), dest, mod(c, g_eeMode)) == 0)
            return false;
        call(c, mod(c, stub::iSetAlarm), mod(c, g_eeClock), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
        return true;
    }
    bool CddaDisc(uint32_t type) { return type == 0xFD || type == 0x21 || type == 0x13 || type == 0x11; }
}

IOP_DECOMP(cdvdstm, 0x3530, EeCddaStreamIntr)
{
    frame(c, 0x30);
    saveRa(c, 0x2C);
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_CddaIntr));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_EeReadTimeout), mod(c, g_eeClock));
    call(c, mod(c, stub::iCancelAlarm), mod(c, fn_EeCddaStreamIntr), mod(c, g_eeClock));
    call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, mod(c, g_eeLastError));
    const uint32_t type = call(c, mod(c, stub::sceCdGetDiskType));
    if (G(c, g_eeLastError) == 0 && !CddaDisc(type))
        S(c, g_eeLastError, 0xFD);
    st32(c, mod(c, g_eeClock) + 4, 0);
    if (G(c, g_eeStmStart) != 0)
        S(c, g_cddaRetryCount, 0);
    if (G(c, g_eeStmStart) != 0 || G(c, g_eeLastError) != 0 || G(c, g_cddaRetryCount) != 0)
        S(c, g_eeClock, 0x20F58000);
    else
        S(c, g_eeClock, call(c, mod(c, stub::sceCdSC), 0xFFFFFFEFu, mod(c, g_eeLastError)) * 0x9000);

    uint32_t e = G(c, g_eeLastError);
    if (e == 0)
        S(c, g_cddaRetryCount, 0);
    else
    {
        if (Verbose(c))
        {
            call(c, mod(c, stub::Kprintf), mod(c, str_EeError), G(c, g_cddaTarget), e, G(c, g_cddaRetryCount));
            e = G(c, g_eeLastError);
        }
        if (e == 0x30 || e == 1)
        {
            const uint32_t count = G(c, g_cddaRetryCount);
            if (count != 0)
            {
                if (Verbose(c))
                    call(c, mod(c, stub::Kprintf), mod(c, str_OnRetry), count, e);
                S(c, g_eeRetryError, G(c, g_eeLastError));
            }
            S(c, g_cddaRetryCount, 4);
        }
        else
        {
            S(c, g_eeRetryError, e);
            S(c, g_cddaRetryCount, 1);
        }
    }

    if (G(c, g_cddaRetryCount) != 0)
    {
        const uint32_t left = G(c, g_cddaRetryCount) - 1;
        S(c, g_cddaRetryCount, left);
        if (left == 0 && (G(c, g_eeLastError) == 0x30 || G(c, g_eeLastError) == 1))
        {
            const uint32_t target = G(c, g_eeBankSectors) < 0x1D
                                        ? G(c, g_eeLsn) + 0x1D - G(c, g_eeBankSectors)
                                        : G(c, g_eeLsn);
            S(c, g_cddaTarget, target);
            S(c, g_eeLsn, target + G(c, g_eeBankSectors));
        }
        if (!ReadBank(c, G(c, g_cddaTarget)))
        {
            if (Verbose(c))
                call(c, mod(c, stub::Kprintf), mod(c, str_ReadFail));
            Again(c, 0x708000);
            S(c, g_cddaRetryCount, G(c, g_cddaRetryCount) + 1);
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
    S(c, g_cddaTarget, G(c, g_eeLsn));
    if (!ReadBank(c, G(c, g_eeLsn)))
    {
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_ReadFail1));
        Again(c, 0x708000);
        S(c, g_cddaRetryCount, 1);
    }
    S(c, g_eeLsn, G(c, g_eeLsn) + G(c, g_eeBankSectors));
    ret(c, 0);
}
} // namespace fn_cdvdstm_03530_EeCddaStreamIntr

// ===== 03C10_CopyMemory (was 03C10_CopyMemory.cpp) =====
// cdvdstm 0x3C10 CopyMemory(dst, src, n): copies n bytes and returns n. Whole words first (as many single words as
// (n/4) % 12, then blocks of 12 words), picking aligned or unaligned loads and stores by the two pointers' alignment,
// then the last n & 3 bytes one at a time.
#include "cdvdstm.h"
namespace fn_cdvdstm_03C10_CopyMemory {
using namespace cdvdstm;

namespace
{
    // PS2RECOMP-QUIRK: an unaligned source word is read with lwl/lwr on one register. PS2Recomp's IOP core gives the
    // lwr the register as it was before the lwl (its load delay has no lwl->lwr forwarding), so only the bytes the
    // lwr supplies (src .. the end of its aligned word) are read; the upper bytes keep what the register held
    // before: the word that register loaded last time round (v0 in the single-word loop and the first block's v0,
    // v1 = 0, t0-t9 = whatever the caller left in them; the kit enters with them 0, which is what we use). The real
    // IOP forwards the lwl, so all four source bytes are copied.
    uint32_t LoadUnaligned(Ctx &c, uint32_t address, uint32_t old)
    {
        const uint32_t k = address & 3;
        const uint32_t word = ld32(c, address & ~3u);
        return (old & (0xFFFFFFFFu << (32 - 8 * k))) | (word >> (8 * k));
    }
}

IOP_DECOMP(cdvdstm, 0x3C10, CopyMemory)
{
    uint32_t dst = arg(c, 0), src = arg(c, 1);
    const uint32_t n = arg(c, 2);

    if (n >> 2)
    {
        const bool srcAligned = (src & 3) == 0, dstAligned = (dst & 3) == 0;
        uint32_t blocks = (n >> 2) / 12, singles = (n >> 2) % 12;
        // the registers the unaligned-source loops load into: v0 (also the single-word loop's), v1, t0-t9
        uint32_t regs[12] = {c.v0};

        auto load = [&](uint32_t address, uint32_t &reg) {
            reg = srcAligned ? ld32(c, address) : LoadUnaligned(c, address, reg);
            return reg;
        };
        auto store = [&](uint32_t address, uint32_t v) {
            if (dstAligned)
                st32(c, address, v);
            else
                StoreUnaligned(c, address, v);
        };

        for (; singles; --singles, src += 4, dst += 4)
            store(dst, load(src, regs[0]));
        for (; blocks; --blocks, src += 0x30, dst += 0x30)
        {
            for (uint32_t i = 0; i < 12; ++i)
                load(src + 4 * i, regs[i]);
            for (uint32_t i = 0; i < 12; ++i)
                store(dst + 4 * i, regs[i]);
        }
    }
    for (uint32_t left = n & 3; left; --left)
        st8(c, dst++, ld8(c, src++));
    ret(c, n);
}
} // namespace fn_cdvdstm_03C10_CopyMemory

// ===== 0403C_ExportNop (was 0403C_ExportNop.cpp) =====
// cdvdstm 0x403C ExportNop(): exports 1 and 3 (jr ra): does nothing, v0 untouched.
#include "cdvdstm.h"
namespace fn_cdvdstm_0403C_ExportNop {
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x403C, ExportNop)
{
}
} // namespace fn_cdvdstm_0403C_ExportNop
