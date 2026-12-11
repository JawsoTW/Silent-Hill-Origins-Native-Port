// 0x321240 SleepThread: libkernel kernel call stub. Kernel call 0x32: SleepThread(): waits until WakeupThread.
// addiu v1, zero, 0x32; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"

PS2X_DECOMP(0x321240, SleepThread, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x321240u, 0x32);
}
