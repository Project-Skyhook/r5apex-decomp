// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Client entity networked float reader (wave 6J).
#include "tier0/platform.h"

namespace AgW6jNetFloat
{
struct Definition
{
    const char* name;
    int group;
    int type;
    int index;
    int timeIndex;
    float low, high;
    u8 pad20[0x18];
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x750 / 8];
        u16 (*GetShort)(Entity*, int);
        int (*GetInt)(Entity*, int);
        float (*GetFloat)(Entity*, int);
    }* methods;
};

struct Globals
{
    u8 reserved[0x10];
    float time;
};

extern "C"
{
    extern Globals* g_globals_14171F448;
    float Interpolate_140889800(const Definition*, int, int, float, float);
    extern Definition g_definitions_1685A01A0[];
    void ScriptError_1408DDB70(const char*, ...);
}
} // namespace AgW6jNetFloat

using namespace AgW6jNetFloat;

// @decomp va=0x1408899d0 symbol=GetClientNetFloat_8899D0 status=cleaned name=sub_1408899d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetClientNetFloat_8899D0(Entity* entity, const char* name, int id, float* out)
{
    const Definition& def = g_definitions_1685A01A0[id];
    switch (def.type)
    {
    case 4:
        *out = ((def.high - def.low) / 1023.0f) * entity->methods->GetShort(entity, def.index) + def.low;
        return true;
    case 5:
        *out = Interpolate_140889800(&def, entity->methods->GetShort(entity, def.index), entity->methods->GetShort(entity, def.index + 1), entity->methods->GetFloat(entity, def.timeIndex), g_globals_14171F448->time);
        return true;
    default:
        ScriptError_1408DDB70("Network var \"%s\" is not a float", name);
        return false;
    }
}
