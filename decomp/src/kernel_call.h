#ifndef SHO_DECOMP_KERNEL_CALL_H
#define SHO_DECOMP_KERNEL_CALL_H

// sho patch 1700 (decomp cleanup thread): the EE kernel call stubs (Sony libkernel, 0x320F00-0x321790, and a few
// private copies further on). Every one is the same four instructions:
//
//     addiu v1, zero, NUMBER    ; the kernel call number (negative = the version for interrupt handlers)
//     syscall 0
//     jr    ra
//     nop
//
// kernelCall() does what PS2Recomp's code for them does: v1 = the number (sign-extended to 64 bits, as addiu does),
// pc = the instruction after the syscall (so a call that waits or switches threads goes on from there, in the
// recompiled copy, exactly as it would from the recompiled stub), then the runtime's kernel, then back to ra.
// The kernel call's own result (v0, and anything it writes) is the runtime's.

#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    inline void kernelCall(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t stubAddr, int32_t number)
    {
        setReg(ctx, 3, static_cast<uint32_t>(number)); // addiu v1, zero, number
        ctx->pc = stubAddr + 8u;                         // the jr ra after the syscall
        runtime->handleSyscall(rdram, ctx, 0u);          // syscall 0 (the number is in v1)
        retVoid(ctx);                                    // jr ra
    }
}

#endif // SHO_DECOMP_KERNEL_CALL_H
