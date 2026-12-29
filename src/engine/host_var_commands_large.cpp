// @decomp-flags /fp:precise
// Source Engine: Console commands for incrementing and multiplying ConVar values within clamped bounds.
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct CommandArgs
{
    int pad;
    int count;
    u8 storage[0x408];
    const char* values[64];

    const char* arg(int i) const { return i >= count ? "" : values[i]; }
};
struct ConsoleVariable
{
    u8 pad[0x48];
    ConsoleVariable* parent;
    u8 reserved[0x18];
    float value;
};
struct CvarRegistry
{
    struct Methods
    {
        void* pad[16];
        ConsoleVariable* (*find)(CvarRegistry*, const char*);
    }* methods;
};
}

extern "C" CvarRegistry* g_cvars_14D40B348;
extern "C" char* FormatTemp_140210860(const char*, ...);
extern "C" void AddText_14020D370(int, const char*, int);

// @decomp va=0x14023d3d0 symbol=IncrementVar_14023D3D0 status=cleaned name=IncrementVar_14023D3D0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IncrementVar_14023D3D0(const CommandArgs* args)
{
    if (args->count != 5)
        return;
    const char* name = args->arg(1);
    if (!name)
        return;
    auto* var = g_cvars_14D40B348->methods->find(g_cvars_14D40B348, name);
    if (!var)
        return;
    float current = var->parent->value;
    float low = float(atof(args->arg(2)));
    float high = float(atof(args->arg(3)));
    float step = float(atof(args->arg(4)));
    float value = current + step;
    if (value > high)
        value = low;
    else if (value < low)
        value = high;
    AddText_14020D370(0, FormatTemp_140210860("%s %f", name, value), 0);
}

// @decomp va=0x14023d4f0 symbol=MultiplyVar_14023D4F0 status=cleaned name=MultiplyVar_14023D4F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void MultiplyVar_14023D4F0(const CommandArgs* args)
{
    if (args->count != 5)
        return;
    const char* name = args->arg(1);
    if (!name)
        return;
    auto* var = g_cvars_14D40B348->methods->find(g_cvars_14D40B348, name);
    if (!var)
        return;
    float current = var->parent->value;
    float low = float(atof(args->arg(2)));
    float high = float(atof(args->arg(3)));
    float step = float(atof(args->arg(4)));
    float value = current * step;
    if (value > high)
        value = high;
    else if (value < low)
        value = low;
    AddText_14020D370(0, FormatTemp_140210860("%s %f", name, value), 0);
}
