// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float ReadMaterialParam_1406E76A0(void*);
extern "C" void SetProxyValue_1406E7A50(void*, float);

// @decomp va=0x14073a850 symbol=BindHealthProxy_14073A850 status=cleaned name=BindHealthProxy subsys=client_entities
extern "C" DECOMP_NOINLINE void BindHealthProxy_14073A850(u8* self, void* arg)
{
    if (!arg)
        return;
    using Query = u8* (*)(void*);
    u8* node = (*reinterpret_cast<Query**>(arg))[1](arg);
    u8* entity = (*reinterpret_cast<Query**>(node))[6](node);
    int maximum = *reinterpret_cast<int*>(entity + 0x510);
    float scale;
    if (!maximum)
        scale = 1.f;
    else
    {
        float fraction = float(*reinterpret_cast<int*>(entity + 0x3e0)) / float(maximum);
        scale = 0.f > fraction ? 0.f : (1.f < fraction ? 1.f : fraction);
    }
    float value = ReadMaterialParam_1406E76A0(self + 0x20);
    SetProxyValue_1406E7A50(self, value * scale);
}
