// movie_port.py: the PSP's three longer ending pictures (H.264) as the PS2's own movies (MPEG-2 in .PSS), made
// with FFmpeg's libraries built into psp_tool (PT_FFMPEG) instead of an ffmpeg.exe.
#pragma once
#include "disc.h"

namespace pt
{
const std::vector<std::string> &movie_names(); // STATGN.PSS ...
bool movies_available();                        // built with FFmpeg
Bytes psp_clip(const std::string &psp, const std::string &name); // the .PMF's MPEG program stream
Bytes mux_pss(const Bytes &es);                                 // an MPEG-2 elementary stream as the disc's .PSS
size_t es_pictures(const Bytes &es);
// H.264 program stream -> MPEG-2 elementary stream 512x448 (movie_port.encode_es's ffmpeg command)
Bytes encode_es(const Bytes &ps, bool wide);
void movies_make(const std::string &psp, const std::string &out_dir, const Log &log);
} // namespace pt
