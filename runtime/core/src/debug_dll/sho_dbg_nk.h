/* port 12800: Nuklear (github.com/Immediate-Mode-UI/Nuklear v4.13.4, public domain / MIT, one ANSI C header) as the
 * in-game debugger's window kit. The header is fetched at configure time (CMake, hash-checked) into the build folder;
 * only the debug tools DLL uses it, never sho.exe. These are the settings every debugger file sees. */
#ifndef SHO_DBG_NK_H
#define SHO_DBG_NK_H
#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#include "nuklear.h"
#endif
