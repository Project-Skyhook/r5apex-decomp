// @decomp-flags /d2Loop1
#include <stddef.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Edicts
{
    byte pad[0x40];
    volatile short flags[65536];
};
struct Globals
{
    byte pad[0x78];
    Edicts* edicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void ResetAnimationLayer_140F7B650(void*, int);
struct Entity
{
    byte pad[0x58];
    short index;
    byte pad5a[0x6138 - 0x5a];
    volatile float values[6][8];
    unsigned mask;
    byte pad61fc[0x7238 - 0x61fc];
    void* slots;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
}

static FORCEINLINE void ClearValue(Entity* self, volatile float* first, size_t offset)
{
    self->Changed();
    auto* address = reinterpret_cast<volatile byte*>(first) + offset;
    *reinterpret_cast<volatile float*>(address) = 0.0f;
}

template<int Column>
static FORCEINLINE void ResetSlot(Entity* self, size_t offset, int i)
{
    ClearValue(self, &self->values[0][Column], offset);
    ClearValue(self, &self->values[1][Column], offset);
    ClearValue(self, &self->values[2][Column], offset);
    ClearValue(self, &self->values[3][Column], offset);
    self->Changed();
    self->mask &= ~(1 << i);
    // Publish the mask change before updating the remaining network fields.
    _ReadWriteBarrier();
    ClearValue(self, &self->values[4][Column], offset);
    ClearValue(self, &self->values[5][Column], offset);
}

// @decomp va=0x140bfbca0 symbol=ResetAnimationSlots_140BFBCA0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ResetAnimationSlots_140BFBCA0(Entity* self)
{
    void* controller = self->slots;
    for (int i = 0; i < 9; ++i)
        ResetAnimationLayer_140F7B650(controller, i);

    s64 offset = 0;
    int i = 0;
    for (size_t n = 4; n; --n, i += 2, offset += 8)
    {
        ResetSlot<0>(self, offset, i);
        ResetSlot<1>(self, offset, i + 1);
    }
}
