// @decomp-flags /d2ssa-sdsu-trees- /d2SSAOptimizer-
#include "tier0/platform.h"

struct EngineClientSlot
{
    struct Methods
    {
        void* reserved[5];
        int (*GetActiveSlot)(EngineClientSlot*);
    };
    Methods* methods;
    byte pad[0x169];
    u8 flag1, flag2;
    int value;
    byte tail[0x34a28 - 0x178];
};
static_assert(sizeof(EngineClientSlot) == 0x34a28, "Client slot stride");

extern EngineClientSlot g_clientSlots[];

// @decomp va=0x140202570 symbol=EngineClient_Slot39 status=matched name=CEngineClient::vfunc_39 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_Slot39(void*, int slot, int value)
{
    EngineClientSlot& client = g_clientSlots[slot == -1 ? s64(g_clientSlots->methods->GetActiveSlot(g_clientSlots)) : s64(slot)];
    client.value = value;
    client.flag1 = 1;
    client.flag2 = 0;
}

// @decomp va=0x1402025d0 symbol=EngineClient_Slot40 status=matched name=CEngineClient::vfunc_40 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_Slot40(void*, int slot, int value)
{
    EngineClientSlot& client = g_clientSlots[slot == -1 ? s64(g_clientSlots->methods->GetActiveSlot(g_clientSlots)) : s64(slot)];
    client.value = value;
    client.flag1 = 1;
    client.flag2 = 1;
}
