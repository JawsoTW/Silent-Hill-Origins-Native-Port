// rwa 0x9F3C int PlatformInit(memoryFunctions): fills RW's string function table with sysclib (and its own
// StrICmp/StrUpr; strncpy and strncmp left as they are, strlwr and sscanf none). Unless the caller brings its own
// memory functions (a0 != 0), the alloc/free/realloc/calloc hooks become the sysmem ones. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SysAllocEntry = 0x9F24, SysReallocEntry = 0x9F2C, SysCallocEntry = 0x9F34;
static constexpr uint32_t SysFree = 0xA0DC, StrICmp = 0x9E74, StrUpr = 0xA278;

IOP_DECOMP(rwa, 0x9F3C, PlatformInit)
{
    if (arg(c, 0) == 0)
    {
        st32(c, mod(c, g_allocHook), mod(c, SysAllocEntry));
        st32(c, mod(c, g_reallocHook), mod(c, SysReallocEntry));
        st32(c, mod(c, g_freeHook), mod(c, SysFree));
        st32(c, mod(c, g_callocHook), mod(c, SysCallocEntry));
    }
    const uint32_t t = mod(c, g_stringFns);
    st32(c, t + 0x38, 0); // strlwr
    st32(c, t + 0x40, 0); // sscanf
    st32(c, t + 0x00, mod(c, stub::sprintf));
    st32(c, t + 0x04, mod(c, stub::vsprintf));
    st32(c, t + 0x08, mod(c, stub::strcpy));
    st32(c, t + 0x10, mod(c, stub::strcat));
    st32(c, t + 0x14, mod(c, stub::strncat));
    st32(c, t + 0x18, mod(c, stub::strrchr));
    st32(c, t + 0x1C, mod(c, stub::strchr));
    st32(c, t + 0x20, mod(c, stub::strstr));
    st32(c, t + 0x24, mod(c, stub::strcmp));
    st32(c, t + 0x2C, mod(c, StrICmp));
    st32(c, t + 0x30, mod(c, stub::strlen));
    st32(c, t + 0x34, mod(c, StrUpr));
    st32(c, t + 0x3C, mod(c, stub::strtok));
    ret(c, 1);
}
