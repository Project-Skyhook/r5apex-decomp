// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

namespace
{

struct CEntTarget
{
    u8 pad00[0x2280];
    float m_flMinBase; // +0x2280
    float m_flMaxBase; // +0x2284
    float m_flMinAlt;  // +0x2288
    float m_flMaxAlt;  // +0x228c
};

struct CEntInfo
{
    CEntTarget* m_pEntity; // +0x00
    s32 m_SerialNumber;    // +0x08
    u8 pad0C[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct CEntRef
{
    u8 pad00[0x44];
    u32 m_hTarget; // +0x44
};

struct CEntBase
{
    void** vtable;
    u8 pad08[0x58c];
    s32 m_iTeamNum;       // +0x594
    u8 pad598[0x5604];
    float m_flExtraRange; // +0x5b9c
};

struct CEntState
{
    void** vtable;
};

extern "C" CEntInfo g_pEntInfo_14241F1A8[];
extern "C" float Entity_FallbackMin_140ED5F90(CEntBase*);
extern "C" float Entity_FallbackMax_140ED5FF0(CEntBase*);

static DECOMP_FORCEINLINE CEntTarget* LookupHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        u64 index;
        _addcarry_u64(0, 0, u16(handle), &index);
        CEntInfo* info = &g_pEntInfo_14241F1A8[index];
        if (info->m_SerialNumber == static_cast<s32>(handle >> 16))
        {
            u64 value;
            _addcarry_u64(0, 0, u64(info->m_pEntity), &value);
            return reinterpret_cast<CEntTarget*>(value);
        }
    }
    return nullptr;
}
}

// @decomp va=0x140cb6380 symbol=Entity_GetMinRange_140CB6380 status=cleaned name=GetMinRange subsys=server_and_world
extern "C" DECOMP_NOINLINE float Entity_GetMinRange_140CB6380(CEntBase* self)
{
    float base = Entity_FallbackMin_140ED5F90(self);
    CEntRef* ref = reinterpret_cast<CEntRef* (*)(CEntBase*)>(self->vtable[0xa58 / 8])(self);
    CEntTarget* target = LookupHandle(ref->m_hTarget);
    if (target)
    {
        CEntState* state = reinterpret_cast<CEntState* (*)(CEntBase*)>(self->vtable[0x3f8 / 8])(self);
        float val;
        if (state && reinterpret_cast<s32 (*)(CEntState*)>(state->vtable[0x470 / 8])(state) == 1)
            val = target->m_flMinAlt;
        else
            val = target->m_flMinBase;
        base = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(base), _mm_set_ss(val)));
    }
    float extra = self->m_flExtraRange * 0.5f;
    return base + _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(500.0f), _mm_set_ss(extra)));
}

// @decomp va=0x140cb6450 symbol=Entity_GetMaxRange_140CB6450 status=cleaned name=GetMaxRange subsys=server_and_world
extern "C" DECOMP_NOINLINE float Entity_GetMaxRange_140CB6450(CEntBase* self)
{
    float base = Entity_FallbackMax_140ED5FF0(self);
    CEntRef* ref = reinterpret_cast<CEntRef* (*)(CEntBase*)>(self->vtable[0xa58 / 8])(self);
    CEntTarget* target = LookupHandle(ref->m_hTarget);
    if (target)
    {
        CEntState* state = reinterpret_cast<CEntState* (*)(CEntBase*)>(self->vtable[0x3f8 / 8])(self);
        float val;
        if (state && reinterpret_cast<s32 (*)(CEntState*)>(state->vtable[0x470 / 8])(state) == 1)
            val = target->m_flMaxAlt;
        else
            val = target->m_flMaxBase;
        base = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(base), _mm_set_ss(val)));
    }
    return base + self->m_flExtraRange;
}
