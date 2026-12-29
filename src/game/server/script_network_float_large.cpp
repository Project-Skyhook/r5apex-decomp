// Server script entity networked float reader.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerFloatVariables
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
    }* methods;
};

struct Globals
{
    u8 reserved[0x10];
    float time;
};

extern Globals* g_globals; // 0x14d4ec368
extern "C" float Interpolate_140C18D80(const Definition*, int, int, float, float);
extern Definition g_definitions[]; // 0x169509820
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerFloatVariables;

// @decomp va=0x140c18f50 symbol=GetEntityNetFloat_140C18F50 status=cleaned name=GetEntityNetFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetEntityNetFloat_140C18F50(Entity* entity, const char* name, int id, float* out)
{
    const Definition& def = g_definitions[id];
    switch (def.type)
    {
    case 4:
        *out = ((def.high - def.low) / 1023.0f) * entity->methods->GetShort(entity, def.index) + def.low;
        return true;
    case 5:
    {
        *out = Interpolate_140C18D80(&def, entity->methods->GetShort(entity, def.index), entity->methods->GetShort(entity, def.index + 1), entity->methods->GetFloat(entity, def.timeIndex), g_globals->time);
        return true;
    }
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not a float", name);
        return false;
    }
}
