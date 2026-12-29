// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from c_client_ops_fpprecise_13.cpp ---
namespace ag_u0 {
// Client entity networked float reader (wave 6J).

namespace AgW6jNetFloat
{
struct Definition
{
    const char* name;
    int group;
    int type;
    int index;
    int timeIndex;
    float low, high;
    u8 pad20[0x18];
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x750 / 8];
        u16 (*GetShort)(Entity*, int);
        int (*GetInt)(Entity*, int);
        float (*GetFloat)(Entity*, int);
    }* methods;
};

struct Globals
{
    u8 reserved[0x10];
    float time;
};

extern "C"
{
    extern Globals* g_globals_14171F448;
    float Interpolate_140889800(const Definition*, int, int, float, float);
    extern Definition g_definitions_1685A01A0[];
    void ScriptError_1408DDB70(const char*, ...);
}
} // namespace AgW6jNetFloat

using namespace AgW6jNetFloat;

// @decomp va=0x1408899d0 symbol=GetClientNetFloat_8899D0 status=cleaned name=sub_1408899d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetClientNetFloat_8899D0(Entity* entity, const char* name, int id, float* out)
{
    const Definition& def = g_definitions_1685A01A0[id];
    switch (def.type)
    {
    case 4:
        *out = ((def.high - def.low) / 1023.0f) * entity->methods->GetShort(entity, def.index) + def.low;
        return true;
    case 5:
        *out = Interpolate_140889800(&def, entity->methods->GetShort(entity, def.index), entity->methods->GetShort(entity, def.index + 1), entity->methods->GetFloat(entity, def.timeIndex), g_globals_14171F448->time);
        return true;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not a float", name);
        return false;
    }
}
} // namespace ag_u0

// --- Merged from c_client_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Client entity health fraction helper.

namespace AgNm1ClientFp
{
struct HealthEnt
{
    u8 m_pad00[0x3E0];
    s32 m_iHealth;    // +0x3E0
    u8 m_pad3E4[0x12C];
    s32 m_iMaxHealth; // +0x510
};
} // namespace AgNm1ClientFp

extern "C" void Warning_1408DDB70(const char* fmt, ...);

// @decomp va=0x1408cb500 symbol=Ent_GetHealthFrac_1408CB500 status=cleaned name=sub_1408cb500 subsys=client_entities
extern "C" DECOMP_NOINLINE float Ent_GetHealthFrac_1408CB500(const AgNm1ClientFp::HealthEnt* ent)
{
    if (!ent)
    {
        Warning_1408DDB70("GetHealthFrac: invalid ent\n");
        return 0.0f;
    }
    float maxHp = static_cast<float>(ent->m_iMaxHealth);
    if (0.0f >= maxHp)
        return 1.0f;
    return static_cast<float>(ent->m_iHealth) / maxHp;
}
} // namespace ag_u1

// --- Merged from c_client_ops_fpprecise_3.cpp ---
namespace ag_u2 {
// Client entity floating-point helpers compiled with /fp:precise.

namespace ClientEntityFp
{
struct SubObj
{
    u8 m_pad00[0x1A5C];
    float m_flValA; // +0x1A5C
    u8 m_pad1A60[0x04];
    float m_flValB; // +0x1A64
};

struct OwnerVtbl
{
    u8 m_pad00[0x550];
    SubObj* (*GetSubObj)(void* self);
};

struct OwnerObj
{
    OwnerVtbl* vtbl;
};

struct Vec3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime; // +0x10
};

struct FrameTimer
{
    u8 m_pad00[0x68];
    s32 m_nFrameCount; // +0x68
};

struct TimedCache
{
    u8 m_pad00[0x198];
    float m_flValue;     // +0x198
    u8 m_bDirty;         // +0x19C
    u8 m_pad19D[0x03];
    s32 m_nCounter;      // +0x1A0
    u8 m_pad1A4[0x04];
    double m_flLastTime; // +0x1A8
};

struct TriggerInfo
{
    float m_flAmount; // +0x00
    u32 m_nChannel;   // +0x04
};

struct SoundSystemVtbl
{
    u8 m_pad00[0x10];
    void (*Begin)(void* self, float amount, u32 channel);
    void (*SetOrigin)(void* self, const Vec3* origin);
};

struct SoundSystem
{
    SoundSystemVtbl* vtbl;
};

struct RenderSubVtbl
{
    u8 m_pad00[0x70];
    void (*GetOrigin)(void* self, Vec3* outOrigin);
};

struct RenderSub
{
    RenderSubVtbl* vtbl;
};

struct TriggerEnt
{
    u8 m_pad00[0x10];
    RenderSub m_renderSub; // +0x10
};

struct DelayTimerObj
{
    u8 m_pad00[0x1A9494];
    u8 m_bActive;    // +0x1A9494
    u8 m_pad95[0x03];
    float m_flUntil; // +0x1A9498
};

extern "C" GlobalVarsBase* g_pGlobals_14171F448;
extern "C" FrameTimer* g_pFrameTimer_141F1F1B8;
extern "C" SoundSystem* g_pSoundSystem_14D412780;
} // namespace ClientEntityFp

using namespace ClientEntityFp;

// @decomp va=0x1409052e0 symbol=OwnerObj_GetRatioA_1409052E0 status=cleaned name=OwnerObj_GetRatioA_1409052E0 subsys=client_entities
extern "C" DECOMP_NOINLINE float OwnerObj_GetRatioA_1409052E0(OwnerObj* self)
{
    if (self)
    {
        SubObj* sub = self->vtbl->GetSubObj(self);
        if (sub)
            return sub->m_flValA / 100.0f;
    }
    return 0.0f;
}

// @decomp va=0x140905320 symbol=OwnerObj_GetRatioB_140905320 status=cleaned name=OwnerObj_GetRatioB_140905320 subsys=client_entities
extern "C" DECOMP_NOINLINE float OwnerObj_GetRatioB_140905320(OwnerObj* self)
{
    if (self)
    {
        SubObj* sub = self->vtbl->GetSubObj(self);
        if (sub)
            return sub->m_flValB / 100.0f;
    }
    return 0.0f;
}

// @decomp va=0x140715880 symbol=Vec4_Equal_140715880 status=cleaned name=sub_140715880 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Vec4_Equal_140715880(const Vec4* a, const Vec4* b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z && a->w == b->w;
}

// @decomp va=0x1405d3fc0 symbol=TimedCache_Refresh_1405D3FC0 status=cleaned name=CViewRender::vfunc_12 subsys=client_entities
extern "C" DECOMP_NOINLINE void TimedCache_Refresh_1405D3FC0(TimedCache* self)
{
    double now = static_cast<double>(g_pGlobals_14171F448->curtime);
    if (self->m_flLastTime != now && (self->m_bDirty || self->m_flValue == 0.0f))
    {
        *reinterpret_cast<s32*>(&self->m_flValue) = g_pFrameTimer_141F1F1B8->m_nFrameCount;
        self->m_bDirty = 0;
        self->m_nCounter = 0;
    }
}

// @decomp va=0x1405f0ff0 symbol=TriggerEnt_OnEvent_1405F0FF0 status=cleaned name=shared_vfunc_5f0ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TriggerEnt_OnEvent_1405F0FF0(TriggerEnt* self, s32 flags, const TriggerInfo* info)
{
    if (flags & 4)
    {
        if (info->m_flAmount <= 0.0f)
            return false;
        g_pSoundSystem_14D412780->vtbl->Begin(g_pSoundSystem_14D412780, info->m_flAmount, info->m_nChannel);
        Vec3 origin;
        self->m_renderSub.vtbl->GetOrigin(&self->m_renderSub, &origin);
        g_pSoundSystem_14D412780->vtbl->SetOrigin(g_pSoundSystem_14D412780, &origin);
    }
    return true;
}

// @decomp va=0x14075d370 symbol=DelayTimerObj_Extend_14075D370 status=cleaned name=sub_14075d370 subsys=client_entities
extern "C" DECOMP_NOINLINE void DelayTimerObj_Extend_14075D370(DelayTimerObj* self, float duration)
{
    if (duration == 0.0f)
    {
        self->m_bActive = 0;
        self->m_flUntil = 0.0f;
        return;
    }
    float cur = g_pGlobals_14171F448->curtime;
    if (self->m_flUntil > cur)
    {
        self->m_flUntil += duration;
    }
    else
    {
        self->m_bActive = 1;
        self->m_flUntil = cur + duration;
    }
}
} // namespace ag_u2
