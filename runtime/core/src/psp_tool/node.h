// geo_port.Node / geo_models.MNode: an RW chunk tree (children parsed for container chunks, raw payload otherwise).
#pragma once
#include "gc.h"

namespace pt
{
constexpr uint32_t RW_VER = 0x1C020065;
Bytes chunk(uint32_t cid, const Bytes &payload, uint32_t ver = RW_VER); // geo_port.chunk

struct Node;
using NP = std::shared_ptr<Node>;
struct Node
{
    uint32_t cid = 0, ver = 0;
    Bytes data;
    bool has_kids = false; // kids is not None
    std::vector<NP> kids;  // a kid may be null (None put in its place)
    bool models = false;   // parsed as geo_models.MNode (more containers)

    static std::vector<NP> parse(const Bytes &b, int64_t s, int64_t e, bool models = false);
    static NP parse1(const Bytes &b, bool models = false); // Node.parse(b, 0, len(b))[0] (IndexError)
    Bytes bytes() const;
    NP find(uint32_t cid) const; // None if no kids / not there (AttributeError over a None kid)
    size_t index_of(uint32_t cid) const; // [k.cid for k in kids].index(cid) (ValueError)
};
// p.attr on a None: AttributeError
template <class T>
inline T &R(const std::shared_ptr<T> &p)
{
    if (!p)
        raise(Exc::Attribute, "'NoneType' object has no attribute");
    return *p;
}
inline const std::vector<NP> &kids_of(const NP &p) // iterating n.kids (TypeError when None: kept as Attribute)
{
    Node &n = R(p);
    if (!n.has_kids)
        raise(Exc::Attribute, "'NoneType' object is not iterable");
    return n.kids;
}
} // namespace pt
