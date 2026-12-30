#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct DirtyFlagTable
{
    u8  pad_00[0x40];
    u16 flags[65536];
};

struct GlobalVars
{
    u8              pad_00[0x10];
    float           curtime; // +0x10
    u8              pad_14[0x64];
    DirtyFlagTable* dirty;   // +0x78
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" void  Entity_SetAbsVelocity_140d01d90(void* ent, const Vector* vel);
extern "C" void  Entity_UpdateVel_140b49c90(void* obj);
extern "C" void  Player_OnVelChanged_140dbf710(void* player);
static FORCEINLINE bool IsFiniteComponent(float value)
{
    return (*reinterpret_cast<u32 *>(&value) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool VectorIsValid_1401F9060(const Vector &v)
{
    return IsFiniteComponent(v.x) && IsFiniteComponent(v.y) && IsFiniteComponent(v.z);
}

static FORCEINLINE void MarkDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        DirtyFlagTable* dt = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(reinterpret_cast<volatile short*>(&dt->flags[idx]), 0x200);
    }
}
}

// @decomp va=0x140b5f0b0 symbol=Entity_SetAbsVelocityChecked_140B5F0B0 status=cleaned name=sub_140b5f0b0 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_SetAbsVelocityChecked_140B5F0B0(u8* self, const Vector* vel)
{
    if (!VectorIsValid_1401F9060(*vel))
    {
        Warning_1408ddb70("vecAbsVelocity isn't valid\n");
        return;
    }
    u8* phys = *reinterpret_cast<u8**>(self + 0x3b8);
    if (phys && self[0x308] == 7)
    {
        void** physVtbl = *reinterpret_cast<void***>(phys);
        reinterpret_cast<void (*)(u8*, const Vector*, s32)>(physVtbl[0x140 / 8])(phys, vel, 0);
    }
    Entity_SetAbsVelocity_140d01d90(self, vel);
    void** vtbl = *reinterpret_cast<void***>(self);
    void* obj = reinterpret_cast<void* (*)(u8*)>(vtbl[0x188 / 8])(self);
    if (!obj)
        return;
    Entity_UpdateVel_140b49c90(obj);
    vtbl = *reinterpret_cast<void***>(self);
    if (reinterpret_cast<bool (*)(u8*)>(vtbl[0x230 / 8])(self))
    {
        u32 cur = *reinterpret_cast<u32*>(self + 0x64a8);
        u32 next = cur | 8;
        if (cur != next)
        {
            MarkDirty(self);
            *reinterpret_cast<u32*>(self + 0x64a8) = next;
        }
    }
    vtbl = *reinterpret_cast<void***>(self);
    if (reinterpret_cast<bool (*)(u8*)>(vtbl[0x2e8 / 8])(self))
        Player_OnVelChanged_140dbf710(self);
}
