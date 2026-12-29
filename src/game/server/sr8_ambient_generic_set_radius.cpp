// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(void* ent);
extern "C" void SQVM_ScriptError_1408DDB70(const char* fmt, ...);

class CAmbientGeneric
{
public:
    u8 pad_00[0x58];
    s16 m_nEdictIndex;     // 0x58
    u8 pad_5A[0x1D6];
    u32 m_iEFlags;         // 0x230
    u8 pad_234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 pad_45C[0x6C8];
    float m_radius;        // 0xB24
};

// @decomp va=0x140cbdeb0 symbol=CAmbientGeneric_SetRadius status=cleaned name=CAmbientGeneric::SetRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAmbientGeneric_SetRadius(CAmbientGeneric* self, float radius)
{
    if (radius < 0.0f)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        SQVM_ScriptError_1408DDB70(
            "Negative radius set for AmbientGeneric at ( %g %g %g ).\n",
            self->m_vecAbsOrigin.x,
            self->m_vecAbsOrigin.y,
            self->m_vecAbsOrigin.z);
    }
    else
    {
        if (self->m_nEdictIndex != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[self->m_nEdictIndex], 0x200);
        self->m_radius = radius;
    }
}
