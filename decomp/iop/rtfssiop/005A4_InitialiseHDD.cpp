// rtfssiop 0x05A4 InitialiseHDD(mountPoint, partition, password): when the file system reads from the HDD
// (device type 3) and it isn't mounted yet, mounts "hdd0:<partition>,<password>" read-only at mountPoint.
// Returns 1, or 0 if the mount failed. Other device types just count as mounted.
// Quirk kept: the name string is not freed when the mount fails.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t malloc_ = 0x3EA4, free_ = 0x3EEC;

IOP_DECOMP(rtfssiop, 0x05A4, InitialiseHDD)
{
    const uint32_t mountPoint = arg(c, 0), partition = arg(c, 1), password = arg(c, 2);
    frame(c, 0x30);
    if (ld32(c, mod(c, g_hddMounted)) != 0)
    {
        ret(c, 1);
        return;
    }
    if (ld32(c, mod(c, g_deviceType)) == 3)
    {
        uint32_t length = call(c, mod(c, stub::strlen), mod(c, s_hdd0));
        length += call(c, mod(c, stub::strlen), partition);
        length += call(c, mod(c, stub::strlen), password);
        const uint32_t name = call(c, mod(c, malloc_), length + 1);
        call(c, mod(c, stub::strcpy), name, mod(c, s_hdd0));
        call(c, mod(c, stub::strcat), name, partition);
        call(c, mod(c, stub::strcat), name, mod(c, s_comma));
        call(c, mod(c, stub::strcat), name, password);
        if (static_cast<int32_t>(call(c, mod(c, stub::ioman_28), mountPoint, name, 2, 0, 0)) < 0)
        {
            st32(c, mod(c, g_hddMounted), 0);
            ret(c, 0);
            return;
        }
        call(c, mod(c, free_), name);
    }
    st32(c, mod(c, g_hddMounted), 1);
    ret(c, 1);
}
