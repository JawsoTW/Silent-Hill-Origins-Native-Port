#ifndef PS2_GUEST_CALLS_H
#define PS2_GUEST_CALLS_H

// sho patch 0102 (header firewall): the syscalls and library stubs the recompiled game code calls, declared on
// their own (ps2_syscalls.h and ps2_stubs.h pull in the whole runtime). They are declared again, the same way, in
// ps2_syscalls.h / ps2_stubs.h / Stubs/Unimplemented.h, which include this so the two can't drift apart.

#include <cstdint>
#include "ps2_call_list.h"

struct R5900Context;
class PS2Runtime;

namespace ps2_syscalls
{
#define PS2_DECLARE_GUEST_SYSCALL(name) void name(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    PS2_SYSCALL_LIST(PS2_DECLARE_GUEST_SYSCALL)
#undef PS2_DECLARE_GUEST_SYSCALL

    void iDeleteSema(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void EnableIntcHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void DisableIntcHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void EnableDmacHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void DisableDmacHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void TODO(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t encodedSyscallId);
}

namespace ps2_stubs
{
#define PS2_DECLARE_GUEST_STUB(name) void name(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    PS2_STUB_LIST(PS2_DECLARE_GUEST_STUB)
#undef PS2_DECLARE_GUEST_STUB

    void TODO(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
    void TODO_NAMED(const char *name, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
}

#endif // PS2_GUEST_CALLS_H
