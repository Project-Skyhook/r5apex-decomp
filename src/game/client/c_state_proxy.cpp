// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" u8* g_State_168160A78;
extern "C" void SetFloatResult_1406E7A50(void*, float);

// @decomp va=0x14073d750 symbol=BindInverseState_14073D750 status=cleaned name=BindInverseState subsys=client_entities
extern "C" DECOMP_NOINLINE void BindInverseState_14073D750(void* self)
{
    int bit = *reinterpret_cast<int*>(g_State_168160A78 + 0xa34) & 1;
    float value = float(bit);
    SetFloatResult_1406E7A50(self, value == 0.0f ? 1.0f : 0.0f);
}
