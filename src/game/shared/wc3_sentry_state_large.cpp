// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SetSentryState implementation.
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

// @decomp va=0x14103ce20 symbol=SetSentryState_14103CE20 status=cleaned name=SetSentryState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetSentryState_14103CE20(byte* self, int state)
{
    if (state == Field<int>(self, 0x6654))
        return;
    Variant value;
    Fire_140D0D140(reinterpret_cast<Output*>(self + 0x66f8), value, self, self, 0.f);
    if (Field<int>(self, 0x6654) != state)
    {
        MarkChanged(self);
        Field<int>(self, 0x6654) = state;
    }
    Field<bool>(self, 0x63f4) = state == 0 || state == 2 || state == 3;
}
