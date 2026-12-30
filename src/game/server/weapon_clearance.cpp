// @decomp-flags /fp:precise
#include "weapon_trace.h"

namespace
{
struct Entry
{
    byte* entity;
    u32 serial;
    byte gap[36];
};
extern "C" Entry g_Entities_14241F1A8[];
static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct List
{
    byte** entries;
    s64 capacity, grow;
    s64 reserved;
    byte* local[16];
    s64 count;
};

struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    ~Filter();
};
extern "C" void* g_Methods_1414F5C48;
extern "C" void Add_1408FE730(List*);
extern "C" void Destroy_140716530(Filter*);
inline Filter::~Filter() { Destroy_140716530(this); }
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" TraceVector Eye_140FEAAA0(byte*, byte*);
extern "C" bool CanFire_14100C1B0(byte*, bool);
}

static FORCEINLINE void TestClearance(byte* self, byte* owner, TraceVector& start, TraceVector end, Trace& tr)
{
    float size = *reinterpret_cast<float*>(self + 0x1D68) / *reinterpret_cast<int*>(self + 0x1D6C);

    Filter filter;
    filter.table = &g_Methods_1414F5C48;
    filter.group = 0;
    filter.first = nullptr;
    filter.flags = 15;
    filter.ignore = nullptr;
    filter.excluded.entries = filter.excluded.local;
    filter.excluded.capacity = 16;
    filter.excluded.grow = -1;
    filter.excluded.reserved = 0;
    filter.excluded.count = 0;
    Add_1408FE730(&filter.excluded);
    filter.excluded.entries[0] = owner;

    Ray ray;
    {
        TraceVector maxs{size, size, size};
        TraceVector mins{-size, -size, -size};
        TraceVector up{0, 0, 1};
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, &start, &end, &mins, &maxs, &up);
    }
    ray.type = ray.mode = 0;
    g_ServerTrace_14D4EC380->TraceRay(&ray, 0x6404013, &filter, &tr);
    DrawTrace(tr, end);
}

// @decomp va=0x14100bd50 symbol=CanFireWithClearance status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanFireWithClearance(byte* self)
{
    byte* owner = Resolve(*reinterpret_cast<u32*>(self + 0x11F0));
    TraceVector start;
    using Position = void (*)(byte*, TraceVector*);
    (*reinterpret_cast<Position**>(owner))[0x4a8 / 8](owner, &start);
    using Check = bool (*)(byte*);
    byte* player;
    if ((*reinterpret_cast<Check**>(owner))[0x2e8 / 8](owner))
    {
        player = owner;
        if (Resolve(*reinterpret_cast<u32*>(player + 0x6890)) && *reinterpret_cast<int*>(player + 0x68c0) > 0)
            return CanFire_14100C1B0(self, true);
    }
    else
        player = nullptr;

    if (*reinterpret_cast<u32*>(self + 0x2750) - 1 <= 4)
    {
        Trace tr;
        const TraceVector& point = player ? Eye_140FEAAA0(player, self) : start;
        TestClearance(self, owner, start, point, tr);
        const bool allSolid = tr.pad0 != 0;
        if (tr.fraction > 0 && tr.fraction < 1 && !allSolid && !tr.startSolid)
            return false;
    }
    return CanFire_14100C1B0(self, false);
}
