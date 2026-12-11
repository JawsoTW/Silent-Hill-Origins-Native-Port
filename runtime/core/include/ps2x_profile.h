// port 6629: the Tracy profiler's zones (github.com/wolfpld/tracy, BSD). Built in only with the CMake option
// PS2X_TRACY=ON (build_log.bat: set TRACY=1 first); otherwise every macro here is nothing and Tracy isn't compiled at
// all. With it, the game sends nothing until the Tracy viewer (tracy-profiler.exe, the same version: 0.13.1) connects
// over the network (on demand), so a Tracy build plays as fast as a normal one until then.
#pragma once
#if defined(PS2X_TRACY)
#include <stdio.h>  // port 6629c: Tracy's TracyScoped.hpp calls vsnprintf without including it (ps2_runtime.cpp includes this first)
#include <stdarg.h>
#include <tracy/Tracy.hpp>
#define PS2X_ZONE(name) ZoneScopedN(name)
#define PS2X_FRAME() FrameMark
#define PS2X_FRAME_NAMED(name) FrameMarkNamed(name)
#define PS2X_PLOT(name, value) TracyPlot(name, value)
#else
#define PS2X_ZONE(name) ((void)0)
#define PS2X_FRAME() ((void)0)
#define PS2X_FRAME_NAMED(name) ((void)0)
#define PS2X_PLOT(name, value) ((void)0)
#endif
