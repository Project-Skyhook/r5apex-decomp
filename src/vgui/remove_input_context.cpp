#include "tier0/platform.h"

namespace
{
struct InputStack
{
    void* vtable;
    void** contexts;
    char storage[16];
    int count;
};
}

extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void UpdateInputContext_14039E860(InputStack*);

// @decomp va=0x14039e690 symbol=RemoveInputContext_14039E690 status=cleaned name=RemoveInputContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RemoveInputContext_14039E690(InputStack* stack, void** handle)
{
    int index = 0;
    int count = stack->count;
    if (!count)
        return;

    void* target = *handle;
    while (index != count)
    {
        void* context = stack->contexts[index];
        if (context == target)
        {
            Delete_14117FCF0(context, 16);
            int j = index;
            int last = count - 1;
            *handle = nullptr;
            for (; j != last; ++j)
                stack->contexts[j] = stack->contexts[j + 1];
            --stack->count;
            UpdateInputContext_14039E860(stack);
            return;
        }
        ++index;
    }
}
