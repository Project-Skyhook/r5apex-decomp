// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server entity think state, trace hit predicate, position setter, timer reset, notify list removal, and helicopter debug draw.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2CEasyEntities
{

struct Vector
{
    float x, y, z;
};

struct CThinkEntity
{
    u8 pad00[0x38];
    void* m_pfnThink;    // +0x38
    u8 pad40[0x88];
    u32 m_fFlags;        // +0xc8
    u8 padCC[0xa54];
    float m_flNextThink; // +0xb20
};

struct CFlagCheckEntity
{
    u8 pad00[0x350];
    u8 m_nFlags; // +0x350
};

struct CTraceResult
{
    u8 pad00[0x30];
    float fraction; // +0x30
    u8 pad34[0x04];
    u8 startsolid;  // +0x38
    u8 allsolid;    // +0x39
};

struct CPosEntity
{
    u8 pad00[0x6d54];
    u8 m_bActive;    // +0x6d54
    u8 pad6D55[0x03];
    Vector m_vecPos; // +0x6d58
};

struct CBaseEnt
{
    u8 pad00[0x230];
    u32 m_iEFlags;      // +0x230
    u8 pad234[0x21c];
    Vector m_absOrigin; // +0x450
    u8 pad45C[0x158];
    u32 m_fFlags5B4;    // +0x5b4
    u8 pad5B8[0x608];
    s32 m_nTimerVal;    // +0xbc0
    u8 padBC4[0x14];
    float m_flTimer;    // +0xbd8
};

struct CNotifyPair
{
    void* a;
    void* b;
};

struct CNotifyList
{
    u8 pad00[0x10];
    CNotifyPair* m_pData; // +0x10
    u8 pad18[0x10];
    s32 m_nCount;         // +0x28
};

struct CConVar
{
    u8 pad00[0x6c];
    s32 m_nValue; // +0x6c
};

struct IConVarVtbl
{
    u8 pad00[0x18];
    s32 (*Check)(void*, s32, s32);
};

struct CConVarObj
{
    IConVarVtbl* vtable;
};

extern "C"
{
    extern CConVar* g_pCvar_14241D1C8;
    extern CConVarObj g_CvarObj_14241D000;

    void RemoveFlag_140B59DB0(void* self, s32 flag);
    void SetNextThink_140B5CEC0(void* self, float time, s32 context);
    void EntityThinkDone_140C32590(CThinkEntity* self);
    bool CheckGate_140CC9EA0(CFlagCheckEntity* self, void* a, void* b, CTraceResult* tr);
    void SetFlag6D54_140DD4800(CPosEntity* self, bool active);
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    void DebugDrawSphere_140E03E70(const Vector* origin, float radius, float duration);
}

// @decomp va=0x140c32820 symbol=Entity_StopOrFinish_140C32820 status=cleaned name=sub_140c32820 subsys=server_and_world
// Stops thinking when flag bit 5 is clear, or runs the completion routine when set.
extern "C" DECOMP_NOINLINE void Entity_StopOrFinish_140C32820(CThinkEntity* self)
{
    if ((u8(self->m_fFlags >> 5) & 1) == 0)
    {
        RemoveFlag_140B59DB0(self, 0x20);
        SetNextThink_140B5CEC0(self, -1.0f, 0);
        return;
    }
    EntityThinkDone_140C32590(self);
}

// @decomp va=0x140cc9d20 symbol=CheckTraceHit_140CC9D20 status=cleaned name=shared_vfunc_cc9d20 subsys=server_and_world
// Returns true if the entity passes flag bit 0 and either fails the gate or hits a solid trace.
extern "C" DECOMP_NOINLINE bool CheckTraceHit_140CC9D20(CFlagCheckEntity* self, void* a, void* b, CTraceResult* tr)
{
    if (self->m_nFlags & 1)
    {
        if (!CheckGate_140CC9EA0(self, a, b, tr))
            return true;
        if (tr->fraction < 1.0f || tr->startsolid != 0 || tr->allsolid != 0)
            return true;
    }
    return false;
}

// @decomp va=0x140dd4bb0 symbol=SetActivePosition_140DD4BB0 status=cleaned name=sub_140dd4bb0 subsys=server_and_world
// Activates the entity state flag and copies the supplied position vector.
extern "C" DECOMP_NOINLINE void SetActivePosition_140DD4BB0(CPosEntity* self, const Vector* pos)
{
    self->m_bActive = 1;
    SetFlag6D54_140DD4800(self, true);
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    _ReadWriteBarrier();
    self->m_vecPos.x = x;
    self->m_vecPos.y = y;
    self->m_vecPos.z = z;
}

// @decomp va=0x140d40ee0 symbol=Entity_ClearTimer_140D40EE0 status=cleaned name=sub_140d40ee0 subsys=server_and_world
// Clears the entity timer counter, optionally clears flag 0x20, and cancels the next think callback.
extern "C" DECOMP_NOINLINE void Entity_ClearTimer_140D40EE0(CBaseEnt* self)
{
    self->m_nTimerVal = 0;
    if (self->m_flTimer == 0.0f && (u8(self->m_fFlags5B4 >> 3) & 1) == 0)
        RemoveFlag_140B59DB0(self, 0x20);
    SetNextThink_140B5CEC0(self, -1.0f, 0);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x38) = nullptr;
}

// @decomp va=0x140d37f60 symbol=CNotifyList_vfunc4_140D37F60 status=cleaned name=CNotifyList::vfunc_4 subsys=server_and_world
// Removes all pair entries referencing target using swap-with-last compaction.
extern "C" DECOMP_NOINLINE void CNotifyList_vfunc4_140D37F60(CNotifyList* self, void* target)
{
    for (s32 i = self->m_nCount - 1; i >= 0; i--)
    {
        CNotifyPair* p = &self->m_pData[i];
        if (p->a == target || p->b == target)
        {
            s32 n = self->m_nCount;
            if (n > 0)
            {
                if (i != n - 1)
                    *p = self->m_pData[n - 1];
                self->m_nCount--;
            }
        }
    }
}

// @decomp va=0x140d2d610 symbol=CBaseHelicopter_vfunc496_140D2D610 status=cleaned name=CBaseHelicopter::vfunc_496 subsys=server_and_world
// Draws a debug sphere at the helicopter's world origin when enabled by console variables.
extern "C" DECOMP_NOINLINE void CBaseHelicopter_vfunc496_140D2D610(CBaseEnt* self, float radius)
{
    if (g_pCvar_14241D1C8->m_nValue != 0 &&
        g_CvarObj_14241D000.vtable->Check(&g_CvarObj_14241D000, 0, 2) == 0)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        DebugDrawSphere_140E03E70(&self->m_absOrigin, radius, 128.0f);
    }
}

} // namespace AgW2CEasyEntities
