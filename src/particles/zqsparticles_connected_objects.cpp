#include <intrin.h>
#include <intrin.h>
#include "tier0/platform.h"
#include <malloc.h>

namespace
{
struct Event
{
    byte pad[0x40];
    unsigned flags;
};
struct Object
{
    byte pad[0x70];
    Event* event;
    byte pad78[0x24];
    unsigned revision;
};
struct Link
{
    unsigned short first, second;
    unsigned short firstNext, secondNext;
};
struct Entry
{
    unsigned short index;
    Link* link;
};
struct ActiveObjects
{
    byte pad[0x3e818];
    int count;
};
extern "C" ActiveObjects* g_ActiveObjects_14172BFB0;
extern "C" void DispatchEvent_140F6E6D0(Event*);

template<class T>
static FORCEINLINE T& At(ActiveObjects* active, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(active) + offset);
}
}

// @decomp va=0x140f6b370 symbol=DispatchConnectedObjects_140F6B370 status=cleaned name=DispatchConnectedObjects subsys=particles
extern "C" DECOMP_NOINLINE void DispatchConnectedObjects_140F6B370(void*, int first)
{
    auto* active = g_ActiveObjects_14172BFB0;
    if (first < 0)
        return;
    auto* current = static_cast<Entry*>(_alloca(active->count * sizeof(Entry)));
    Entry next;
    next.index = static_cast<unsigned short>(first);
    next.link = nullptr;
    *current = next;
    auto* rawObjects = &At<uintptr_t>(active, 0x3f020);
    auto* object = reinterpret_cast<Object*>(rawObjects[first] & ~uintptr_t(1));
    const unsigned revision = At<unsigned>(active, 0x71e68);
    if (object->revision != revision)
    {
        object->revision = revision;
        Event* event = object->event;
        if (event && !(event->flags & 0x20) && !(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140F6E6D0(event);
    }
    ptrdiff_t depth = 0;
    do
    {
        Link* link = current->link;
        const auto index = current->index;
        unsigned short nextLink;
        if (!link)
            nextLink = At<unsigned short>(active, 0x435ac + index * sizeof(unsigned short));
        else if (index == link->first)
            nextLink = link->firstNext;
        else
            nextLink = link->secondNext;
        link = !nextLink ? nullptr : reinterpret_cast<Link*>((nextLink * sizeof(Link) + 0x41024) + reinterpret_cast<uintptr_t>(active));
        current->link = link;
        if (!link)
        {
            --depth;
            current = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(current) - sizeof(Entry));
            continue;
        }
        const unsigned short peer = index == link->first ? link->second : link->first;
        if (!(reinterpret_cast<const byte*>(&rawObjects[peer])[0] & 1))
            continue;
        object = reinterpret_cast<Object*>(rawObjects[peer] & ~uintptr_t(1));
        const unsigned peerRevision = At<unsigned>(active, 0x71e68);
        if (object->revision == peerRevision)
            continue;
        object->revision = peerRevision;
        Event* event = object->event;
        if (!event || (event->flags & 0x20))
            continue;
        if (!(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140F6E6D0(event);
        ++depth;
        ++current;
        next.index = peer;
        next.link = nullptr;
        *current = next;
    } while (depth >= 0);
}





