// ps2x_dynlib.h (sho-origins-native port 6400): load a library by its full path, the one place that does it, so the
// game side never calls Windows (or dlopen) itself. Today only the optional debug tools use it
// (debug\sho_debug.dll / debug/libsho_debug.so, ps2x_debug_host.cpp).
#pragma once
#include <string>

namespace ps2x::platform
{
    // Windows: LoadLibraryExW with the full path and LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32
    // (the DLL's own folder and System32 only, never the DLL search path); others: dlopen(RTLD_NOW | RTLD_LOCAL).
    // nullptr when it can't be loaded (error, when given, says why).
    void *loadLibrary(const std::string &utf8Path, std::string *error = nullptr);
    void *librarySymbol(void *library, const char *name);
    // true when a file is there (checked before loading, so a missing DLL is no error)
    bool fileExists(const std::string &utf8Path);
}
