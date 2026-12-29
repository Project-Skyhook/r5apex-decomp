// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientMissileTrace
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];

struct Vector { float x, y, z; };
FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

struct Trace
{
    Vector start;
    float pad0;
    Vector end;
    float pad1;
    Vector normal;
    float pad2;
    float fraction;
    byte reserved[0x16];
    u16 flags;
    byte tail[0x134];
};
struct Filter
{
    void* table;
    int group;
    Weapon* skip;
    void* extra;
    int flags;
};
struct alignas(16) Ray
{
    byte data[0x50];
    void* transform;
    byte pad[0xc];
    int flags;
};
struct TraceEngine;
using TraceRay = void (*)(TraceEngine*, Ray*, int, Filter*, Trace*);
struct TraceEngine { TraceRay* methods; };
extern "C" TraceEngine* g_Trace_14D413E80;
extern "C" byte g_Filter_141478F30[];
extern "C" byte* g_Debug_14232E468;
extern "C" void CopyTrace_140220BF0(Trace*, Trace*);
extern "C" void InitLineRay_1401D1EB0(Ray*, Vector*, Vector*);
extern "C" void DebugTrace_1405A9CA0(Trace*, Vector*);
extern "C" void Clear_1407F12F0(byte*);
extern "C" void TraceHeight_1408AF220(Vector*, float, float, Trace*);
extern "C" void MissileImpact_140A54400(const Trace&, const Vector&, int, Weapon*, unsigned);
extern "C" void AirImpact_140A54770(int, Vector*, Vector*, int);
extern "C" void Finish_1409E5810(Weapon*);

// @decomp va=0x140a04d40 symbol=MissileTrace_140A04D40 status=cleaned name=MissileTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileTrace_140A04D40(Weapon* self, Trace* provided)
{
    using Get = Vector* (*)(Weapon*);
    using Read = void (*)(Weapon*, Vector*);
    using Offset = void (*)(Weapon*, Vector*, int, int);
    Vector offset;
    self->Field<Offset*>(0)[0x288/8](self, &offset, 0, 0);
    Trace tr;
    if (provided)
        CopyTrace_140220BF0(&tr, provided);
    else
    {
        Vector* end = self->Field<Get*>(0)[8](self);
        Filter filter;
        filter.table = g_Filter_141478F30;
        filter.group = 0;
        filter.skip = self;
        filter.flags = 0;
        filter.extra = nullptr;
        Ray ray;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, &self->Field<Vector>(0x24f8), end);
        ray.flags = 0;
        filter.group = 0;
        g_Trace_14D413E80->methods[3](g_Trace_14D413E80, &ray, 0x46404033, &filter, &tr);
        if (*(int*)(g_Debug_14232E468+0x6c))
            DebugTrace_1405A9CA0(&tr, end);
    }
    self->Field<unsigned>(0x98)&=~0x800u;
    self->Field<bool>(0x754) = false;
    if (self->Field<bool>(0x484))
    {
        Clear_1407F12F0(&self->Field<byte>(0x458));
        self->Field<bool>(0x484) = false;
    }
    if (!(tr.flags & 4))
    {
        if (tr.fraction < 1.f)
        {
            Weapon* source = Resolve(self->Field<unsigned>(0x43c));
            int effect = self->Field<int>(0x131c);
            Trace local;
            TraceHeight_1408AF220(&tr.end, tr.end.z, tr.end.z+100.f, &local);
            if (local.fraction==1.f)
                MissileImpact_140A54400(tr, offset, effect, source, 0);
        }
        else
        {
            Vector origin;
            self->Field<Read*>(0)[0x270/8](self, &origin);
            AirImpact_140A54770(0, &origin, self->Field<Get*>(0)[9](self), self->Field<int>(0x131c));
        }
    }
    Finish_1409E5810(self);
}
}
