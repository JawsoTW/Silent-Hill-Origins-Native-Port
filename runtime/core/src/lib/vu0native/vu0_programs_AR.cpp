// The game's VU0 programs, image AR, translated to C++ (sho patch 4839; generated, see tools/vu0/README.md).
#include "vu0_native_prog.h"

namespace vu0native
{
#include "vu0_program_AR.inc"

    const Program *programsAR(size_t &count)
    {
        count = sizeof(kPrograms_AR) / sizeof(kPrograms_AR[0]);
        return kPrograms_AR;
    }
}
