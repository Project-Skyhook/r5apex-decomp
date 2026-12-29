#include "tier0/platform.h"
#include <intrin.h>
namespace
{
using Id = unsigned short;
struct Vec { float x, y, z; };
struct Entry
{
    byte pad[10];
    Id probe;
    short entity;
    byte reserved[2];
    Vec position;
    byte gap[24];
    unsigned next;
    byte extra[16];
};
struct Entity
{
    virtual void F0();
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual void F4();
    virtual void F5();
    virtual void* GetObject();
};
struct Slot { Entity* entity; byte pad[24]; };
struct Probe
{
    Id entry, next, previous, pad;
    float distance;
    struct { int reverse, forward; } traces[5];
};
struct Points { Vec data[5]; };
extern "C" Slot g_Entities_141F33F58[];
struct Pool
{
    byte pad[0xadc];
    byte entries[0x385b4 - 0xadc];
    Probe probes[64];
    Id active, free;
    unsigned count;
    byte gap[0x47960 - 0x392bc];
    u64 traces;
};
static_assert(sizeof(Entry) == 72 && sizeof(Probe) == 52, "Sound and probe strides");
extern "C" Pool g_Pool_1655B9600;
extern "C" unsigned g_Frame_1655B96C4;
extern "C" Vec g_Listener_1655B9BB0;

extern "C" void GetPoints_140952550(Points*, void*, const Vec*);
extern "C" int Trace_1408AD8D0(int, const Vec*, const Vec*, int, int, int, int, int);

static FORCEINLINE Probe* Lookup(Id index)
{
    if (!index)
        return nullptr;
    return g_Pool_1655B9600.probes + index;
}

static FORCEINLINE Id AllocateProbe()
{
    // Requires a nonempty free list.
    Id index = g_Pool_1655B9600.free;
    auto* p = Lookup(index);
    if (p->previous)
        Lookup(p->previous)->next = p->next;
    else
        g_Pool_1655B9600.free = p->next;
    if (p->next)
        Lookup(p->next)->previous = p->previous;
    p->next = g_Pool_1655B9600.active;
    p->previous = 0;
    _ReadWriteBarrier();
    if (g_Pool_1655B9600.active)
        Lookup(g_Pool_1655B9600.active)->previous = index;
    g_Pool_1655B9600.active = index;
    ++g_Pool_1655B9600.count;
    return index;
}
}

// @decomp va=0x140953bd0 symbol=StartOcclusionTraces_140953BD0 status=cleaned name=StartOcclusionTraces subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void StartOcclusionTraces_140953BD0(Id index)
{
    if (!index)
        return;
    Entry* entry = reinterpret_cast<Entry*>(g_Pool_1655B9600.entries) + index;
    if (!entry)
        return;
    int id = entry->entity;
    Entity* entity;
    if (id <= -2)
        entity = g_Entities_141F33F58[0x3ffe - id].entity;
    else if (id < 0)
        return;
    else
        entity = g_Entities_141F33F58[id].entity;
    if (!entity)
        return;
    void* object = entity->GetObject();
    if (!object)
        return;
    Id probeId = AllocateProbe();
    Probe* probe = Lookup(probeId);
    entry->probe = probeId;
    entry->next = g_Frame_1655B96C4 + 15;
    probe->entry = index;
    Vec pos = entry->position;
    Points points;
    GetPoints_140952550(&points, object, &pos);
    for (int i = 0; i < 5; ++i)
    {
        probe->traces[i].forward = Trace_1408AD8D0(15, &g_Listener_1655B9BB0, &points.data[i], 0, 0x15081, 0, 0, 0);
        probe->traces[i].reverse = Trace_1408AD8D0(15, &points.data[i], &g_Listener_1655B9BB0, 0, 0x15081, 0, 0, 0);
        g_Pool_1655B9600.traces += 2;
    }
    float x = points.data[0].x - g_Listener_1655B9BB0.x;
    _ReadWriteBarrier();
    float y = points.data[0].y - g_Listener_1655B9BB0.y;
    float z = points.data[0].z - g_Listener_1655B9BB0.z;
    probe->distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
}
