#include "ps2_runtime.h"
#include "runtime/ps2_memory.h"

extern const uint32_t g_gameFunctionTableBase = 0x00000000u;
extern const uint32_t g_gameFunctionTableEnd = 0x01000000u;
extern const uint32_t g_gameFunctionTableSlotCount = (g_gameFunctionTableEnd - g_gameFunctionTableBase) >> 2;
PS2Runtime::GameFunction g_gameFunctionTable[g_gameFunctionTableSlotCount] = {};