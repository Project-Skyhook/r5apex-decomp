// Server entity z-order and custom state range-checked setters.
#include "tier0/platform.h"

namespace
{
struct State
{
    virtual void Changed(void* field);
};

struct Entity
{
    u8 pad[0xa60];
    State state;
    u8 reserved[0x40];
    unsigned flags;
    unsigned zOrder;
    unsigned customState;
};


extern "C" void Warning_1408DDB70(const char*, ...);

template<int Offset>
static FORCEINLINE void Set(unsigned& field, unsigned value)
{
    if (field != value)
    {
        reinterpret_cast<State*>(reinterpret_cast<u8*>(&field) - Offset)->Changed(&field);
        field = value;
    }
}
}

// @decomp va=0x140d092a0 symbol=Entity_SetZOrder_140D092A0 status=cleaned name=Entity_SetZOrder subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetZOrder_140D092A0(Entity* self, unsigned value)
{

    Set<0x48>(self->flags, self->flags | 8);
    if (value <= 255)
        Set<76>(self->zOrder, value);
    else
        Warning_1408DDB70("zOrder(%d) must be in the interval [0, %d)", value, 256);
}

// @decomp va=0x140d09340 symbol=Entity_SetCustomState_140D09340 status=cleaned name=Entity_SetCustomState subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetCustomState_140D09340(Entity* self, unsigned value)
{

    Set<0x48>(self->flags, self->flags | 8);
    if (value <= 255)
        Set<80>(self->customState, value);
    else
        Warning_1408DDB70("customState(%d) must be in the interval [0, %d)", value, 256);
}
