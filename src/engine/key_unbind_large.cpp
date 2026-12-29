// Source Engine: Unbinds matching key bindings from the input command handler.
#include "tier0/platform.h"

struct UnbindArgs
{
    u8 pad[4];
    int count;
    u8 storage[0x408];
    const char* argv[64];

    const char* arg(int i) const
    {
        if (i < 0 || i >= count)
            return "";
        return argv[i];
    }
};

struct BindingInput
{
    struct Methods
    {
        void* pad[26];
        int (*getKey)(BindingInput*, const char*);
    }* methods;
};
extern "C" BindingInput* g_input_14D40B380;
extern "C" void SetBinding_1402405C0(int, const char*, int);

// @decomp va=0x140240810 symbol=UnbindKeys_140240810 status=cleaned name=UnbindKeys subsys=engine_core
extern "C" DECOMP_NOINLINE void UnbindKeys_140240810(const UnbindArgs* args)
{
    int count = args->count;
    if (count < 2)
        return;
    for (int i = 1; i < count; ++i)
    {
        const char* name = args->arg(i);
        auto* input = g_input_14D40B380;
        int key = input->methods->getKey(input, name);
        for (int slot = 0; slot != 2; ++slot)
        {
            if (key != -1 && key != 0x46)
                SetBinding_1402405C0(key, "", slot);
        }
    }
}
