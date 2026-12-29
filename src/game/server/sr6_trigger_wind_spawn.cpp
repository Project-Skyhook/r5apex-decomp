// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;       // 0x10
    u8 pad_14[0x44 - 0x14];
    float m_flIntervalPerTick; // 0x44
};

struct ConVar
{
    u8 pad_00[27 * 4];
    s32 m_nValue;
};

extern "C" void WindThink_140E30920();
extern "C" const char g_EmptyString_141324120[];
extern "C" ConVar* g_pConVar_1427BC0E8;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" void Sub_140B59DB0(void* ent, s32 flags);
extern "C" s32 GetContextIndex_140B5CCB0(void* ent, const char* name);
extern "C" s32 RegisterThinkContext_140B5CD50(void* ent, const char* name);
extern "C" void SetNextThinkUpdate_140B5D0B0(void* ent, bool hasThink);
extern "C" void SetModel_140B61AB0(void* ent, const char* modelName);
extern "C" void CCollisionProperty_SetSolid_140B72690(void* colProp, s32 solid);
extern "C" void CCollisionProperty_SetSolidFlags_140B72A90(void* colProp, u32 flags);
extern "C" void CBaseEntity_SetMoveType_140CFA4A0(void* ent, s32 moveType, s32 moveCollide);

// @decomp va=0x140e30480 symbol=CTriggerWind_vfunc_23_140E30480 status=cleaned name=CTriggerWind::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerWind_vfunc_23_140E30480(u8* self)
{
    u8* pFlag = self + 2888;
    *pFlag = 1;
    *reinterpret_cast<s32*>(self + 2864) = static_cast<s32>(*reinterpret_cast<float*>(self + 1380));

    using VoidFn = void (*)(u8*);
    using ArgFn = void (*)(u8*, s32);

    (*reinterpret_cast<VoidFn**>(self))[192 / 8](self);
    CCollisionProperty_SetSolid_140B72690(self + 808, 6);
    CCollisionProperty_SetSolidFlags_140B72A90(self + 808, *reinterpret_cast<u32*>(self + 848) | 4u);
    CBaseEntity_SetMoveType_140CFA4A0(self, 0, 0);

    const char* modelName = g_EmptyString_141324120;
    if (*reinterpret_cast<const char**>(self + 104))
        modelName = *reinterpret_cast<const char**>(self + 104);
    SetModel_140B61AB0(self, modelName);

    if (!g_pConVar_1427BC0E8->m_nValue)
        Sub_140B59DB0(self, 32);

    (*reinterpret_cast<ArgFn**>(self))[1384 / 8](self, 0);

    *reinterpret_cast<s32*>(self + 2856) = *reinterpret_cast<s32*>(self + 2848);
    *reinterpret_cast<s32*>(self + 2872) = *reinterpret_cast<s32*>(self + 2864);

    CGlobalVarsBase* globals = gpGlobals_14D4EC368;
    float thinkTime = globals->m_flCurTime;
    s32 idx = GetContextIndex_140B5CCB0(self, "WindThinkContext");
    if (idx == -1)
    {
        idx = RegisterThinkContext_140B5CD50(self, "WindThinkContext");
        globals = gpGlobals_14D4EC368;
    }

    s64 offset = 32LL * idx;
    *reinterpret_cast<void**>(*reinterpret_cast<u8**>(self + 152) + offset) = reinterpret_cast<void*>(&WindThink_140E30920);
    if (thinkTime != 0.0f)
    {
        s32 tick;
        if (thinkTime == -1.0f)
            tick = -1;
        else
            tick = static_cast<s32>((thinkTime / globals->m_flIntervalPerTick) + 0.5f);
        *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 152) + offset + 24) = tick;
        SetNextThinkUpdate_140B5D0B0(self, tick != -1);
    }
}
