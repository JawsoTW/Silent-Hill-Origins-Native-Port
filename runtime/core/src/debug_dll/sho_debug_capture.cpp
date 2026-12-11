// sho_debug_capture.cpp (sho-origins-native port 6401): the F9 capture's file. sho.exe records the graphics input
// while a capture runs (ps2_vif1_interpreter.cpp, only with this DLL loaded) and hands the finished buffer here:
// logs\sho_capture_NN.bin and its [capture] line, as before (old 0047 / port 1002, port 2166's errno on failure).
#include "sho_debug_internal.h"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>

namespace
{
    int captureWrite(const char *name, const void *data, size_t size, uint64_t vsync)
    {
        if (!name || !shodebug::g_host)
            return 0;
        const std::string path = std::string(shodebug::g_host->logsDir()) + name;
        errno = 0;
        if (std::FILE *f = std::fopen(path.c_str(), "wb"))
        {
            const bool ok = size == 0 || std::fwrite(data, 1, size, f) == size;
            if (std::fclose(f) == 0 && ok)
            {
                shodebug::log("[capture] wrote %s (%zu bytes) up to vsync %llu", name, size, static_cast<unsigned long long>(vsync));
                return 1;
            }
        }
        const int e = errno;
        shodebug::log("[capture] couldn't write %s (errno %d: %s, port 2166)", name, e, std::strerror(e));
        return 0;
    }
}

namespace shodebug
{
    void installCapture(Ps2xDebugTools &t) { t.captureWrite = captureWrite; }
}
