#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEntity;
struct CEntInfo
{
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    byte reserved[36];
};
struct Globals
{
    byte pad[0x10];
    float curTime;
    byte gap[0x78-0x14];
    byte* edicts;
};
extern "C" CEntInfo g_entInfoList_14241F1A8[];
extern "C" byte g_clsBase_142895798[], g_clsTarget_142896B18[];
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" void Remove_140E37010(byte*);
extern "C" CBaseEntity* DynamicCast_14119FA5C(CBaseEntity*, unsigned, void*, void*, int);
extern "C" void Think_140C322E0(CBaseEntity*);
extern "C" void SetNextThink_140B5CEC0(CBaseEntity*, float, const char*);

struct CBaseHandle {
    u32 m_Index;
    __forceinline bool IsValid() const {
        if (m_Index == 0xffffffffu)
            return false;
        CEntInfo* e = &g_entInfoList_14241F1A8[static_cast<u16>(m_Index)];
        return e->m_serialNumber == (m_Index >> 16) && e->m_pEntity != nullptr;
    }
    __forceinline CBaseEntity* GetNoInvalid() const {
        CEntInfo* e = &g_entInfoList_14241F1A8[static_cast<u16>(m_Index)];
        return (e->m_serialNumber != (m_Index >> 16)) ? nullptr : e->m_pEntity;
    }
};

struct CBaseEntity
{
    byte pad[0x38];
    void (*think)(CBaseEntity*);
    byte gap[0x18];
    short edict;
    byte gap2[0xb20-0x5a];
    float time;
    int reserved;
    int state;
    float value;
    byte gap3[0x1200-0xb30];
    CBaseHandle handle;
};

static FORCEINLINE void MarkChanged(CBaseEntity* ent)
{
    short index = ent->edict;
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(g_pGlobals_14D4EC368->edicts + s64(index) * 2 + 0x40), 0x200);
}

static DECOMP_NOINLINE void SetState_140C324A0(CBaseEntity* ent, int state, float value)
{
    if (ent->state != state)
    {
        MarkChanged(ent);
        ent->state = state;
    }
    if (ent->value != value)
    {
        MarkChanged(ent);
        ent->value = value;
    }
}
}

// @decomp va=0x140d633f0 size=194 status=cleaned symbol=ResetTargetAndRemove_140D633F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetTargetAndRemove_140D633F0(CBaseEntity* self)
{
    self = PointerOps::ThroughCarry(self);
    CBaseHandle h = self->handle;
    if (h.IsValid())
    {
        CBaseEntity* target = DynamicCast_14119FA5C(h.GetNoInvalid(), 0, g_clsBase_142895798, g_clsTarget_142896B18, 0);
        if (target)
        {
            SetState_140C324A0(target, _rotl(0, 0), 0.0f);
            target->think = &Think_140C322E0;
            Globals* globals = g_pGlobals_14D4EC368;
            target->time = globals->curTime + 0.0f;
            SetNextThink_140B5CEC0(target, globals->curTime, nullptr);
        }
    }
    Remove_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}
