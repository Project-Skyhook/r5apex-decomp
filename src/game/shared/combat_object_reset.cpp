// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
#pragma pack(push, 4)
struct BaseResetObj
{
    void** vtable;
    int32_t m_intA;       // 0x08
    uint8_t m_bA;         // 0x0c
    uint8_t m_bB;         // 0x0d
    uint8_t m_bC;         // 0x0e
    uint8_t pad_000f;
    float m_floatA;       // 0x10
    int32_t m_intB;       // 0x14
    uint64_t m_qwordA;    // 0x18
    int32_t m_intC;       // 0x20
    uint8_t pad_0024[4];
    int32_t m_intD;       // 0x28
    uint64_t m_qwordB;    // 0x2c
};
#pragma pack(pop)
static_assert(offsetof(BaseResetObj, m_qwordB) == 0x2c, "Reset state layout");
} // namespace

extern "C" void* g_ResetObjVtable_1415A3598[];

// @decomp va=0x140fa6a50 size=210 symbol=Combat_ResetObjectState_140FA6A50 status=cleaned name=Combat_ResetObjectState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE BaseResetObj* Combat_ResetObjectState_140FA6A50(
    BaseResetObj* self)
{
    // Keep the table address available for the first change notification.
    auto table = _mm_cvtsi64_si128(reinterpret_cast<s64>(g_ResetObjVtable_1415A3598));
    void** methods = reinterpret_cast<void**>(_mm_cvtsi128_si64(table));
    self->m_floatA = 0.0f;
    self->vtable = methods;
    _WriteBarrier();
    self->m_intB = -1;
    self->m_qwordA = 0;
    self->m_qwordB = 0;
    self->m_intD = 0;

    if (self->m_intA != 0)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_intA);
        self->m_intA = 0;
    }
    if (self->m_bA != 0)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_bA);
        self->m_bA = 0;
    }
    if (self->m_bB != 0)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_bB);
        self->m_bB = 0;
    }
    if (self->m_bC != 0)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_bC);
        self->m_bC = 0;
    }
    if (self->m_floatA != 0.0f)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_floatA);
        // Keep the table address available for the first change notification.
    auto table = _mm_cvtsi64_si128(reinterpret_cast<s64>(g_ResetObjVtable_1415A3598));
    void** methods = reinterpret_cast<void**>(_mm_cvtsi128_si64(table));
    self->m_floatA = 0.0f;
    }
    if (self->m_intC != 0)
    {
        reinterpret_cast<void(*)(BaseResetObj*, void*)>(self->vtable[0])(self, &self->m_intC);
        self->m_intC = 0;
    }
    return self;
}
