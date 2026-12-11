// The 0153 "SHOP" pak (sound_port.write_pak / PakView / pak_v2.pak_changed): the disc's SH.ARC with replaced members.
#pragma once
#include "disc.h"

namespace pt
{
struct PakSource : Source
{
    std::shared_ptr<Source> disc;
    std::shared_ptr<RFile> p;
    uint32_t disc_size = 0, prefix = 0, base = 0, blob = 0, size = 0;
    PakSource(std::shared_ptr<Source> d, const std::string &pak_path);
    Bytes read(uint64_t off, uint64_t n) override;
};
// sound_port.write_pak (geo_port.write_pak with content flags `content`); returns the archive size
uint64_t write_pak(const Game &base, const std::map<Bytes, Bytes> &replaced, const std::string &out_path, uint32_t content = 0);
// pak_v2.pak_changed, read at once: {bare name: bytes} of the pak's changed members
std::map<Bytes, Bytes> pak_changed(const Game &ps2, const std::string &pak_path);
} // namespace pt
