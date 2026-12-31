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

struct Entity
{
    struct Methods
    {
        void* reserved[0x8d0 / 8];
        u16 (*GetShort)(Entity*, int);
        int (*GetInt)(Entity*, int);
        void* reserved8e0[3];
        void (*SetShort)(Entity*, int, u16);
        void (*SetInt)(Entity*, int, int);
    }* methods;
};

extern "C" Definition g_Definitions_169509820[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerNetworkVariables;

// @decomp va=0x140c191c0 symbol=SetIndexedValue_140C191C0 status=cleaned name=SetEntityNetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SetIndexedValue_140C191C0(Entity* entity, const char* name, int id, int value)
{
    if (g_Definitions_169509820[id].type == 3)
    {
        entity->methods->SetInt(entity, g_Definitions_169509820[id].index, value);
        goto accept;
    }
    int low, high;
    switch (g_Definitions_169509820[id].type)
    {
    case 1:
        low = -512;
        high = 511;
        break;
    case 2:
        low = 0;
        high = 1023;
        break;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not an int", name);
        return false;
    }
    if (value < low || value > high)
    {
        ScriptError_1408DDB70("Value %d for \"%s\" must be between %d and %d", value, name, low, high);
        return false;
    }
    entity->methods->SetShort(entity, g_Definitions_169509820[id].index, value & 1023);
accept:
    return true;
}
