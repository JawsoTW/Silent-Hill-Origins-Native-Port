// rwa 0x7D84 int RegisterBuiltinTypes(): TypesRegister(s_builtinTypes, 14) != 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TypesRegister = 0x7B08;

IOP_DECOMP(rwa, 0x7D84, RegisterBuiltinTypes)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, TypesRegister), mod(c, s_builtinTypes), 14) != 0);
}
