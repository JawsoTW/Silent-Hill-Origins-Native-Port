// port 4801: the movie decoder's last pictures, for librw (Kernel/Stubs/MPEG.cpp keeps them, ps2x_ui2d.cpp takes them)
#pragma once
#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

struct Ps2xMovieFrame4801
{
    std::shared_ptr<const std::vector<uint8_t>> rgba; // width * height RGBA, top row first (as decoded)
    int width = 0, height = 0;
    uint64_t serial = 0; // counts the pictures handed to the game
};
// the last pictures handed to the game (sceMpegGetPicture), newest first; returns how many (at most max, 3 kept)
int ps2xMovieFrames4801(Ps2xMovieFrame4801 *out, int max);
// steady clock in ns, the clock g_ps2xLastMovieNs is on
int64_t ps2xNowNs4801();
extern std::atomic<int64_t> g_ps2xLastMovieNs; // sho patch 0146: a movie picture was decoded (MPEG.cpp)
