#include "node.h"

namespace pt
{
Bytes chunk(uint32_t cid, const Bytes &payload, uint32_t ver)
{
    Bytes o;
    o.reserve(12 + payload.size());
    pu32(o, cid);
    pu32(o, (uint32_t)payload.size());
    pu32(o, ver);
    o += payload;
    return o;
}

static bool is_container(uint32_t cid, bool models)
{
    switch (cid)
    {
    case 0x0B:
    case 0x0A:
    case 0x09:
    case 0x03:
    case 0x08:
    case 0x07:
    case 0x06:
        return true;
    case 0x10:
    case 0x0E:
    case 0x1A:
    case 0x0F:
    case 0x14:
        return models;
    default:
        return false;
    }
}

std::vector<NP> Node::parse(const Bytes &b, int64_t s, int64_t e, bool models)
{
    std::vector<NP> out;
    ChunkGen g(b, s, e);
    Chunk c;
    while (g.next(c))
    {
        auto n = std::make_shared<Node>();
        n->cid = c.cid;
        n->ver = c.ver;
        n->models = models;
        if (is_container(c.cid, models) && c.cid != 0x01)
        {
            n->has_kids = true;
            n->kids = parse(b, c.s, c.e, models);
        }
        else
            n->data = b.substr((size_t)c.s, (size_t)(c.e - c.s));
        out.push_back(n);
    }
    return out;
}

NP Node::parse1(const Bytes &b, bool models)
{
    auto v = parse(b, 0, (int64_t)b.size(), models);
    if (v.empty())
        raise(Exc::Index, "list index out of range");
    return v[0];
}

static void append_bytes(const Node &n, Bytes &out)
{
    size_t at = out.size();
    pu32(out, n.cid);
    pu32(out, 0);
    pu32(out, n.ver);
    if (!n.has_kids)
        out += n.data;
    else
        for (auto &k : n.kids)
            append_bytes(R(k), out);
    uint32_t len = (uint32_t)(out.size() - at - 12);
    std::memcpy(&out[at + 4], &len, 4);
}

Bytes Node::bytes() const
{
    Bytes out;
    append_bytes(*this, out);
    return out;
}

NP Node::find(uint32_t c) const
{
    if (!has_kids)
        return nullptr;
    for (auto &k : kids)
    {
        if (R(k).cid == c)
            return k;
    }
    return nullptr;
}

size_t Node::index_of(uint32_t c) const
{
    if (!has_kids)
        raise(Exc::Attribute, "'NoneType' object is not iterable");
    for (auto &k : kids)
        R(k);
    for (size_t i = 0; i < kids.size(); i++)
        if (kids[i]->cid == c)
            return i;
    raise(Exc::Value, "is not in list");
}
} // namespace pt
