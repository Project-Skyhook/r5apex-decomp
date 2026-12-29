// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SentryLowerThink implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

using Think = void (*)(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

namespace SentryOutputs
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
extern void Fire_140D0D140(Output*, Variant, byte*, byte*, float);
}
using namespace SentryOutputs;

struct SentryCallbacks
{
    void* slots[0x8b0 / 8];
    bool (*Done)(byte*);
    void* other[(0xd30 - 0x8b8) / 8];
    void (*SetActivity)(byte*, int);
};
extern "C" void Advance_140B466F0(byte*);
extern "C" void SentryUpdate_14103AD00(byte*);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Finish_140B4E700(byte*);

extern "C" void EmptyThink_1401B3280(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);

// @decomp va=0x14103b350 symbol=SentryLowerThink_14103B350 status=cleaned name=SentryLowerThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SentryLowerThink_14103B350(byte* self)
{
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time, nullptr);
    if (self[0x5bfc] & 0x20)
        return;
    if (self[0xdc0])
        Advance_140B466F0(self);
    Method<Think>(self, 0x8a8)(self);
    Method<void (*)(byte*, byte*)>(self, 0x8f8)(self, self);
    if (Field<int>(self, 0x6654) == 6)
        return;
    SentryUpdate_14103AD00(self);
    if (Field<int>(self, 0xd04) != 0x101)
        return Field<SentryCallbacks*>(self, 0)->SetActivity(self, 0x101);
    if (Field<SentryCallbacks*>(self, 0)->Done(self))
    {
        Variant value;
        Fire_140D0D140(reinterpret_cast<Output*>(self + 0x66d0), value, nullptr, self, 0.f);
        self[0x6668] = 0;
        Field<SentryCallbacks*>(self, 0)->SetActivity(self, 2);
        Field<Think>(self, 0x38) = EmptyThink_1401B3280;
        SetSentryState_14103CE20(self, 1);
    }
}
