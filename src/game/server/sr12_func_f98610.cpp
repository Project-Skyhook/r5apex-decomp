// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct CEntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    s32 pad_0C;
    u8 pad_10[0x20];
};

extern "C" CEntInfo g_pEntityList_14241F1A8[];

struct CBaseHandle
{
    u32 m_Index;

    void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfo* info = &g_pEntityList_14241F1A8[m_Index & 0xFFFFu];
        return (info->m_SerialNumber == static_cast<s32>(m_Index >> 16)) ? info->m_pEntity : nullptr;
    }
};

extern "C" void sub_14103F630(void* a1, void* a2);
extern "C" void sub_14103F8F0(void* a1, void* a2, void* a3);

// @decomp va=0x140f98610 symbol=Func_140F98610 status=cleaned name=Func_140F98610 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140F98610(void* unused, u8* ent, void* a3, void* a4)
{
    if (ent)
    {
        if (!ent[0x6106])
            sub_14103F630(reinterpret_cast<CBaseHandle*>(ent + 0x6340)->Get(), a3);
        sub_14103F8F0(ent, ent, a4);
    }
    else
    {
        sub_14103F630(unused, a4);
    }
}
