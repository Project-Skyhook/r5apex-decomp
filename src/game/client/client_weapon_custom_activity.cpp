#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CustomActData;
struct ActivityManager { void** vtbl; };
struct WeaponCustomAct
{
    uint8_t pad_0000[0x10];
    void** m_pSubVtbl;       // 0x10
    uint8_t pad_0018[0xf1c];
    uint8_t m_bufF34;        // 0xf34
    uint8_t pad_0f35[0x1ab];
    CustomActData* m_pData;  // 0x10e0
    uint8_t pad_10e8[0x26c];
    int32_t m_act1354;       // 0x1354
    int32_t m_seq1358;       // 0x1358
    uint8_t pad_135c[0x64];
    int32_t m_val13c0;       // 0x13c0
    int32_t m_val13c4;       // 0x13c4
};

}
extern "C" ActivityManager* g_ActMgr_14D413E20;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void WeaponInitData_1407CA870(WeaponCustomAct*);
extern "C" int WeaponFindAct_1401D7070(CustomActData*, const char*);

// @decomp va=0x140a3c4b0 size=158 symbol=ClientWeapon_SetCustomActivity_140A3C4B0 status=cleaned name=sub_140a3c4b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_SetCustomActivity_140A3C4B0(WeaponCustomAct* self, const char* actName, const char* seqName)
{
    if (self->m_act1354 == -1)
    {
        DevWarning_8ddb70("Weapon is not in a custom activity");
        return;
    }
    typedef int32_t (*LookupFn)(void*, const char*);
    self->m_val13c0 = reinterpret_cast<LookupFn>(g_ActMgr_14D413E20->vtbl[0x10 / 8])(g_ActMgr_14D413E20, actName);
    _ReadWriteBarrier();
    if (!self->m_pData)
    {
        if (reinterpret_cast<void* (*)(void*)>(self->m_pSubVtbl[0x58 / 8])(&self->m_pSubVtbl))
            WeaponInitData_1407CA870(self);
    }
    CustomActData* data = self->m_pData;
    if (!data)
    {
        self->m_val13c4 = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        return;
    }
    self->m_val13c4 = WeaponFindAct_1401D7070(data, seqName) + 1;
}
