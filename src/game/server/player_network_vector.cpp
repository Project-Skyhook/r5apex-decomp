// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Source
{
    byte pad[0x56c];
    float x, y, z;
};
struct Notify
{
    struct Methods
    {
        void (*Changed)(Notify*, float*);
    }* methods;
};
struct Destination
{
    byte pad[0x6584];
    u32 source;
    byte gap[8];
    Notify notify;
    float vector[3];
};
extern "C" Source* SetNetworkHandle_140E5B730(u32*, Source*);

template<ptrdiff_t Offset>
static FORCEINLINE void Set(float& field, float value)
{
    if (field != value)
    {
        auto* notify = reinterpret_cast<Notify*>(reinterpret_cast<byte*>(&field) - Offset);
        notify->methods->Changed(notify, &field);
        field = value;
    }
}
}

// @decomp va=0x140dc4700 symbol=CopyNetworkSourceAndVector_140DC4700 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CopyNetworkSourceAndVector_140DC4700(Destination* self, Source* source)
{
    SetNetworkHandle_140E5B730(&self->source, source);
    if (!source)
        return;
    float* values = self->vector;
    Set<8>(values[0], source->x);
    Set<12>(values[1], source->y);
    Set<16>(values[2], source->z);
}
