// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: FinishSentryThink implementation.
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

struct SentryCallbacks
{
    void* slots[0x8b0 / 8];
    bool (*Done)(byte*);
};
extern "C" void Advance_140B466F0(byte*);
extern "C" void SentryUpdate_14103AD00(byte*);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Finish_140B4E700(byte*);

// @decomp va=0x14103c820 symbol=FinishSentryThink_14103C820 status=cleaned name=FinishSentryThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FinishSentryThink_14103C820(byte* self)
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
    if (Field<SentryCallbacks*>(self, 0)->Done(self))
    {
        if (Field<float>(self, 0xff4) != 0.f)
        {
            MarkChanged(self);
            Field<float>(self, 0xff4) = 0.f;
        }
        StopSequence_140CCCCA0(self);
        Finish_140B4E700(self);
        Field<Think>(self, 0x38) = nullptr;
    }
}
