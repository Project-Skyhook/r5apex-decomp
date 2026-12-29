// Server entity networked float property writer.
// @decomp-flags /fp:precise
#include <math.h>
#include "tier0/platform.h"

namespace ServerFloatWrite
{
struct Definition
{
    const char* name;
    int group;
    int type;
    int index;
    int timeIndex;
    float low, high;
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x8d0 / 8];
        u16 (*GetShort)(Entity*, int);
        int (*GetInt)(Entity*, int);
        float (*GetFloat)(Entity*, int);
        void* reserved8e8[2];
        void (*SetShort)(Entity*, int, u16);
        void (*SetInt)(Entity*, int, int);
        void (*SetFloat)(Entity*, int, float);
    }* methods;
};

struct Globals
{
    u8 reserved[0x10];
    float time;
};

extern Globals* g_globals; // 0x14d4ec368
extern Definition g_definitions[]; // 0x169509820
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerFloatWrite;


// @decomp va=0x140c19290 symbol=SetEntityNetFloat_140C19290 status=cleaned name=SetEntityNetFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SetEntityNetFloat_140C19290(Entity* entity, const char* name, int id, float value)
{
    switch (g_definitions[id].type)
    {
    case 4:
        break;
    case 5:
        if (float(fabs(double(entity->methods->GetFloat(entity, g_definitions[id].timeIndex)))) > g_globals->time)
            entity->methods->SetFloat(entity, g_definitions[id].timeIndex, 0.0f);
        break;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not a float", name);
        return false;
    }

    if (value < g_definitions[id].low || value > g_definitions[id].high)
    {
        ScriptError_1408DDB70("Value %g for \"%s\" must be between %g and %g", value, name, g_definitions[id].low, g_definitions[id].high);
        return false;
    }
    int encoded = int((1023.0f / (g_definitions[id].high - g_definitions[id].low)) * (value - g_definitions[id].low) + 0.5f);
    entity->methods->SetShort(entity, g_definitions[id].index, encoded);
    return true;
}
