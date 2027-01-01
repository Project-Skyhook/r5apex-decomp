// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"

namespace
{
struct Player
{
    byte reserved[0x5f08];
    const byte* data;
};
struct Entity
{
    byte reserved[0x3a4];
    int kind;
};
struct Clock
{
    struct Methods
    {
        void* reserved;
        float (*Time)(Clock*);
    }* methods;
};
}

extern "C" u8 g_SourceType_142895798;
extern "C" u8 g_TargetType_142889978;
extern "C" u32 g_TimeOffset_142387BA0;
extern "C" void* DynamicCast_14119FA5C(void*, int, void*, void*, int);

// @decomp va=0x140bf28c0 symbol=CheckServerTime_140BF28C0 status=cleaned name=CheckServerTime subsys=particles
extern "C" DECOMP_NOINLINE bool CheckServerTime_140BF28C0(Player* self, Entity* other)
{
    if (other->kind == 17)
    {
        void* objectInput = DynamicCast_14119FA5C(other, 0, &g_SourceType_142895798, &g_TargetType_142889978, 0);
        Clock* object = PointerOps::ThroughSimd(static_cast<Clock*>(objectInput));
        if (object)
        {
            const byte* data = self->data;
            const u32 offset = g_TimeOffset_142387BA0;
            float limit = *reinterpret_cast<const float*>(data + offset);
            if (object->methods->Time(PointerOps::ThroughCarry(object)) < limit)
                return false;
        }
    }
    return true;
}
