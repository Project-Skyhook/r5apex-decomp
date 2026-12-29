// Server: writes a cached 3D vector field.
#include "tier0/platform.h"

namespace
{
#pragma pack(push, 4)
struct CachedVector
{
    byte base[0x9c];
    volatile u64 ids[2];
    int count;
    volatile float time;
    int flags;
    float cached[3];
    int index;
    bool valid;
    byte pad[0xe0 - 0xc9];
    unsigned value[3];
};
#pragma pack(pop)
}

// @decomp va=0x140c96870 symbol=SetVector_140C96870 status=cleaned name=SetVector subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetVector_140C96870(CachedVector* self, const unsigned* value, bool reset)
{
    self->value[0] = value[0];
    self->value[1] = value[1];
    self->value[2] = value[2];
    if (reset)
    {
        self->ids[0] = -1;
        self->ids[1] = -1;
        self->count = 0;
        self->time = -1.0f;
        self->flags = 0;
        volatile union { unsigned bits; float value; } invalid;
        invalid.bits = 0x7fc00000;
        self->cached[0] = self->cached[1] = self->cached[2] = invalid.value;
        self->index = 0;
        self->valid = false;
    }
}


