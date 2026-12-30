#include "tier0/platform.h"
#include <intrin.h>

namespace PhysicsNpcSolver
{
struct CBaseEntity;
struct CEntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

extern "C" CEntInfo g_EntList_14241F1A8[];
extern "C" void* g_pMgr_14D4EA6B0;
extern "C" void BaseEntityCallback_140CF9FD0(void*);

struct CBaseHandle
{
    u32 m_Index;
    __forceinline CBaseEntity* Get() const
    {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_EntList_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u16>(m_Index)))];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }
};

struct CBaseEntity
{
    void** vtable;
    u8 pad08[0x494];
    CBaseHandle owner; // 0x49c
    u8 pad4a0[0x680];
    CBaseHandle first; // 0xb20
    CBaseHandle second; // 0xb24
    u8 padB28[0x10];
    u8 enabled; // 0xb38
};

// @decomp va=0x140d895a0 size=140 symbol=PhysicsNpcSolverCallback_140D895A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsNpcSolverCallback_140D895A0(CBaseEntity* self)
{
    BaseEntityCallback_140CF9FD0(self);
    if (self->enabled)
    {
        CBaseEntity* e2 = self->second.Get();
        if (CBaseEntity* e1 = self->first.Get())
        {
            if (e2)
            {
                reinterpret_cast<void(__fastcall*)(void*, CBaseEntity*, CBaseEntity*)>(
                    (*reinterpret_cast<void***>(g_pMgr_14D4EA6B0))[1])(g_pMgr_14D4EA6B0, e1, e2);
            }
        }
    }
}
}
