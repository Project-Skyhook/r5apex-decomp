// Server script entity and global networked integer and float readers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerNetworkVariables
{
struct Definition
{
    const char* name;
    int group;
    int type;
    int index;
    int flags;
    float low, high;
};

struct Values
{
    u8 reserved[0x38];
    u16 shorts[32];
    int integers[36];
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x8d0 / 8];
        u16 (*GetShort)(Entity*, int);
        int (*GetInt)(Entity*, int);
    }* methods;
};

extern Definition g_definitions[]; // 0x169509820
extern Values g_values[]; // 0x1695091f0
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerNetworkVariables;

// @decomp va=0x140c18ea0 symbol=GetEntityNetInt_140C18EA0 status=cleaned name=GetEntityNetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetEntityNetInt_140C18EA0(Entity* entity, const char* name, int id, int* out)
{
    switch (g_definitions[id].type)
    {
    case 1:
        *out = entity->methods->GetShort(entity, g_definitions[id].index);
        if (*out >= 512)
            *out -= 1024;
        return true;
    case 2:
        *out = entity->methods->GetShort(entity, g_definitions[id].index);
        return true;
    case 3:
        *out = entity->methods->GetInt(entity, g_definitions[id].index);
        return true;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not an int", name);
        return false;
    }
}

// @decomp va=0x140c19070 symbol=GetGlobalNetInt_140C19070 status=cleaned name=GetGlobalNetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetGlobalNetInt_140C19070(const char* name, int id, int* out)
{
    const Values& values = g_values[g_definitions[id].group];
    switch (g_definitions[id].type)
    {
    case 1:
        *out = values.shorts[g_definitions[id].index];
        if (*out >= 512)
            *out -= 1024;
        return true;
    case 2:
        *out = values.shorts[g_definitions[id].index];
        return true;
    case 3:
        *out = values.integers[g_definitions[id].index];
        return true;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not an int", name);
        return false;
    }
}

// @decomp va=0x140c19110 symbol=GetGlobalNetFloat_140C19110 status=cleaned name=GetGlobalNetFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetGlobalNetFloat_140C19110(const char* name, int id, float* out)
{
    const Values& values = g_values[g_definitions[id].group];
    switch (g_definitions[id].type)
    {
    case 4:
        *out = values.shorts[g_definitions[id].index] * ((g_definitions[id].high - g_definitions[id].low) / 1023.0f) + g_definitions[id].low;
        return true;
    case 5:
        *out = float(values.shorts[g_definitions[id].index]);
        return true;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not a float", name);
        return false;
    }
}
