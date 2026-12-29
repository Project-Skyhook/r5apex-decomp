// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec { float x,y,z; };
struct Mover
{
    struct Table
    {
        void* reserved[8];
        const Vec* (*GetOrigin)(Mover*);
    }* table;
    byte pad0[0x158-8];
    Vec origin;
    byte pad2[0x1440-0x164];
    bool local;
    byte pad3[3];
    int mode;
    bool directOrigin;
    byte gap[3];
    Vec startOrigin,endOrigin;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1474];
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static DECOMP_NOINLINE bool IsFinite_1401F9060(const Vec* point)
{
    volatile float value;
    value = point->x;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->y;
    if ((reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) == 0x7f800000u)
        return false;
    value = point->z;
    return (reinterpret_cast<const volatile unsigned&>(value) & 0x7f800000u) != 0x7f800000u;
}
static FORCEINLINE void Copy(Vec& dest,const Vec& source)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(source.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(source.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(source.z);
}
}

// @decomp va=0x14088ff10 symbol=MoveScriptMoverLocal_14088FF10 status=matched name=MoveScriptMoverLocal subsys=client_entities
extern "C" void MoveScriptMoverLocal_14088FF10(Mover* self,const Vec* destination,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    if (!self->local)
    {
        Warning_1408DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    if (!ValidTimes_14088FDD0(duration,lead,tail))
        return;
    if (!IsFinite_1401F9060(destination))
    {
        Warning_1408DDB70("Destination isn't finite (%g, %g, %g)\n",
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }
    constexpr float low = -131072.0f, high = 131072.0f;
    if (!IsFinite_1401F9060(destination) ||
        !(destination->x >= low) || !(high >= destination->x) ||
        !(destination->y >= low) || !(high >= destination->y) ||
        !(destination->z >= low) || !(high >= destination->z))
    {
        Warning_1408DDB70("Destination is outside max range of %g (%g, %g, %g)\n",65536.0,
                         static_cast<double>(destination->x),static_cast<double>(destination->y),static_cast<double>(destination->z));
        return;
    }

    const auto direct = self->directOrigin;
    self->mode = 1;
    float z;
    if (direct)
    {
        reinterpret_cast<u32&>(self->startOrigin.x) = reinterpret_cast<const u32&>(self->origin.x);
        reinterpret_cast<u32&>(self->startOrigin.y) = reinterpret_cast<const u32&>(self->origin.y);
        _ReadWriteBarrier();
        z = self->origin.z;
    }
    else
    {
        const auto* origin = self->table->GetOrigin(self);
        reinterpret_cast<u32&>(self->startOrigin.x) = reinterpret_cast<const u32&>(origin->x);
        reinterpret_cast<u32&>(self->startOrigin.y) = reinterpret_cast<const u32&>(origin->y);
        z = origin->z;
    }
    static_cast<volatile Vec&>(self->startOrigin).z = z;
    _ReadWriteBarrier();
    Globals* globals = g_Globals_14171F448;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    Copy(self->endOrigin,*destination);
    self->lead = lead;
    self->tail = tail;
    RefreshEntityMode_14088E9C0(self);
}
