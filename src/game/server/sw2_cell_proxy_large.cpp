// Server send cell x, send cell y, and send cell z.
#include "tier0/platform.h"

namespace ServerCell
{
struct State
{
    byte reserved[4];
    bool valid;
    byte gap[0xd0 - 5];
    int cell[3];
};
struct Provider
{
    virtual void Reserved() = 0;
    virtual State* Get() = 0;
};
struct Entity
{
    byte base[0x22c];
    unsigned flags;
    byte gap[0x308 - 0x230];
    byte mode;
};
extern bool g_Enabled_14D4EBF4C;
extern Provider* g_Provider_14238DC98;
extern void Update_140D03560(Entity*, State*);

template<int axis>
static FORCEINLINE void Send(Entity* entity, const int* value, int* out)
{
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (byte(entity->flags >> 2) & 1))
    {
        State* state;
        if (!g_Provider_14238DC98)
            state = nullptr;
        else
            state = g_Provider_14238DC98->Get();
        Update_140D03560(entity, state);
        if (state->valid)
        {
            *out = state->cell[axis];
            return;
        }
    }
    *out = *value;
}
}
using namespace ServerCell;

// @decomp va=0x140ce0880 symbol=SendCellX_140CE0880 status=cleaned name=SendCellX subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellX_140CE0880(void*, Entity* entity, const int* value, int* out)
{
    Send<0>(entity, value, out);
}

// @decomp va=0x140ce0910 symbol=SendCellY_140CE0910 status=cleaned name=SendCellY subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellY_140CE0910(void*, Entity* entity, const int* value, int* out)
{
    Send<1>(entity, value, out);
}

// @decomp va=0x140ce09a0 symbol=SendCellZ_140CE09A0 status=cleaned name=SendCellZ subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendCellZ_140CE09A0(void*, Entity* entity, const int* value, int* out)
{
    Send<2>(entity, value, out);
}
