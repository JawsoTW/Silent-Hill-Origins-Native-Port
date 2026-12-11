// sound_port.py (sho patches 0150 / 0152 / 0153): the PS2 bug fixes' and the PSP's sound, as changed SH.ARC files.
#pragma once
#include "disc.h"

namespace pt
{
struct TopChunk
{
    uint32_t cid, ver;
    Bytes body;
};
// sound_port.split_top / audio_audit.top_chunks
std::vector<TopChunk> split_top(const Bytes &d, Bytes *tail);
Bytes chunk_bytes(uint32_t cid, const Bytes &body, uint32_t ver);
Bytes resource_kind(const Bytes &body); // audio_audit.resource_kind ("" = None)
// audio_audit.scan_member's sound objects: (class, strings)
std::vector<std::pair<Bytes, std::vector<Bytes>>> audio_objects(const Bytes &data);

// sound_port.build: the changed members ({bare name: bytes}), empty when nothing changes. psp: null = the bug fixes
// from the PS2's own clips ("fixes"); else the PSP's sound ("psp").
std::map<Bytes, Bytes> sound_build(const Game &ps2, const Game *psp, const Log &log, bool teleport_standin = true);
} // namespace pt
