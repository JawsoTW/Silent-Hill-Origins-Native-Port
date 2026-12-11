// sho_debug_tools.cpp (sho-origins-native port 6400): the list of tools in the debug DLL. Each later port that moves
// a tool here adds its line.
#include "sho_debug_internal.h"

namespace shodebug
{
    void installTools(Ps2xDebugTools &t)
    {
        installCapture(t); // port 6401: F9 capture files
        installReplay(t);  // port 6402: replays (record / play the controller)
        installGod(t);     // port 6403: PS2X_GOD=1 test god mode
    }
}
