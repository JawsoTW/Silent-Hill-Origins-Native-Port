// rtfssiop 0x2CA0 (no symbol): returns at once. The first five entries of the module's "rtfsiop" export table
// point here (the usual start/stop/reserved slots of an IOP library).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2CA0, ExportNop)
{
}
