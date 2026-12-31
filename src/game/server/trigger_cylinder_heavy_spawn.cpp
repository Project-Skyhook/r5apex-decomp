#include "tier0/pointer_bits.h"
// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <intrin.h>

namespace TriggerCylHeavySpawn
{
struct GlobalVars { byte pad00[0x78]; byte* pEdicts; };
struct ThinkContext { void* m_pFn; byte pad08[0x10]; s32 m_nNextThinkTick; s32 m_pad1C; };
static_assert(sizeof(ThinkContext) == 0x20, "ThinkContext size");
struct BaseEntity
{
    byte pad00[0x58]; s16 m_iEdict; byte pad5A[0x3e];
    ThinkContext* m_pContexts; byte padA0[0x288];
    byte m_Collision[0x28]; u32 m_fSolidFlags; byte pad354[0x954];
    u8 m_bFlagCA8; u8 m_bFlagCA9;
};
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" void BaseSpawn_140E31BC0(BaseEntity* self);
extern "C" void SetSolidFlags_140B72A90(void* collision, u32 flags);
extern "C" void SetCollisionGroup_140CFA4A0(BaseEntity* self, s32 group, s32 unused);
extern "C" void SetSolid_140B72690(void* collision, s32 solid);
extern "C" s32 FindThinkContext_140B5CCB0(BaseEntity* self, const char* name);
extern "C" s32 AddThinkContext_140B5CD50(BaseEntity* self, const char* name);
extern "C" void SetContextThinkTick_140B5D0B0(BaseEntity* self, bool active);
extern "C" void ThinkFunc_140E33810();
static __forceinline void SetThink(BaseEntity* self, void* fn, float time, const char* name)
{
    s32 ctx = FindThinkContext_140B5CCB0(self, name);
    if (ctx == -1)
        ctx = AddThinkContext_140B5CD50(self, name);
    s64 off = (s64)ctx * 0x20;
    *reinterpret_cast<void**>(off + reinterpret_cast<byte*>(self->m_pContexts)) = fn;
    if (time == -1.0f)
        *reinterpret_cast<s32*>(off + reinterpret_cast<byte*>(self->m_pContexts) + 0x18) = -1;
    SetContextThinkTick_140B5D0B0(self, time != -1.0f);
}
}

// @decomp va=0x140e332a0 symbol=CTriggerCylinderHeavy_Spawn_140E332A0 status=cleaned name=CTriggerCylinderHeavy::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerCylinderHeavy_Spawn_140E332A0(TriggerCylHeavySpawn::BaseEntity* self)
{
    using namespace TriggerCylHeavySpawn;
    volatile u8* p9 = &self->m_bFlagCA9;
    *p9 = 1;
    if (self->m_bFlagCA8 != 1)
    {
        if (self->m_iEdict != -1)
        {
            s64 idx = self->m_iEdict;
            _InterlockedOr16(reinterpret_cast<volatile short*>(g_pGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        self->m_bFlagCA8 = 1;
    }
    BaseSpawn_140E31BC0(self);
    SetSolidFlags_140B72A90(PointerOps::ThroughSimd(self->m_Collision), self->m_fSolidFlags | 4);
    SetSolidFlags_140B72A90(self->m_Collision, self->m_fSolidFlags | 8);
    SetCollisionGroup_140CFA4A0(self, 0, 0);
    SetSolid_140B72690(self->m_Collision, 10);
    SetThink(self, reinterpret_cast<void*>(&ThinkFunc_140E33810), -1.0f, "trigger_cylinder_heavy_think_context");
}
