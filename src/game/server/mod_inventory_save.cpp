// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ModInvEntry
{
    s16 m_nDefIdx;
    u8 m_nSkin;
    u8 m_nCount;
};

struct ISave
{
    void** vtbl;
    void WriteInt(s32* p, s32 count)
    {
        using Fn = void (__fastcall*)(ISave*, s32*, s32);
        reinterpret_cast<Fn>(vtbl[0x60 / 8])(this, p, count);
    }
    void WriteString(const char* s)
    {
        using Fn = void (__fastcall*)(ISave*, const char*);
        reinterpret_cast<Fn>(vtbl[0xb0 / 8])(this, s);
    }
};

struct WeaponNames
{
    void** vtbl;
    const char* GetName(u32 idx)
    {
        using Fn = const char* (__fastcall*)(WeaponNames*, u32);
        return reinterpret_cast<Fn>(vtbl[0x50 / 8])(this, idx);
    }
};

extern "C"
{
extern const char** g_modNames_165C4D1B8;
extern WeaponNames* g_WeaponNames_14D4EC3A0;
}
}

// @decomp va=0x140d8f6b0 size=181 status=cleaned symbol=CModInventoryDataOps_vfunc_0 name=CModInventoryDataOps::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void CModInventoryDataOps_vfunc_0(void*, ModInvEntry** ppItems, ISave* save)
{
    ppItems = reinterpret_cast<ModInvEntry**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(ppItems))));

    ModInvEntry* items = *ppItems;
    for (size_t i = 0; i < 32; ++i, ++items)
    {
        s32 count = items->m_nCount;
        save->WriteInt(&count, 1);
        if (count > 0)
        {
            save->WriteString(g_modNames_165C4D1B8[items->m_nDefIdx]);
            const u8 skin = items->m_nSkin;
            // Check the stored skin byte and the expanded string-table index.
            const int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(skin));
            const char* skinName = (skin == 0xff || index == 0xff)
                ? "" : g_WeaponNames_14D4EC3A0->GetName(skin);
            save->WriteString(skinName);
        }
    }
}
