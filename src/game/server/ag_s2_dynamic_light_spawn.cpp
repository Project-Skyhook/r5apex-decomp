// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CDynamicLight::Spawn: precaches, clears solid bounds, arms think if named, and clamps light style to [-127, 127].
#include "tier0/platform.h"
#include <intrin.h>

namespace DynamicLightSpawn
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime;  // +0x10
    byte pad14[0x64];
    byte* pEdicts;  // +0x78
};

struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x30];
    void* m_pfnThink;   // +0x38
    byte pad40[0x18];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x76];
    void* m_pTargetName; // +0xd0
    byte padD8[0x250];
    byte m_Collision[0x7e8]; // +0x328
    byte padB10[0x03];
    u8 m_bOn;           // +0xb13
    s32 m_iExponent;    // +0xb14 (pad)
    s32 m_iLightStyle;  // +0xb18
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" Vector g_vecZero_167215060;
extern "C" void SetSolid_140B72690(void* collision, s32 solid);
extern "C" void SetCollisionBounds_140B73330(void* collision, const Vector* mins, const Vector* maxs);
extern "C" void SetNextThink_140B5CEC0(BaseEntity* self, float time, const char* ctx);
extern "C" void LightThink_140D33FD0();

using PrecacheFn = void (*)(BaseEntity*);
} // namespace DynamicLightSpawn

// @decomp va=0x140d33ef0 symbol=CDynamicLight_Spawn_140D33EF0 status=cleaned name=CDynamicLight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CDynamicLight_Spawn_140D33EF0(DynamicLightSpawn::BaseEntity* self)
{
    using namespace DynamicLightSpawn;
    reinterpret_cast<PrecacheFn>(self->vtbl[0xc0 / 8])(self);
    SetSolid_140B72690(self->m_Collision, 0);
    self->m_bOn = 1;
    SetCollisionBounds_140B73330(self->m_Collision, &g_vecZero_167215060, &g_vecZero_167215060);
    if (self->m_pTargetName)
    {
        self->m_pfnThink = reinterpret_cast<void*>(&LightThink_140D33FD0);
        SetNextThink_140B5CEC0(self, static_cast<float>(g_pGlobals_14D4EC368->curtime + 0.1), nullptr);
    }

    s32 style = self->m_iLightStyle;
    s32 clamped;
    if (style < -127)
        clamped = -127;
    else if (style > 127)
        clamped = 127;
    else
        return;

    if (style != clamped)
    {
        if (self->m_iEdict != -1)
        {
            s64 idx = self->m_iEdict;
            _InterlockedOr16(reinterpret_cast<volatile short*>(g_pGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        self->m_iLightStyle = clamped;
    }
}
