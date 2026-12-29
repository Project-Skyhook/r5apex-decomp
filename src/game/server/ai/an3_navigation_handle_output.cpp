// Server AI fire navigation handle output.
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
        struct { float x, y, z; } position;
    };
    int handle;
    int type;

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }

};

struct Entity
{
    u8 pad[8];
    int handle;
};
}

static DECOMP_NOINLINE void Variant_SetValue_140D0F4C0(Variant* out, const void* data, int field)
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

namespace
{
struct Output
{
    void* methods;
    Variant value;
};
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}

// @decomp va=0x140f35ad0 symbol=FireNavigationHandleOutput_140F35AD0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void FireNavigationHandleOutput_140F35AD0(Output* output, const unsigned* handle, Entity* activator, Entity* caller)
{
    output->value.type = 13;
    Variant_SetValue_140D0F4C0(&output->value, handle, 12);
    Fire_140D0D140(output, output->value, activator, caller, 0.0f);
}

