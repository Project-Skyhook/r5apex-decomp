// @decomp-ltcg
#include <string.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct FieldData
{
    byte pad[0x20];
    u32 value;
    byte pad24[0x1c];
    int element;
};
struct State
{
    byte pad[0x0c];
    float value;
    int reserved;
    int index;
};
struct Owner
{
    byte pad[0xa00];
    State state;
    u32* values;
};
struct Globals
{
    byte pad[0x2c];
    float scale;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" u8 g_Field_14D47521F;
extern "C" bool g_SnapshotValid_168590B18[4];
extern "C" State g_Snapshot_1681A0F30[4];
}

// @decomp va=0x1406cd120 symbol=RecvSnapshot_1406CD120 status=cleaned name=RecvSnapshot subsys=client_entities
extern "C" DECOMP_NOINLINE void RecvSnapshot_1406CD120(const FieldData* data, Owner* owner, u32* out)
{
    State* state = owner ? &owner->state : nullptr;
    int index = state->index;
    if (unsigned(index) <= 3)
    {
        if (g_Field_14D47521F && g_Globals_14171F448->scale > 1.0f)
        {
            if (!g_SnapshotValid_168590B18[index])
            {
                memcpy(&g_Snapshot_1681A0F30[index], state, sizeof(State));
                g_SnapshotValid_168590B18[index] = true;
            }
        }
        else
            g_SnapshotValid_168590B18[index] = false;
    }
    *out = data->value;
}

// @decomp va=0x1406cd110 symbol=EntityQuery_1406CD110 status=cleaned name=EntityQuery_1406CD110 subsys=client_entities
extern "C" DECOMP_NOINLINE float EntityQuery_1406CD110(Owner* owner)
{
    return owner->state.value;
}

// @decomp va=0x1406cd1c0 symbol=RecvArrayValue_1406CD1C0 status=cleaned name=RecvArrayValue subsys=client_entities
extern "C" DECOMP_NOINLINE void RecvArrayValue_1406CD1C0(const FieldData* data, void*, Owner* owner)
{
    owner->values[data->element] = data->value;
}
