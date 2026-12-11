// The game's VU0 programs, image B, translated to C++ (sho patch 4839; generated, see tools/vu0/README.md).
#include "vu0_native_prog.h"

namespace vu0native
{
#include "vu0_program_B.inc"

    const Program *programsB(size_t &count)
    {
        count = sizeof(kPrograms_B) / sizeof(kPrograms_B[0]);
        return kPrograms_B;
    }
}
