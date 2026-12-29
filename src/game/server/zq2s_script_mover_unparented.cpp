// Start a script mover in world space after validating its destination and timing.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Vector { float x, y, z; };
extern "C" bool sub_14088fdd0(float, float, float);
extern "C" bool VectorIsValid_1401F9060(const Vector&);
extern "C" const Vector& Entity_AbsOrigin(Mover*);
struct Entry { Mover* entity; u32 serial; byte pad[36]; };
extern "C" Entry g_entities_14241F1A8[];
struct Mover
{
    struct Methods
    {
        void* slots[0xf8 / 8];
        void (*SetParent)(Mover*, Mover*, int);
        void* slots2[(0x9c0 - 0x100) / 8];
        void (*Start)(Mover*);
    }* volatile methods;
    u32 handle;
    byte pad[0x58 - 12];
    short index;
    byte pad2[0x2fc - 0x5a];
    int attachment;
    byte pad3[16];
    volatile u32 parent;
    byte pad4[0x14dc - 0x314];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    Vector end;
    float startTime;
    float endTime, accel, decel;
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
    bool physics;
    volatile u32 oldParent;
    volatile int oldAttachment;

    Mover* GetParent() const
    {
        u32 value = parent;
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_entities_14241F1A8[u16(value)];
        Mover* ptr = entry.serial == value >> 16 ? entry.entity : nullptr;
        return reinterpret_cast<Mover*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(ptr))));
    }

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            _WriteBarrier();
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23150 symbol=MoveUnparented_140C23150 status=cleaned name=MoveUnparented subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveUnparented_140C23150(Mover* __restrict self, const Vector& dest, float duration, float accel, float decel)
{
    if (self->physics)
        return DevWarning_8ddb70("This function is not valid with physics-movement script movers.\n");
    if (!sub_14088fdd0(duration, accel, decel))
        return;
    if (!VectorIsValid_1401F9060(dest))
        return DevWarning_8ddb70("Destination isn't finite (%g, %g, %g)\n", dest.x, dest.y, dest.z);
    const float limit = 131072.0f;
    if (!(dest.x >= -limit && dest.x <= limit && dest.y >= -limit &&
          dest.y <= limit && dest.z >= -limit && dest.z <= limit))
        return DevWarning_8ddb70("Destination is outside max range of %g (%g, %g, %g)\n", 65536.0, dest.x, dest.y, dest.z);

    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 2)
    {
        self->Changed();
        self->moveMode = 2;
    }
    self->Set(self->start, Entity_AbsOrigin(self));
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    float endTime = g_globals_14D4EC368->time + duration;
    if (self->endTime != endTime)
    {
        self->Changed();
        self->endTime = endTime;
    }
    self->Set(self->end, dest);
    if (self->accel != accel)
    {
        self->Changed();
        self->accel = accel;
    }
    if (self->decel != decel)
    {
        self->Changed();
        self->decel = decel;
    }

    // Preserve the attachment and validated parent handle before detaching.
    self->oldAttachment = self->attachment;
    Mover* parent = self->GetParent();
    self->oldParent = parent ? parent->handle : ~0u;
    self->methods->SetParent(self, nullptr, -1);
    self->methods->Start(self);
}
