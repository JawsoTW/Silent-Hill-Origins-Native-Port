// ps2x_dynlib.cpp (sho-origins-native port 6400): see ps2x_dynlib.h
#include "ps2x_dynlib.h"

#include <filesystem>
#include <system_error>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace ps2x::platform
{
    namespace
    {
        std::filesystem::path fromUtf8(const std::string &s)
        {
            return std::filesystem::path(std::u8string(s.begin(), s.end()));
        }
    }

    bool fileExists(const std::string &utf8Path)
    {
        std::error_code ec;
        return std::filesystem::is_regular_file(fromUtf8(utf8Path), ec);
    }

    void *loadLibrary(const std::string &utf8Path, std::string *error)
    {
#if defined(_WIN32)
        const std::filesystem::path p = std::filesystem::absolute(fromUtf8(utf8Path));
        HMODULE m = LoadLibraryExW(p.wstring().c_str(), nullptr,
                                   LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!m && error)
            *error = "Windows error " + std::to_string(static_cast<unsigned long>(GetLastError()));
        return reinterpret_cast<void *>(m);
#else
        void *m = dlopen(utf8Path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!m && error)
        {
            const char *e = dlerror();
            *error = e ? e : "dlopen failed";
        }
        return m;
#endif
    }

    void *librarySymbol(void *library, const char *name)
    {
        if (!library || !name)
            return nullptr;
#if defined(_WIN32)
        return reinterpret_cast<void *>(GetProcAddress(reinterpret_cast<HMODULE>(library), name));
#else
        return dlsym(library, name);
#endif
    }
}
