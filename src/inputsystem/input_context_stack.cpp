#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct InputContext
{
    void* cursor;
    u8 active;
    u8 showCursor;
    u8 enabled;
};
struct InputStack
{
    void* methods;
    InputContext** entries;
    byte reserved[0x10];
    s32 count;
};
struct InputSystem
{
    struct Methods
    {
        void* reserved[0x118 / sizeof(void*)];
        void (*setCursor)(InputSystem*, void*);
        void* padding;
        void (*enable)(InputSystem*);
        void (*disable)(InputSystem*);
    }* methods;
};
extern "C" InputSystem* g_InputSystem_14D40B380;
}

// @decomp va=0x14039e860 symbol=ActivateTopInputContext_14039E860 status=cleaned name=ActivateTopInputContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ActivateTopInputContext_14039E860(InputStack* stack)
{
    const s32 count = stack->count;
    s64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count));
    while (--index >= 0)
    {
        auto* entries = PointerOps::ThroughSimd(static_cast<volatile InputStack*>(stack)->entries);
        auto* context = entries[index];
        if (!context->active)
            continue;

        const u8 showCursor = context->showCursor;
        auto* input = g_InputSystem_14D40B380;
        const auto* initialMethods = input->methods;
        void* cursor;
        if (!showCursor)
            cursor = nullptr;
        else
            cursor = context->cursor;
        initialMethods->setCursor(input, cursor);

        const u8 enabled = context->enabled;
        input = g_InputSystem_14D40B380;
        const auto* methods = input->methods;
        if (enabled)
            return methods->enable(input);
        return methods->disable(input);
    }
}
