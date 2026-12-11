// padman 0x32BC ParseArgs(): reads "thpri=HIGH[,LOW]" from the module arguments (argv[1..]): each must be 9..0x7B (else a message
// and 0); LOW is raised to HIGH when below it (with a message). Keeps them in g_threadPrio[0..1]; 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x32BC, ParseArgs)
{
    frame(c, 0x30);
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    uint32_t argp = arg(c, 1) + 4;
    int32_t high = 0x14, low = 0x2E;
    for (int32_t i = 1; i < argc; ++i, argp += 4)
    {
        if (call(c, mod(c, stub::strncmp), mod(c, 0x08114), ld32(c, argp), 6) != 0) // "thpri="
            continue;
        uint32_t s = ld32(c, argp) + 6;
        auto isDigit = [&](uint32_t at)
        { return (call(c, mod(c, stub::look_ctype_table), static_cast<uint32_t>(static_cast<int32_t>(lds8(c, at)))) & 4) != 0; };
        if (isDigit(s))
        {
            high = static_cast<int32_t>(call(c, mod(c, stub::strtol), s, 0, 10));
            if (static_cast<uint32_t>(high - 9) >= 0x73)
            {
                call(c, mod(c, stub::printf), mod(c, 0x0811C), static_cast<uint32_t>(high)); // "PADMAN : invalid priority %d\n"
                return ret(c, 0);
            }
        }
        while (isDigit(s))
            ++s;
        if (lds8(c, s) == ',' && isDigit(s + 1))
        {
            low = static_cast<int32_t>(call(c, mod(c, stub::strtol), s + 1, 0, 10));
            if (static_cast<uint32_t>(low - 9) >= 0x73)
            {
                call(c, mod(c, stub::printf), mod(c, 0x0813C), static_cast<uint32_t>(low)); // " SDR driver error: invalid priority %d\n"
                return ret(c, 0);
            }
        }
        if (low < high)
        {
            call(c, mod(c, stub::printf), mod(c, 0x08164)); // "PADMAN : high prio thread must be higher than low prio thread\n"
            low = high;
        }
    }
    st32(c, mod(c, g_threadPrio), static_cast<uint32_t>(high));
    st32(c, mod(c, g_threadPrio) + 4, static_cast<uint32_t>(low));
    ret(c, 1);
}
