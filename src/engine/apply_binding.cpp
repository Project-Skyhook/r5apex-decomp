#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct InputLayer
{
    byte pad[0x3d1];
    byte active;
};
struct Binding
{
    struct Methods
    {
        void* slots[6];
        const char* (*GetName)(Binding*);
        void* pad[9];
        void (*Apply)(Binding*, int, int*, bool);
    }* methods;
};
extern "C" int g_LayerCount_1647B5698;
extern "C" InputLayer** g_Layers_1647B5680;
extern "C" bool CheckName_1407A1770(const char*);
}

// @decomp va=0x14020e950 symbol=ApplyBinding_14020E950 status=cleaned name=ApplyBinding subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyBinding_14020E950(int index, Binding* binding, int* value)
{
    bool active;
    if (g_LayerCount_1647B5698 <= 0)
        active = false;
    else
        active = g_Layers_1647B5680[g_LayerCount_1647B5698 - 1]->active != 0;

    bool enabled;
    if (*value != -1)
    {
        if (active)
        {
            const char* name = binding->methods->GetName(binding);
            if (name && *name != '+' && *name != '-' && CheckName_1407A1770(name))
                return;
        }
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(active)))
        {
            enabled = false;
            goto apply;
        }
    }
    enabled = true;

apply:
    binding->methods->Apply(binding, index, value, enabled);
}
