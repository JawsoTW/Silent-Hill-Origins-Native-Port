// The game's VU0 programs, image A, translated to C++ (sho patch 4839; generated, see tools/vu0/README.md).
#include "vu0_native_prog.h"

namespace vu0native
{
#include "vu0_program_A.inc"

    const Program *programsA(size_t &count)
    {
        count = sizeof(kPrograms_A) / sizeof(kPrograms_A[0]);
        return kPrograms_A;
    }
}
