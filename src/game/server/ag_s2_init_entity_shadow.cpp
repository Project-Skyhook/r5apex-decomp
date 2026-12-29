// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// InitEntityShadow: computes target physics bounds, attaches shadow wrapper object, and schedules optional think.
#include "tier0/platform.h"

namespace EntD8E420
{
struct Vector
{
    float x, y, z;
};

struct GlobalVars
{
    byte pad00[0x10];
    float curtime; // +0x10
};

struct PhysObj
{
    void** vtbl;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;      // +0x38
    byte pad40[0x378];
    PhysObj* m_pPhysObj;   // +0x3b8
    byte pad3C0[0x750];
    PhysObj* m_pShadow;    // +0xb10
    byte padB18[0x0c];
    float m_flDelay;       // +0xb24
    u32 m_hTarget;         // +0xb28
    byte padB2C[0x04];
    byte m_shadowWrap[0x0c]; // +0xb30
    Vector m_vec3C;        // +0xb3c
    Vector m_vec48;        // +0xb48
    Vector m_vec54;        // +0xb54
    Vector m_vec60;        // +0xb60
};

struct CEntInfo
{
    BaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad0C;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    byte pad20[0x10];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" PhysObj* InitPhysWrap_140F63990(void* wrap);
extern "C" void SetNextThink_140B5CEC0(BaseEntity* self, float time, const char* ctx);
extern "C" void UpdateThink_140D8E5A0();

using GetBoundsFn = void (*)(BaseEntity*, PhysObj*, Vector*, Vector*);
using AttachFn = void (*)(PhysObj*, PhysObj*, bool);
using WakeFn = void (*)(PhysObj*);

static __forceinline BaseEntity* LookupEntity(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        u16 idx = static_cast<u16>(handle);
        u32 serial = handle >> 16;
        CEntInfo& info = g_EntInfoList_14241F1A8[idx];
        return (info.m_SerialNumber == serial) ? info.m_pEntity : nullptr;
    }
    return nullptr;
}
} // namespace EntD8E420

// @decomp va=0x140d8e420 symbol=InitEntityShadow_140D8E420 status=cleaned name=sub_140d8e420 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitEntityShadow_140D8E420(EntD8E420::BaseEntity* self)
{
    using namespace EntD8E420;
    if (self->m_pShadow)
        return;

    u32 h = self->m_hTarget;
    if (LookupEntity(h))
    {
        PhysObj* phys = LookupEntity(h)->m_pPhysObj;
        if (phys)
        {
            Vector mins, maxs;
            reinterpret_cast<GetBoundsFn>(self->vtbl[0x898 / 8])(self, phys, &mins, &maxs);
            self->m_vec3C.x = mins.x;
            self->m_vec3C.y = mins.y;
            self->m_vec3C.z = mins.z;
            self->m_vec48.x = maxs.x;
            self->m_vec48.y = maxs.y;
            self->m_vec48.z = maxs.z;
            self->m_vec54.x = mins.x;
            self->m_vec54.y = mins.y;
            self->m_vec54.z = mins.z;
            self->m_vec60.x = maxs.x;
            self->m_vec60.y = maxs.y;
            self->m_vec60.z = maxs.z;

            PhysObj* wrap = InitPhysWrap_140F63990(self->m_shadowWrap);
            self->m_pShadow = wrap;
            reinterpret_cast<AttachFn>(wrap->vtbl[0x10 / 8])(wrap, phys, true);
            reinterpret_cast<WakeFn>(phys->vtbl[0xb8 / 8])(phys);
        }
    }

    if (self->m_flDelay != 0.0f)
    {
        SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime + self->m_flDelay, nullptr);
        self->m_pfnThink = reinterpret_cast<void*>(&UpdateThink_140D8E5A0);
    }
}
