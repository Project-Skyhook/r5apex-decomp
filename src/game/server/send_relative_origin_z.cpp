// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <stdlib.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerCell
{
struct State
{
    byte reserved[4];
    bool valid;
    byte gap[0xc4 - 5];
    float origin[3];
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
    byte reserved[0x540 - 0x309];
    volatile int width;
    int unused;
    int cell[3];
    float origin[3];
};
extern bool g_Enabled_14D4EBF4C;
extern Provider* g_Provider_14238DC98;
extern void Update_140D03560(Entity*, State*);

static FORCEINLINE float Relative(int index, int width, float position)
{
    int distance = abs(_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) * width - 65536);
    float relative = position < 0 ? float(distance) + position : position - float(distance);
    if (relative < 0)
        return 0.0f;
    return float(width) < relative ? float(width) : relative;
}

static FORCEINLINE void EncodeZ(Entity* entity, float* out)
{
    const float* origin;
    int z;
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (byte(entity->flags >> 2) & 1))
    {
        State* state;
        if (!g_Provider_14238DC98)
            state = nullptr;
        else
            state = g_Provider_14238DC98->Get();
        Update_140D03560(entity, state);

        z = state->cell[2];
        origin = state->origin;
        if (state->valid)
            goto encode;
    }

    z = entity->cell[2];
    origin = entity->origin;
encode:
    int width = entity->width;
    out[0] = Relative(z, width, origin[2]);
}
}
using namespace ServerCell;

// @decomp va=0x140ce0d10 size=229 symbol=SendRelativeOrigin_140CE0D10 status=cleaned name=sub_140ce0d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendRelativeOrigin_140CE0D10(void*, Entity* entity, const void*, float* out)
{
    EncodeZ(entity, out);
}
