// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Layer { u64 reserved; u8* owner; int index; u32 pad; };
struct Owner { byte pad[0x1308]; Layer layers[8]; };
extern "C" u8* g_Epsilon_1422E4A68;
extern "C" void Invalidate_1407D7E40(u8*, unsigned);
}

// @decomp va=0x1407c1120 symbol=SetClientLayerWeight_1407C1120 status=cleaned name=SetClientLayerWeight subsys=animation
extern "C" DECOMP_NOINLINE void SetClientLayerWeight_1407C1120(Owner* self, int index, float value)
{
    auto& slot = self->layers[index];
    auto& weight = reinterpret_cast<float*>(slot.owner + 0x1478)[slot.index];
    float delta = weight - value;

    if (*reinterpret_cast<float*>(g_Epsilon_1422E4A68 + 0x68) > float(fabs(double(delta))))
        return;
    weight = value;
    auto* owner = self->layers[index].owner;
    if (!owner[0xee8])
        Invalidate_1407D7E40(owner, 8);
}
