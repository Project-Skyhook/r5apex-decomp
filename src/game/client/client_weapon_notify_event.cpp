#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EventManager
{
    void** vtbl;
};

struct EventWeapon
{
    uint8_t pad_0000[0x1448];
    uint8_t m_val1448;   // 0x1448
    uint8_t m_prev1449;  // 0x1449
    uint8_t pad_144a[0x3e6];
    void* m_pTarget1830; // 0x1830
    uint8_t pad_1838[0xba4];
    uint8_t m_flag23dc;  // 0x23dc
};

struct ScriptVal
{
    void* pVal;
    int32_t pad;
    uint32_t type;
};
}
extern "C" bool g_bPredicting_1423312E8;
extern "C" bool g_bPredFlag_1423312F8;
extern "C" u32 g_EventHandle_14171FB20;
extern "C" u32 g_EventArg_14172421C;
extern "C" EventManager* g_ClientEventMgr_14D415020;
extern "C" void* volatile g_ScriptVM_14D4D9700;
extern "C" int HashThreeWords_140C40FC0(u32, u32, int);
extern "C" void Weapon_RecordPredTime_Cl_140a54e90(EventWeapon*);
extern "C" void* T13_7D9330(EventWeapon*);
extern "C" void ScriptCall_141055BF0(void*, void*, ScriptVal*, int, void*, s64);

// @decomp va=0x1409f55b0 size=216 symbol=Client_NotifyEvent_1409F55B0 status=cleaned name=sub_1409f55b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_NotifyEvent_1409F55B0(EventWeapon* self)
{
    self->m_val1448 = 1;
    if (self->m_flag23dc)
        Weapon_RecordPredTime_Cl_140a54e90(self);
    if (g_bPredicting_1423312E8 && !g_bPredFlag_1423312F8)
        return;
    uint8_t cur = self->m_val1448;
    if (self->m_prev1449 == cur)
        return;
    self->m_prev1449 = cur;
    _ReadWriteBarrier();
    if (!self->m_pTarget1830)
        return;
    if (g_EventHandle_14171FB20 != 0xFFFFFFFFu)
    {
        EventManager* manager = g_ClientEventMgr_14D415020;
        using Select = void (*)(EventManager*, int);
        reinterpret_cast<Select>(manager->vtbl[0])(manager,
            HashThreeWords_140C40FC0(g_EventHandle_14171FB20, g_EventArg_14172421C, 0));
    }
    void* inst = T13_7D9330(self);
    void* vm = g_ScriptVM_14D4D9700;
    ScriptVal arg;
    const s64 zero = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
    arg.type = 0x00230000u;
    arg.pVal = inst;
    void* cb = self->m_pTarget1830;
    ScriptCall_141055BF0(vm, cb, &arg, 1, reinterpret_cast<void*>(zero), zero);
}
