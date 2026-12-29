// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: DisableSentry implementation.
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
extern "C" void SentryLowerThink_14103B350(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);
extern "C" float g_SentryDelay_14172BC60;
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

extern "C" void EmptyThink_1401B3280(byte*);
extern "C" void UpdateTransform_140D00790(byte*);
extern "C" void ResetSentry_140E8F860(byte*, int);
extern "C" void SetEnemy_140EA3E40(byte*, byte*, bool);

// @decomp va=0x14103ccf0 symbol=DisableSentry_14103CCF0 status=cleaned name=DisableSentry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DisableSentry_14103CCF0(byte* self)
{
    Field<volatile byte>(self, 0x6669) = 0;
    int flags = Field<volatile int>(self, 0x234) | 0x8000;
    if (Field<int>(self, 0x234) != flags)
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(self, 0), 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    if (Field<int>(self, 0x6654) == 1)
        Field<Think>(self, 0x38) = EmptyThink_1401B3280;
    else
    {
        if (byte(Field<u32>(self, 0x230) >> 11) & 1)
            UpdateTransform_140D00790(self);
        float pitch = Field<volatile float>(self, 0x45c);
        Field<volatile float>(self, 0x6684) = pitch;
        Field<volatile float>(self, 0x6688) = Field<volatile float>(self, 0x460);
        Field<volatile float>(self, 0x668c) = Field<volatile float>(self, 0x464);
        Field<volatile float>(self, 0x6690) = pitch;
        Field<volatile float>(self, 0x6694) = Field<volatile float>(self, 0x6688);
        Field<volatile float>(self, 0x6698) = Field<volatile float>(self, 0x668c);
        ResetSentry_140E8F860(self, 1);
        Field<Think>(self, 0x38) = SentryLowerThink_14103B350;
        SetSentryState_14103CE20(self, 4);
    }
    SetEnemy_140EA3E40(self, nullptr, true);
    SetNextThink_140B5CEC0(self, g_SentryDelay_14172BC60 + g_ThinkGlobals_14D4EC368->time, nullptr);
}
