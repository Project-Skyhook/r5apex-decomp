// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"

namespace
{
struct Clock
{
    struct Methods
    {
        void* reserved;
        float (*Time)(Clock*);
    }* methods;
};
}

extern "C" u8 g_SourceType_142888A58;
extern "C" u8 g_TargetType_142889978;
extern "C" u32 g_TimeOffset_142387BA0;
extern "C" void* DynamicCast_14119FA5C(void*, int, void*, void*, int);

// @decomp va=0x140868150 symbol=CheckClientTime_140868150 status=cleaned name=CheckClientTime subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckClientTime_140868150(u8* self, u8* other)
{
    if (*reinterpret_cast<int*>(other + 0x4d8) == 17)
    {
        void* objectInput = DynamicCast_14119FA5C(other, 0, &g_SourceType_142888A58, &g_TargetType_142889978, 0);
        Clock* object = PointerOps::ThroughSimd(static_cast<Clock*>(objectInput));
        if (object)
        {
            u8* data = *reinterpret_cast<u8**>(self + 0x2240);
            const u32 offset = g_TimeOffset_142387BA0;
            float limit = *reinterpret_cast<float*>(data + offset);
            if (object->methods->Time(PointerOps::ThroughCarry(object)) < limit)
                return false;
        }
    }
    return true;
}
