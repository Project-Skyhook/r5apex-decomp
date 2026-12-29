// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace ServerMeleeEvent
{
struct Event
{
    union { unsigned id; struct { u16 index, code; }; };
    const char* attachment;
    byte pad[8];
    unsigned flags;
};
struct Vector { float x, y, z; };
struct alignas(16) Matrix { float m[3][4]; };
extern "C" byte* g_Option_142348A28;
extern "C" int* g_Weapons_165E4B850;
extern "C" void Handle_14101F4F0(byte*, byte*);
extern "C" void Aim_140EA36B0(byte*, void*, Vector*, byte*, Vector*);
extern "C" void AIFire_14101FDC0(byte*, byte*, byte*, byte*);

// @decomp va=0x14101f6a0 symbol=MeleeEvent_14101F6A0 status=cleaned name=MeleeEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MeleeEvent_14101F6A0(byte* self, Event* event, byte* owner)
{
    using Check = bool (*)(byte*);
    using Lookup = int (*)(byte*, const char*);
    using Get = bool (*)(byte*, int, Matrix*);
    using Position = Vector* (*)(byte*, Vector*);
    using Target = void* (*)(byte*);
    byte* entity = Field<Check*>(owner, 0)[0x230/8](owner) ? owner : nullptr;
    unsigned id = event->flags & 0x400 ? event->code : event->id;
    if (id != 3002)
    {
        if (!(event->flags & 0x400))
            return;
        unsigned code;
        _addcarry_u32(0, event->code, 0, &code);
        if (!(event->flags & 1))
            return;
        if (code == 61)
        {
            if (Field<int>(g_Option_142348A28, 0x6c))
                return;
        }
        else if (event->code != 16)
            return;
        Handle_14101F4F0(self, owner);
        return;
    }

    Vector origin, direction;
    Matrix transform;
    if (Field<unsigned>(entity, 0x5bfc) & 0x1000000)
    {
        int index = g_Weapons_165E4B850[0x68c + s64(Field<int>(entity, 0x5b40))*0x784 + Field<int>(entity, 0x5df8)];
        if (Field<Get*>(entity, 0)[0x920/8](entity, index, &transform))
        {
            direction.x = transform.m[0][0];
            direction.y = transform.m[1][0];
            direction.z = transform.m[2][0];
            origin.x = transform.m[0][3];
            origin.y = transform.m[1][3];
            origin.z = transform.m[2][3];
        }
    }
    else
    {
        Lookup* methods = Field<Lookup*>(owner, 0);
        const char* attachment = event->attachment;
        byte* actor;
        int index;
        if (!attachment)
            goto missingAttachment;
        actor = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)owner));
        if (!*attachment)
            goto useOwnerPosition;
        index = methods[0x1b0/8](actor, attachment);
        if (index > 0 && Field<Get*>(owner, 0)[0x920/8](owner, index, &transform))
        {
            origin.x = transform.m[0][3];
            origin.y = transform.m[1][3];
            origin.z = transform.m[2][3];
        }
        else
        {
            methods = Field<Lookup*>(owner, 0);
        missingAttachment:
            actor = owner;
        useOwnerPosition:
            const Vector* __restrict point = reinterpret_cast<Position*>(methods)[0xa30/8](actor, &direction);
            float x = point->x, y = point->y, z = point->z;
            origin.x = x;
            origin.y = y;
            origin.z = z;
        }
        Aim_140EA36B0(entity, Field<Target*>(entity, 0)[0x3f8/8](entity), &origin, self, &direction);
    }
    AIFire_14101FDC0(self, reinterpret_cast<byte*>(&origin), reinterpret_cast<byte*>(&direction), nullptr);
}
}
