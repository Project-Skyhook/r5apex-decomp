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
    unsigned handle;
    byte pad0[0x118-0xc];
    unsigned parent;
    byte pad1[0x7f0-0x11c];
    unsigned movementFlags;
    byte pad2[0x1440-0x7f4];
    bool local;
    byte pad3[3];
    int mode;
    int unused;
    Vec startOrigin,endOrigin;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1474];
    bool physicsMovement;
    byte pad5[3];
    unsigned oldParent,oldFlags;
};
struct Globals { byte pad[0x10]; float time; };
struct Entry { Mover* entity; unsigned serial; byte pad[20]; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    extern Entry g_Entities_141F33F58[];
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
    void SetParent_14061AE90(Mover*,Mover*,int,int);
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
static FORCEINLINE Mover* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_141F33F58[u16(handle)];
    return entry.serial == handle>>16 ? entry.entity : nullptr;
}
static FORCEINLINE void Copy(Vec& dest,const Vec& source)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(source.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(source.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(source.z);
}
}

// @decomp va=0x140890140 symbol=MoveScriptMover_140890140 status=cleaned name=MoveScriptMover subsys=client_entities
extern "C" void MoveScriptMover_140890140(Mover* self,const Vec* destination,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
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

    self->mode = 2;
    Copy(self->startOrigin,*self->table->GetOrigin(self));
    Globals* globals = g_Globals_14171F448;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    Copy(self->endOrigin,*destination);
    self->oldFlags = self->movementFlags;
    self->lead = lead;
    static_cast<volatile Mover*>(self)->tail = tail;
    const unsigned handle = static_cast<volatile Mover*>(self)->parent;
    unsigned previous = ~0u;
    if (handle != previous)
    {
        const auto& entry = g_Entities_141F33F58[u16(handle)];
        auto* parent = entry.serial == handle>>16 ? entry.entity : nullptr;
        _ReadWriteBarrier();
        if (parent)
            previous = parent->handle;
    }
    self->oldParent = previous;
    SetParent_14061AE90(self,nullptr,0,0);
    RefreshEntityMode_14088E9C0(self);
}
