// @decomp-flags /fp:precise
// Server networked record reset and apply helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkRecord
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

struct State
{
    bool suppress;
    u8* owner;
    u8 enabled;
    int id;
    float value;
    int mode;
    int reserved;
    float a, b, c;

    template<typename T>
    FORCEINLINE void Set(T& field, T next)
    {
        if (field != next)
        {
            if (!suppress && owner)
                NetworkStateChanged(owner);
            field = next;
        }
    }
};

struct Data
{
    int id, mode;
    float value;
    float a, b, c;
    bool enabled;
};
}
using namespace NetworkRecord;

// @decomp va=0x140c2f060 symbol=ResetNetworkRecord_140C2F060 status=cleaned name=ResetNetworkRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetNetworkRecord_140C2F060(State* state)
{
    state->id = 0;
    state->Set(state->enabled, u8(0));
    state->Set(state->c, 0.0f);
    state->Set(state->a, 0.0f);
    state->Set(state->b, 0.0f);
    state->Set(state->mode, 0);
    state->Set(state->value, 0.0f);
    state->reserved = 0;
}

// @decomp va=0x140de48c0 symbol=ApplyNetworkRecord_140DE48C0 status=cleaned name=ApplyNetworkRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyNetworkRecord_140DE48C0(const Data* data, State* state)
{
    state->id = data->id;
    state->Set(state->mode, data->mode);
    state->Set(state->value, data->value);
    state->Set(state->a, data->a);
    state->Set(state->b, data->b);
    state->Set(state->c, data->c);
    if (data->enabled)
        state->Set(state->enabled, u8(1));
    else
        state->Set(state->enabled, u8(0));
}
