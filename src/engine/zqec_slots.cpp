// Engine client: reads integer state fields from a client slot.
// @decomp-flags /Os
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientSlot
{
    struct Methods
    {
        void *pad[5];
        int (*GetActiveSlot)(ClientSlot *);
    } *methods;
    byte pad[0x170];
    int state;
    byte pad2[0x18b94];
    int first, second;
    byte pad3[0x1bd10];
};

extern "C" ClientSlot g_ClientSlots_14180A080[];

static FORCEINLINE ClientSlot &GetSlot(int index)
{
    ClientSlot *slots = reinterpret_cast<ClientSlot *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_ClientSlots_14180A080))));
    s64 slot = index == -1 ? s64(g_ClientSlots_14180A080->methods->GetActiveSlot(slots)) : s64(index);
    return slots[slot];
}
}

// @decomp va=0x140202530 symbol=ClientSlotValue_140202530 status=cleaned name=CEngineClient::vfunc_38 subsys=engine_core
extern "C" NOINLINE int ClientSlotValue_140202530(void *, int index)
{
    return GetSlot(index).state;
}

// @decomp va=0x140202680 symbol=ClientSlotValue_140202680 status=cleaned name=CEngineClient::vfunc_42 subsys=engine_core
extern "C" NOINLINE int ClientSlotValue_140202680(void *, int index)
{
    return GetSlot(index).first;
}

// @decomp va=0x1402026c0 symbol=ClientSlotValue_1402026C0 status=cleaned name=CEngineClient::vfunc_43 subsys=engine_core
extern "C" NOINLINE int ClientSlotValue_1402026C0(void *, int index)
{
    return GetSlot(index).second;
}

