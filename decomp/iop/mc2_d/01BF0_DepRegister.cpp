// mc2_d 0x1BF0 DepRegister(): (port): fills the dep's function table (three that do nothing, one that says yes, and the two
// request entries), makes the port's dep {2, 0, table} and registers it with dbcman, keeping the id it gives.
// 1 when that worked (id >= 0).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1BF0, DepRegister)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), ops = mod(c, g_depOps);
    for (int32_t k = 15; k >= 0; --k)
        st32(c, ops + k * 4, 0);
    st32(c, ops + 0x00, mod(c, fn::DepOpNop1));
    st32(c, ops + 0x04, mod(c, fn::DepOpNop2));
    st32(c, ops + 0x08, mod(c, fn::DepOpNop3));
    st32(c, ops + 0x0C, mod(c, fn::DepOpTrue));
    st32(c, ops + 0x10, mod(c, fn::DepOpRequest));
    st32(c, ops + 0x14, mod(c, fn::DepOpRequest2));
    const uint32_t i = port - 2, dep = mod(c, g_deps) + i * 0xC;
    st32(c, dep + 0x8, ops);
    st32(c, dep + 0x0, 2);
    st32(c, dep + 0x4, 0);
    st32(c, mod(c, g_answer), 0);
    const uint32_t id = call(c, mod(c, stub::DbcRegisterDep), dep, port);
    st32(c, mod(c, g_depIds) + (i << 2), id);
    ret(c, ~id >> 31);
}
