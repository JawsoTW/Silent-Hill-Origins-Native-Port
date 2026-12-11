// cdvdstm 0x13E8 DevCtl(file, name, command, in, inSize, out, outSize): the device's devctl, one call at a time
// (semaphore). in is a request {u32 arg1, arg2; void *buffer; u32 command; sceCdRMode mode; u32 error}:
//   0x4393 *out = IopStreamHandler(arg1, arg2, buffer, command, &mode, &error) (commands 3, 5, 7, 8 first set bit 3
//          of cdvdman's event flag, waking a blocked sceCdStream0)
//   0x4394 *out = sceCdStream0(arg2, buffer, command (the mode), &error)
//   0x4396 EeStreamHandler(in, inSize, out)    0x4398 EeCddaStreamHandler(in, inSize, out)
// Returns 0, or -5 (EIO) for other commands or while the module is being unloaded.
#include "cdvdstm.h"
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
