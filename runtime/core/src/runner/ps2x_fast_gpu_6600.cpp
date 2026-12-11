// port 6600 (requested: "sho.exe should default to the discrete GPU"): on a laptop with two graphics chips, NVIDIA's and
// AMD's drivers start a program that exports these two numbers on the separate, fast card instead of the one built
// into the CPU. They have to be in sho.exe itself (not in a library it links), so this file sits with the runner's
// sources. The GPU line in PC SETTINGS / the launcher can still pick another chip: that goes through Windows' own
// per-app GPU setting (ps2x_gpu_list.cpp). PS2X_6600_OFF doesn't reach these (they're read before the game runs);
// to test without them, pick the chip on the GPU line.
#if defined(_WIN32)
extern "C"
{
    __declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif
