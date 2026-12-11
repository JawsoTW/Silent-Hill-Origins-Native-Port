// rwa 0x5CB4 Object *ObjectCreate(Class *cls, Object *parent, flags, void *settings, allocFn, allocParam):
// makes an object of cls under parent (the main scheduler when 0) and returns it, or 0.
//  - Once the main scheduler exists, cls must be one of the classes allowed under the parent's class.
//  - Without settings the class's defaults are used: filled into a 0x200-byte local (or a MemAlloc'd buffer when
//    the class's settings are bigger), or none when the class has no defaults function.
//  - The memory comes from allocFn(cls, allocParam, settings, size) when given (flag 0x20), else from the
//    class (ObjectAllocate). Classes with the special GUID s_objectGuid get room to align the object to the
//    class's data alignment; the allocation address is then kept just before the object (flag 8) or, when there
//    are fewer than 4 bytes of room, just after it (flag 0x10).
//  - The class's init(obj, parent, settings, allocFn, allocParam) may refuse; the object is then freed again.
// The flags are kept in the caller's a2 home slot (sp+8 at entry), as the original does.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, ClassAllowsChild = 0x4830, MemAlloc = 0x5AFC, MemFree = 0x5B74,
                          ObjectSize = 0x60A8, ObjectAllocate = 0x6044, ObjectInit = 0x615C, ObjectFree = 0x46C8,
                          GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x5CB4, ObjectCreate)
{
    const uint32_t klass = arg(c, 0), allocFn = arg(c, 4), allocParam = arg(c, 5);
    uint32_t parent = arg(c, 1), settings = arg(c, 3);
    const uint32_t flagsAt = c.sp + 8;
    st32(c, flagsAt, arg(c, 2) & 7);
    const uint32_t f = frame(c, 0x250);
    const uint32_t localSettings = f + 0x4C, guid = f + 0x3C, dataOffset = f + 0x24C;

    if (ld32(c, mod(c, g_mainScheduler)) != 0)
    {
        if (parent == 0)
            parent = call(c, mod(c, MainScheduler));
        if (call(c, mod(c, ClassAllowsChild), ld32(c, parent + rwobj::cls), klass) == 0)
        {
            ret(c, 0);
            return;
        }
    }

    uint32_t heapSettings = 0;
    if (settings == 0)
    {
        const uint32_t size = ld16(c, klass + rwclass::settingsSize);
        settings = localSettings;
        if (size > 0x200)
        {
            heapSettings = call(c, mod(c, MemAlloc), size, 0x1080B);
            if (heapSettings == 0)
            {
                ret(c, 0);
                return;
            }
            settings = heapSettings;
        }
        const uint32_t defaults = ld32(c, klass + rwclass::defaults);
        if (defaults != 0)
            call(c, defaults, 0, settings);
        else
            settings = 0;
    }

    uint32_t size = call(c, mod(c, ObjectSize), klass, ld32(c, flagsAt), dataOffset);
    for (uint32_t i = 0; i < 16; i += 4)
        st32(c, guid + i, ld32(c, mod(c, s_objectGuid) + i));
    uint32_t align = 0;
    if (call(c, mod(c, GuidCompare), guid, ld32(c, klass + rwclass::guid)) == 0)
    {
        align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        size += align;
    }

    uint32_t o = 0;
    if (allocFn != 0)
    {
        o = call(c, allocFn, klass, allocParam, settings, size);
        if (o != 0)
            st32(c, flagsAt, ld32(c, flagsAt) | 0x20);
    }
    if (o == 0)
        o = call(c, mod(c, ObjectAllocate), klass, flagsAt, settings, size);

    if (align != 0 && (o & (align - 1)) != 0)
    {
        const uint32_t aligned = (o + align - 1) & ~(align - 1);
        if (aligned - o >= 4)
        {
            st32(c, aligned - 4, o);
            st32(c, flagsAt, ld32(c, flagsAt) | 8);
        }
        else
        {
            st32(c, aligned + size, o);
            st32(c, flagsAt, ld32(c, flagsAt) | 0x10);
        }
        o = aligned;
    }
    if (o == 0)
    {
        if (heapSettings != 0)
            call(c, mod(c, MemFree), heapSettings);
        ret(c, 0);
        return;
    }

    st32(c, o + rwobj::parent, parent);
    call(c, mod(c, ObjectInit), o, klass, ld32(c, flagsAt), ld32(c, dataOffset));
    if (ld32(c, mod(c, g_mainScheduler)) != 0)
    {
        // at the head of the parent's children
        const uint32_t head = parent + rwobj::children, lk = o + rwobj::childLink;
        st32(c, lk + link::next, ld32(c, head));
        st32(c, lk + link::prev, head);
        st32(c, ld32(c, head) + link::prev, lk);
        st32(c, head, lk);
    }

    const uint32_t init = ld32(c, ld32(c, o + rwobj::cls) + rwclass::init);
    if (init != 0 && call(c, init, o, parent, settings, allocFn, allocParam) == 0)
    {
        if (heapSettings != 0)
            call(c, mod(c, MemFree), heapSettings);
        if (ld32(c, mod(c, g_mainScheduler)) != 0)
        {
            const uint32_t next = ld32(c, o + rwobj::childLink + link::next);
            const uint32_t prev = ld32(c, o + rwobj::childLink + link::prev);
            st32(c, prev + link::next, next);
            st32(c, next + link::prev, prev);
        }
        call(c, mod(c, ObjectFree), o, 0, 0);
        ret(c, 0);
        return;
    }

    if (heapSettings != 0)
        call(c, mod(c, MemFree), heapSettings);
    // at the head of g_objects
    const uint32_t head = mod(c, g_objects), lk = o + rwobj::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, o);
}
