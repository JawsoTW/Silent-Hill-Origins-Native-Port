#include "disc.h"

#include <algorithm>
#include <fstream>

namespace pt
{
fs::path P(const std::string &u)
{
#if defined(_WIN32)
    return fs::u8path(u);
#else
    return fs::path(u);
#endif
}
std::string S(const fs::path &p)
{
#if defined(_WIN32)
    return p.u8string();
#else
    return p.string();
#endif
}
bool is_file(const std::string &p)
{
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(P(p), ec);
}
bool is_dir(const std::string &p)
{
    std::error_code ec;
    return !p.empty() && fs::is_directory(P(p), ec);
}
Bytes read_file(const std::string &p)
{
    std::ifstream f(P(p), std::ios::binary);
    if (!f)
        raise(Exc::OS, "can't open " + p);
    return Bytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}
void write_file(const std::string &p, const Bytes &d)
{
    std::string tmp = p + ".part";
    {
        std::ofstream f(P(tmp), std::ios::binary | std::ios::trunc);
        if (!f)
            raise(Exc::OS, "can't write " + tmp);
        f.write(d.data(), (std::streamsize)d.size());
        if (!f)
            raise(Exc::OS, "can't write " + tmp);
    }
    std::error_code ec;
    fs::rename(P(tmp), P(p), ec);
    if (ec)
        raise(Exc::OS, "can't replace " + p + ": " + ec.message());
}

static FILE *open_rb(const std::string &path)
{
#if defined(_WIN32)
    return _wfopen(P(path).wstring().c_str(), L"rb");
#else
    return fopen(path.c_str(), "rb");
#endif
}
static int seek64(FILE *f, uint64_t o)
{
#if defined(_WIN32)
    return _fseeki64(f, (long long)o, SEEK_SET);
#else
    return fseeko(f, (off_t)o, SEEK_SET);
#endif
}

RFile::RFile(const std::string &path)
{
    f = open_rb(path);
    if (!f)
        raise(Exc::OS, "can't open " + path);
}
RFile::~RFile()
{
    if (f)
        fclose(f);
}
Bytes RFile::read(uint64_t off, uint64_t n)
{
    std::lock_guard<std::mutex> l(m);
    Bytes b;
    if (seek64(f, off) != 0)
        return b;
    b.resize((size_t)n);
    size_t got = n ? fread(&b[0], 1, (size_t)n, f) : 0;
    b.resize(got);
    return b;
}
uint64_t RFile::size()
{
    std::lock_guard<std::mutex> l(m);
#if defined(_WIN32)
    _fseeki64(f, 0, SEEK_END);
    return (uint64_t)_ftelli64(f);
#else
    fseeko(f, 0, SEEK_END);
    return (uint64_t)ftello(f);
#endif
}

Bytes FileSlice::read(uint64_t off, uint64_t n)
{
    if (off >= size)
        return Bytes();
    n = std::min(n, size - off);
    return f->read(start + off, n);
}

Bytes BytesSource::read(uint64_t off, uint64_t n)
{
    if (off >= b->size())
        return Bytes();
    return b->substr((size_t)off, (size_t)std::min<uint64_t>(n, b->size() - off));
}

// ---------------------------------------------------------------------------------------------- Iso
Iso::Iso(const std::string &path)
{
    f = std::make_shared<RFile>(path);
    Bytes pvd = f->read(16 * 2048, 2048);
    if (pvd.size() < 190 || pvd.substr(1, 5) != "CD001")
        raise(Exc::Value, path + " is not an ISO 9660 image");
    Bytes root = pvd.substr(156, 34);
    walk(u32(root, 2), u32(root, 10), "", 0);
}

void Iso::walk(uint32_t lba, uint32_t size, const Bytes &prefix, int depth)
{
    if (depth > 16)
        return;
    Bytes data = f->read((uint64_t)lba * 2048, size);
    size_t o = 0;
    while (o < data.size())
    {
        uint8_t n = (uint8_t)data[o];
        if (n == 0)
        {
            o = (o / 2048 + 1) * 2048;
            continue;
        }
        Bytes rec = sl(data, (int64_t)o, (int64_t)o + n);
        o += n;
        uint8_t nl = at(rec, 32);
        Bytes name = sl(rec, 33, 33 + nl);
        if (name == Bytes(1, '\0') || name == Bytes(1, '\1'))
            continue;
        size_t semi = name.find(';');
        name = upper(semi == Bytes::npos ? name : name.substr(0, semi));
        uint32_t elba = u32(rec, 2), esize = u32(rec, 10);
        uint8_t flags = at(rec, 25);
        if (flags & 2)
            walk(elba, esize, prefix + name + "/", depth + 1);
        else
            files[prefix + name] = {elba, esize};
    }
}

Bytes Iso::read(const Bytes &key)
{
    auto &v = files.at(key);
    return f->read((uint64_t)v.first * 2048, v.second);
}

std::shared_ptr<Source> Iso::open_member(const Bytes &key)
{
    auto &v = files.at(key);
    return std::make_shared<FileSlice>(f, (uint64_t)v.first * 2048, v.second);
}

Bytes iso_name_key(const Bytes &k)
{
    size_t p = k.rfind('/');
    return p == Bytes::npos ? k : k.substr(p + 1);
}

// ---------------------------------------------------------------------------------------------- Arc
Arc::Arc(std::shared_ptr<Source> src, uint64_t sz) : f(std::move(src)), size(sz)
{
    Bytes h = f->read(0, 20);
    if (h.size() < 20)
        raise(Exc::Struct, "unpack requires a buffer of 20 bytes");
    uint32_t count = u32(h, 4), names_off = u32(h, 12), names_size = u32(h, 16);
    if (!(0 < count && count < 2000000) || (uint64_t)names_off + names_size > sz)
        raise(Exc::Value, "not an Origins archive");
    Bytes raw = f->read(20, 16ull * count);
    Bytes names = f->read(names_off, names_size);
    entries.reserve(count);
    for (uint32_t i = 0; i < count; i++)
    {
        uint32_t n_off = u32(raw, 16 * i), d_off = u32(raw, 16 * i + 4), s = u32(raw, 16 * i + 8), x = u32(raw, 16 * i + 12);
        size_t end = names.find('\0', n_off);
        Bytes nm = n_off <= names.size() ? names.substr(n_off, end == Bytes::npos ? Bytes::npos : end - n_off) : Bytes();
        entries.push_back({nm, d_off, s, x});
    }
}

Bytes Arc::read(const ArcEntry &e) const
{
    Bytes d = f->read(e.off, e.size);
    if (!d.empty() && (uint8_t)d[0] == 0x78 && e.extra)
    {
        Bytes out;
        if (zlib_decompress(d, out))
            return out;
    }
    return d;
}

Bytes Arc::head_and_table() const { return f->read(0, 20 + 16ull * entries.size()); }

// ---------------------------------------------------------------------------------------------- Game
static bool iequal_ext(const std::string &p, std::initializer_list<const char *> exts)
{
    std::string l = lower(p);
    for (auto e : exts)
        if (ends(l, e))
            return true;
    return false;
}

Game::Game(const std::string &p, size_t cache_bytes) : path(p), budget(cache_bytes)
{
    if (is_file(p) && iequal_ext(p, {".iso", ".img", ".bin"}))
    {
        Iso iso(p);
        for (auto &kv : iso.files)
            disc.push_back(kv.first);
        const Bytes *key = nullptr;
        for (auto &kv : iso.files)
            if (iso_name_key(kv.first) == "SH.ARC")
            {
                key = &kv.first;
                break;
            }
        if (key)
        {
            arc_size = iso.files.at(*key).second;
            arc = std::make_shared<Arc>(iso.open_member(*key), arc_size);
        }
    }
    else if (is_file(p))
    {
        auto rf = std::make_shared<RFile>(p);
        arc_size = rf->size();
        arc = std::make_shared<Arc>(std::make_shared<FileSlice>(rf, 0, arc_size), arc_size);
    }
    else if (is_dir(p))
    {
        std::string found;
        std::vector<std::pair<std::string, std::string>> all; // rel upper, full path
        std::error_code ec;
        for (auto it = fs::recursive_directory_iterator(P(p), ec); it != fs::recursive_directory_iterator(); it.increment(ec))
        {
            if (ec)
                break;
            if (!it->is_regular_file(ec))
                continue;
            std::string rel = S(fs::relative(it->path(), P(p), ec));
            all.push_back({upper(replace_all(rel, "\\", "/")), S(it->path())});
        }
        std::sort(all.begin(), all.end());
        for (auto &kv : all)
        {
            disc.push_back(kv.first);
            if (found.empty() && iso_name_key(kv.first) == "SH.ARC")
                found = kv.second;
        }
        if (!found.empty())
        {
            auto rf = std::make_shared<RFile>(found);
            arc_size = rf->size();
            arc = std::make_shared<Arc>(std::make_shared<FileSlice>(rf, 0, arc_size), arc_size);
        }
        else
        {
            disc.clear();
            for (auto &kv : all)
                loose[lower(S(P(kv.second).filename()))] = kv.second;
        }
    }
    else
        raise(Exc::Value, "can't read " + p);
    if (arc)
        for (size_t i = 0; i < arc->entries.size(); i++)
            members[bare_name(arc->entries[i].name)] = i;
}

std::vector<Bytes> Game::names() const
{
    std::vector<Bytes> out;
    for (auto &kv : members)
        out.push_back(kv.first);
    for (auto &kv : loose)
        if (!members.count(kv.first))
            out.push_back(kv.first);
    std::sort(out.begin(), out.end());
    return out;
}

std::shared_ptr<const Bytes> Game::get(const Bytes &name) const
{
    {
        std::lock_guard<std::mutex> l(m);
        auto it = cache.find(name);
        if (it != cache.end())
        {
            it->second.second = ++tick;
            return it->second.first;
        }
    }
    std::shared_ptr<const Bytes> d;
    auto it = members.find(name);
    if (it != members.end())
        d = std::make_shared<const Bytes>(arc->read(arc->entries[it->second]));
    else
    {
        auto lt = loose.find(name);
        if (lt == loose.end())
            raise(Exc::Key, name);
        d = std::make_shared<const Bytes>(read_file(lt->second));
    }
    std::lock_guard<std::mutex> l(m);
    auto ins = cache.emplace(name, std::make_pair(d, ++tick));
    if (ins.second)
        cached += d->size();
    while (cached > budget && cache.size() > 1)
    {
        auto old = cache.begin();
        for (auto c = cache.begin(); c != cache.end(); ++c)
            if (c->second.second < old->second.second)
                old = c;
        if (old->first == name)
            break;
        cached -= old->second.first->size();
        cache.erase(old);
    }
    return ins.first->second.first;
}
} // namespace pt
