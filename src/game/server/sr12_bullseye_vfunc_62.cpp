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

extern "C" void sub_140E87580(void* self, void* dmgInfo, void* a3, void* a4);

// @decomp va=0x140f51510 symbol=CNPC_Bullseye_vfunc_62_140F51510 status=cleaned name=CNPC_Bullseye::vfunc_62 subsys=particles
extern "C" DECOMP_NOINLINE void CNPC_Bullseye_vfunc_62_140F51510(u8* self, u8* dmgInfo, void* a3, void* a4)
{
    if (*reinterpret_cast<const u32*>(self + 0x5B4) & 0x40000u)
    {
        u8* attacker = static_cast<u8*>(reinterpret_cast<CBaseHandle*>(dmgInfo + 0x2C)->Get());
        using IsFn = bool (*)(u8*);
        using ParentFn = u8* (*)(u8*);
        if (!(*reinterpret_cast<IsFn**>(attacker))[0x230 / 8](attacker) ||
            (*reinterpret_cast<ParentFn**>(attacker))[0x3F8 / 8](attacker) != self)
            return;
    }
    sub_140E87580(self, dmgInfo, a3, a4);
}
