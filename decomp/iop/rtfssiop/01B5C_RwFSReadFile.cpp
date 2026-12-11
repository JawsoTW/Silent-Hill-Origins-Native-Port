// rtfssiop 0x1B5C RwFSReadFile(command): does one read for the read thread, under g_ioSema.
// Raw disc files (device 2): sceCdRead at the file's sector, retried until it succeeds. While retrying the EE is
// told what is wrong, once per change: 1 = no disc (then it waits for one), 2 = error 0x20, 3 = error 0x30 or any
// other error except 0x31 (which is retried quietly), 0 = reading again after an error.
// Other files: io_read, unless a non-async file was closed since the command was made.
// Returns SignalSema's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSEENotifyError = 0x1370;

IOP_DECOMP(rtfssiop, 0x1B5C, RwFSReadFile)
{
    const uint32_t cmd = arg(c, 0);
    frame(c, 0x20);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    const uint32_t f = ld32(c, cmd + readcmd::file);
    if (ld32(c, f + file::device) == 2)
    {
        uint32_t reported = 0; // last error sent to the EE (only its low byte is looked at)
        uint32_t error;
        do
        {
            if (call(c, mod(c, stub::sceCdDiskReady), 1) == 6) // SCECdNotReady
            {
                call(c, mod(c, RwFSEENotifyError), 1);
                call(c, mod(c, stub::sceCdDiskReady), 0);
                reported = 1;
            }
            const uint32_t file = ld32(c, cmd + readcmd::file);
            if (call(c, mod(c, stub::sceCdRead), ld32(c, file + file::position) + ld32(c, file + file::sector),
                     ld32(c, cmd + readcmd::sectors), ld32(c, cmd + readcmd::dest), mod(c, g_readMode)) == 0)
            {
                error = 1; // request refused: start again
                continue;
            }
            call(c, mod(c, stub::sceCdSync), 0);
            error = call(c, mod(c, stub::sceCdGetError));
            if (error == 0)
            {
                if ((reported & 0xFF) != 0)
                    call(c, mod(c, RwFSEENotifyError), 0);
            }
            else if (error == 0x20)
            {
                if ((reported & 0xFF) != 2)
                {
                    call(c, mod(c, RwFSEENotifyError), 2);
                    reported = 2;
                }
            }
            else if (error != 0x31)
            {
                if ((reported & 0xFF) != 3)
                {
                    call(c, mod(c, RwFSEENotifyError), 3);
                    reported = 3;
                }
            }
        } while (error != 0);
    }
    else if (ld32(c, f + file::async) != 0 || ld32(c, cmd + readcmd::closes) == ld32(c, f + file::closes))
    {
        call(c, mod(c, stub::io_read), ld32(c, f + file::fd), ld32(c, cmd + readcmd::dest),
             ld32(c, cmd + readcmd::sectors) << 11);
    }
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
