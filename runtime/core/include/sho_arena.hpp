// sho port 8700: the C arenas and pools (sho_arena.h, sho_pool.h) for C++ code.
//
//   ShoArena frame;  sho_arena_init(&frame, "frame", SHO_ARENA_KIND_RUNTIME, 4u << 20);
//
//   // a std::vector whose memory comes from the arena (freeing does nothing; the arena's reset frees it)
//   std::vector<Vertex, ShoArenaAllocator<Vertex>> verts{ShoArenaAllocator<Vertex>(&frame)};
//
//   { ShoArenaScope scope(&frame); ...temporary work... }   // back to where it was at the '{'
//
//   ShoPoolOf<Voice> voices("voices", SHO_ARENA_KIND_AUDIO, 64);
//   Voice *v = voices.make(args...);  voices.destroy(v);      // constructor / destructor run, slot reused
//
// Objects made in an arena don't get their destructors run at reset: keep arenas to plain data (lists,
// numbers, pointers into the same arena), as the plan says. Use ShoPoolOf for objects with destructors.
#pragma once

#include "sho_arena.h"
#include "sho_pool.h"

#include <cstddef>
#include <new>
#include <utility>
#include <vector>

// A list on an arena: ShoArenaVector<int> v{ShoArenaAllocator<int>(arena)};
template <class T>
struct ShoArenaAllocator
{
    using value_type = T;
    ShoArena *arena;

    explicit ShoArenaAllocator(ShoArena *a) noexcept : arena(a) {}
    template <class U>
    ShoArenaAllocator(const ShoArenaAllocator<U> &o) noexcept : arena(o.arena) {}

    // port 8702: no arena (its off switch) = plain new/delete, so one list type works both ways
    T *allocate(std::size_t n)
    {
        static_assert(alignof(T) <= SHO_ARENA_ALIGN, "arena memory is 16-byte aligned");
        if (!arena)
            return static_cast<T *>(::operator new(n * sizeof(T)));
        void *p = sho_arena_alloc(arena, n * sizeof(T));
        if (!p)
            throw std::bad_alloc();
        return static_cast<T *>(p);
    }
    void deallocate(T *p, std::size_t) noexcept
    {
        if (!arena)
            ::operator delete(p); // with an arena: its reset frees it
    }

    template <class U>
    bool operator==(const ShoArenaAllocator<U> &o) const noexcept { return arena == o.arena; }
    template <class U>
    bool operator!=(const ShoArenaAllocator<U> &o) const noexcept { return arena != o.arena; }
};

// Puts the arena back where it was when the scope began.
class ShoArenaScope
{
public:
    // port 8702: no arena (its off switch) = does nothing
    explicit ShoArenaScope(ShoArena *a) : m_arena(a), m_mark()
    {
        if (a)
            m_mark = sho_arena_mark(a);
    }
    ~ShoArenaScope()
    {
        if (m_arena)
            sho_arena_reset_to(m_arena, m_mark);
    }
    ShoArenaScope(const ShoArenaScope &) = delete;
    ShoArenaScope &operator=(const ShoArenaScope &) = delete;

private:
    ShoArena *m_arena;
    ShoArenaMark m_mark;
};

// A pool of T with constructors and destructors run.
template <class T>
class ShoPoolOf
{
public:
    ShoPoolOf(const char *name, int kind, std::size_t perChunk = 32)
    {
        static_assert(alignof(T) <= SHO_ARENA_ALIGN, "pool slots are 16-byte aligned");
        sho_pool_init(&m_pool, name, kind, sizeof(T), perChunk);
    }
    ~ShoPoolOf() { sho_pool_free(&m_pool); } // destroy() every live object first
    ShoPoolOf(const ShoPoolOf &) = delete;
    ShoPoolOf &operator=(const ShoPoolOf &) = delete;

    template <class... Args>
    T *make(Args &&...args)
    {
        void *s = sho_pool_take(&m_pool);
        if (!s)
            throw std::bad_alloc();
        return new (s) T(std::forward<Args>(args)...);
    }
    void destroy(T *t)
    {
        if (!t)
            return;
        t->~T();
        sho_pool_give(&m_pool, t);
    }
    std::size_t live() const { return m_pool.live; }
    ShoPool *raw() { return &m_pool; }

private:
    ShoPool m_pool;
};

template <class T>
using ShoArenaVector = std::vector<T, ShoArenaAllocator<T>>;
