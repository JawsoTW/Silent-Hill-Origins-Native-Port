#include "pak.h"

namespace pt
{
static const Bytes PAK_MAGIC = "SHOP";

PakSource::PakSource(std::shared_ptr<Source> d, const std::string &pak_path) : disc(std::move(d))
{
    p = std::make_shared<RFile>(pak_path);
    Bytes h = p->read(0, 48);
    if (h.size() < 48 || h.substr(0, 4) != PAK_MAGIC)
        raise(Exc::Value, pak_path + " isn't a sound pak");
    disc_size = u32(h, 8);
    prefix = u32(h, 12);
    base = u32(h, 16);
    blob = u32(h, 20);
    size = u32(h, 24);
}

Bytes PakSource::read(uint64_t pos, uint64_t n)
{
    Bytes out;
    while (n > 0 && pos < size)
    {
        uint64_t o = pos, k;
        Bytes b;
        if (o < prefix)
        {
            k = std::min<uint64_t>(n, prefix - o);
            b = p->read(48 + o, k);
        }
        else if (o < disc_size)
        {
            k = std::min<uint64_t>(n, disc_size - o);
            b = disc->read(o, k);
        }
        else if (o < base)
        {
            k = std::min<uint64_t>(n, base - o);
            b = Bytes((size_t)k, '\0');
        }
        else
        {
            k = std::min<uint64_t>(n, size - o);
            b = p->read(48 + prefix + (o - base), k);
        }
        if (b.empty())
            break;
        out += b;
        pos += b.size();
        n -= b.size();
    }
    return out;
}

uint64_t write_pak(const Game &base, const std::map<Bytes, Bytes> &replaced, const std::string &out_path, uint32_t content)
{
    auto &entries = base.arc->entries;
    Bytes ht = base.arc->head_and_table();
    Bytes hdr = ht.substr(0, 20);
    uint32_t count = u32(hdr, 4);
    Bytes table = sl(ht, 20, 20 + 16 * (int64_t)count);
    uint64_t disc_size = base.arc_size;
    uint64_t pos, append_base;
    pos = append_base = (disc_size + 2047) & ~(uint64_t)2047;
    Bytes blob;
    for (size_t i = 0; i < entries.size(); i++)
    {
        auto it = replaced.find(bare_name(entries[i].name));
        if (it == replaced.end())
            continue;
        const Bytes &data = it->second;
        Bytes stored = zlib_compress(data, 9);
        uint64_t pad = (2048 - pos % 2048) % 2048;
        blob.append((size_t)pad, '\0');
        pos += pad;
        poke<uint32_t>(table, 16 * i + 4, (uint32_t)pos);
        poke<uint32_t>(table, 16 * i + 8, (uint32_t)stored.size());
        poke<uint32_t>(table, 16 * i + 12, (uint32_t)data.size());
        blob += stored;
        pos += stored.size();
    }
    Bytes prefix = hdr + table;
    Bytes head = PAK_MAGIC;
    uint32_t words[11] = {1, (uint32_t)disc_size, (uint32_t)prefix.size(), (uint32_t)append_base, (uint32_t)blob.size(),
                          (uint32_t)(append_base + blob.size()), (uint32_t)(append_base + blob.size()), content, 0, 0, 0};
    for (uint32_t w : words)
        put(head, w);
    write_file(out_path, head + prefix + blob);
    return append_base + blob.size();
}

std::map<Bytes, Bytes> pak_changed(const Game &ps2, const std::string &pak_path)
{
    auto src = std::make_shared<PakSource>(ps2.arc->f, pak_path);
    Arc a(src, src->size);
    std::map<Bytes, Bytes> out;
    auto &e0s = ps2.arc->entries;
    for (size_t i = 0; i < e0s.size() && i < a.entries.size(); i++)
    {
        auto &e0 = e0s[i], &e1 = a.entries[i];
        if (e0.off != e1.off || e0.size != e1.size || e0.extra != e1.extra)
            out[bare_name(e1.name)] = a.read(e1);
    }
    return out;
}
} // namespace pt
