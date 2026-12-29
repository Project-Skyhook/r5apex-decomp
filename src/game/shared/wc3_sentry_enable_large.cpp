// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: EnableSentry implementation.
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
extern "C" void SentryThink_14103B470(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);
extern "C" float g_SentryDelay_14172BC60;
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

// @decomp va=0x14103cc50 symbol=EnableSentry_14103CC50 status=cleaned name=EnableSentry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EnableSentry_14103CC50(byte* self)
{
    Field<volatile byte>(self, 0x6669) = 1;
    int flags = Field<volatile int>(self, 0x234) & ~0x8000;
    if (Field<int>(self, 0x234) != flags)
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(self, 0), 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    int state = Field<int>(self, 0x6654);
    if (state == 1 || state == 4)
    {
        Field<Think>(self, 0x38) = SentryThink_14103B470;
        SetSentryState_14103CE20(self, 3);
    }
    SetNextThink_140B5CEC0(self, g_SentryDelay_14172BC60 + g_ThinkGlobals_14D4EC368->time, nullptr);
}
