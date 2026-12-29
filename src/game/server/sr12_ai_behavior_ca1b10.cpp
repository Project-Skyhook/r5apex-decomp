// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void* g_AIParam_1423A3978;

extern "C" void sub_140CA26D0(void* self, s32 a2);
extern "C" void sub_140CA2B10(void* self, s32 a2);
extern "C" void sub_140CA2ED0(void* self, float a2);
extern "C" void sub_140E88480(void* ent);

// @decomp va=0x140ca1b10 symbol=Func_140CA1B10 status=cleaned name=Func_140CA1B10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140CA1B10(u8* self, s32 val)
{
    float fVal = static_cast<float>(val);
    if (*reinterpret_cast<float*>(self + 0x24) != gpGlobals_14D4EC368->m_flCurTime ||
        *reinterpret_cast<float*>(self + 0x20) != fVal)
    {
        volatile s32* pCount = reinterpret_cast<volatile s32*>(self + 0x4F0);
        *pCount = 0;
        using Fn = void (*)(u8*);
        (*reinterpret_cast<Fn**>(self))[0x18 / 8](self);
        sub_140CA26D0(self, val);
        sub_140CA2B10(self, val);
        sub_140CA2ED0(self, *reinterpret_cast<float*>(static_cast<u8*>(g_AIParam_1423A3978) + 0x68));
        *reinterpret_cast<float*>(self + 0x20) = fVal;
        *reinterpret_cast<float*>(self + 0x24) = gpGlobals_14D4EC368->m_flCurTime;
    }
    sub_140E88480(*reinterpret_cast<void**>(self + 0x08));
}
