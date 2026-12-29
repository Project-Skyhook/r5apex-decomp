// Exact-matched client entity leaf helpers (wave 6J).
#include "tier0/platform.h"

namespace AgW6jExactLeaf
{
struct CEntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct CBaseHandle
{
    union
    {
        u32 raw;
        struct
        {
            u16 index;
            u16 serial;
        };
    };
};

struct __declspec(align(16)) CData16
{
    u32 v[4];
};

struct CAligned7B4
{
    u64 m_u00;
    void* m_p08;
    CData16 m_data;
    s32 m_n20;
    float m_fl24;
    u8 m_rest[1];
};

extern "C"
{
    extern CEntInfo g_EntInfoTable_141F33F58[];
    void Call_7221C0(void* ctx, void* p08, CData16* data, s32 n20, float fl24);
}

FORCEINLINE u8* ResolveHandle_Val(CBaseHandle h)
{
    if (h.raw == 0xffffffffu)
        return nullptr;
    CEntInfo* info = &g_EntInfoTable_141F33F58[h.index];
    if (info->m_nSerial == static_cast<s32>(h.serial))
        return info->m_pEntity;
    return nullptr;
}
} // namespace AgW6jExactLeaf

using namespace AgW6jExactLeaf;

// @decomp va=0x14074f1e0 symbol=GetSubEntFlag_74F1E0 status=cleaned name=sub_14074f1e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetSubEntFlag_74F1E0(u8* self)
{
    CBaseHandle h = *reinterpret_cast<CBaseHandle*>(self + 0x2f8);
    if (ResolveHandle_Val(h))
        return (ResolveHandle_Val(h)[0xa34] & 1) != 0;
    return false;
}

// @decomp va=0x1407b4fc0 symbol=Stream_ReadRecord_7B4FC0 status=cleaned name=sub_1407b4fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Stream_ReadRecord_7B4FC0(u8* ptr)
{
    uintptr_t pad = (0 - static_cast<u32>(reinterpret_cast<uintptr_t>(ptr))) & 7u;
    CAligned7B4* rec = reinterpret_cast<CAligned7B4*>(ptr + pad);
    CData16 tmp = rec->m_data;
    Call_7221C0(ptr, rec->m_p08, &tmp, rec->m_n20, rec->m_fl24);
    return rec->m_rest;
}
