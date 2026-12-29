// Server variant value setter helper.
#include "tier0/platform.h"

namespace
{
struct Variant
{
    union
    {
        bool boolean;
        int integer;
        const char* string;
        float vector[3];
    };
    int handle;
    int type;
};

struct Entity
{
    u8 pad[8];
    int handle;
};
}

// @decomp va=0x140d0f4c0 symbol=Variant_SetValue_140D0F4C0 status=cleaned name=Variant_SetValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void Variant_SetValue_140D0F4C0(Variant* out, const void* data, int field)
{
    switch (field)
    {
    case 5:
        out->boolean = *static_cast<const bool*>(data);
        break;
    case 7:
        out->integer = *static_cast<const char*>(data);
        break;
    case 6:
        out->integer = *static_cast<const short*>(data);
        break;
    case 0:
    case 4:
    case 8:
        out->integer = *static_cast<const int*>(data);
        break;
    case 1:
        out->string = *static_cast<const char* const*>(data);
        break;
    case 2:
    case 14:
        out->vector[0] = static_cast<const float*>(data)[0];
        out->vector[1] = static_cast<const float*>(data)[1];
        out->vector[2] = static_cast<const float*>(data)[2];
        break;
    case 12:
        out->handle = *static_cast<const int*>(data);
        break;
    case 11:
    {
        Entity* entity = *static_cast<Entity* const*>(data);
        out->handle = entity ? entity->handle : -1;
        break;
    }
    case 3:
    case 9:
    case 10:
    case 13:
        out->type = 0;
        out->integer = 0;
        break;
    default:
        __assume(0);
    }
}
