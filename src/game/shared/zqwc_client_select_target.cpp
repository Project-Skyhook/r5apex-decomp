// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientSelectTarget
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
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

FORCEINLINE bool IsValid(unsigned handle)
{
    if (handle == ~0u)
        return false;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) && entry.entity;
}

struct Globals
{
    byte pad[0x28];
    float time;
};
extern "C" Globals* g_Time_14171F448;
extern "C" unsigned g_ModeOffset_1423880E0;
extern "C" bool Eligible_140869210(Weapon*);
extern "C" Weapon* Candidate_140868C20(Weapon*);
extern "C" void UpdatePosition_14061F810(Weapon*);

// @decomp va=0x1409dc4e0 symbol=SelectTarget_1409DC4E0 status=cleaned name=SelectTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Weapon* SelectTarget_1409DC4E0(Weapon* self)
{
    int state = self->Field<int>(0x2c90);
    if (state == 4)
        return nullptr;
    if (state == 8)
        return nullptr;
    if (self->Field<bool>(0x2c7c) && IsValid(self->Field<unsigned>(0x2c84)))
        return nullptr;
    if (!self->Field<bool>(0x730))
    {
        float time = g_Time_14171F448->time;
        if (time >= self->Field<float>(0x1790) && time <= self->Field<float>(0x1794))
            return nullptr;
    }
    if (!Eligible_140869210(self))
        return nullptr;
    if (self->Field<bool>(0x3ae0))
        return nullptr;
    Weapon* target = Candidate_140868C20(self);
    if (!target)
        return nullptr;
    if (target->Field<bool>(0x730))
        return nullptr;
    if (!(self->Field<u64>(0x9e8) & target->Field<u64>(0x9e8)))
        return nullptr;
    UpdatePosition_14061F810(self);
    using Position = const Vector* (*)(Weapon*);
    const Vector& pos = *target->Field<Position*>(0)[8](target);
    float dx = self->Field<float>(0x14c) - pos.x;
    float dy = self->Field<float>(0x150) - pos.y;
    if (dx*dx + dy*dy <= 100.f)
        return nullptr;
    using Check = bool (*)(Weapon*);
    int mode = *(int*)(self->Field<byte*>(0x2240) + g_ModeOffset_1423880E0);
    if ((mode == 1 || mode == 3) && !target->Field<Check*>(0)[0x4b8/8](target))
    {
        if (Resolve(target->Field<unsigned>(0x118)) == self)
            return nullptr;
    }
    return target;
}
}
