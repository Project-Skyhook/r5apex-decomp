// @decomp-ltcg
#include "mathlib/vector.h"

namespace
{
struct ViewSystem
{
    struct Methods
    {
        void* reserved[0x70 / 8];
        u8* (*GetSetup)(ViewSystem*, int);
    }* methods;
};
extern "C" ViewSystem* g_ViewSystem_14D4138F0;
extern "C" Vector g_ZeroVec_167215060;
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140771fe0 symbol=GetViewAngles_140771FE0 status=cleaned name=GetViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetViewAngles_140771FE0(Vector* out, int slot)
{
    if (slot >= 1)
    {
        Warning_1408DDB70("ViewSetup does not exist for given slot: %d\n", slot);
        *out = g_ZeroVec_167215060;
        return out;
    }
    u8* setup = g_ViewSystem_14D4138F0->methods->GetSetup(g_ViewSystem_14D4138F0, slot);
    if (!setup)
    {
        Warning_1408DDB70("ViewSetup does not exist for given slot: %d\n", slot);
        *out = g_ZeroVec_167215060;
        return out;
    }
    auto* angles = reinterpret_cast<const Vector*>(setup + 0xdc);
    out->x = angles->x;
    out->y = angles->y;
    out->z = angles->z;
    return out;
}
