#include "tier0/platform.h"

extern "C" void Proxy_GetAmmo_14073D360(int*, int*, int*, int*);
extern "C" void Proxy_SetValue_1406E7A50(void*, float);

// @decomp va=0x14073d9e0 symbol=SetAmmoFraction_14073D9E0 status=cleaned name=SetAmmoFraction subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmmoFraction_14073D9E0(void* self, void*)
{
    int current, capacity;
    {
        int a, b, count, total;
        Proxy_GetAmmo_14073D360(&a, &b, &count, &total);
        current = count;
        capacity = total;
    }
    if (capacity)
        Proxy_SetValue_1406E7A50(self, static_cast<float>(current) / static_cast<float>(capacity));
    else
        Proxy_SetValue_1406E7A50(self, 0.0f);
}
