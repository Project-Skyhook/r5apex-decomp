#include <intrin.h>
// @decomp-ltcg
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}
#include <cstring>

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        std::memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}

namespace
{
struct Input
{
    Entity* activator;
    Entity* caller;
    Variant value;
};
extern "C" const char* GetString_140C947A0(Variant*);
}

// @decomp va=0x140deee70 size=160 symbol=FireDropPodOutput_140DEEE70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireDropPodOutput_140DEEE70(Entity* self, Input* input)
{
    const char* nameInput = GetString_140C947A0(&input->value);
    u64 nameBits;
    _addcarry_u64(0, reinterpret_cast<u64>(nameInput), 0, &nameBits);
    const char* name = reinterpret_cast<const char*>(nameBits);
    if (Compare_140466D30(name, "OnDropPodIncoming") == 0)
    {
        Variant value;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(input->activator), 0, &address);
        auto* activator = reinterpret_cast<Entity*>(address);
        Fire_140D0D140(reinterpret_cast<Output*>(reinterpret_cast<u8*>(self) + 0xb10), value, activator, self, 0.0f);
    }
    else if (Compare_140466D30(name, "OnDropPodImpact") == 0)
    {
        Variant value;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(input->activator), 0, &address);
        auto* activator = reinterpret_cast<Entity*>(address);
        Fire_140D0D140(reinterpret_cast<Output*>(reinterpret_cast<u8*>(self) + 0xb38), value, activator, self, 0.0f);
    }
}

// @decomp va=0x140dfc450 size=160 symbol=FireLaunchOutput_140DFC450 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireLaunchOutput_140DFC450(Entity* self, Input* input)
{
    const char* nameInput = GetString_140C947A0(&input->value);
    u64 nameBits;
    _addcarry_u64(0, reinterpret_cast<u64>(nameInput), 0, &nameBits);
    const char* name = reinterpret_cast<const char*>(nameBits);
    if (Compare_140466D30(name, "OnLaunch") == 0)
    {
        Variant value;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(input->activator), 0, &address);
        auto* activator = reinterpret_cast<Entity*>(address);
        Fire_140D0D140(reinterpret_cast<Output*>(reinterpret_cast<u8*>(self) + 0x1360), value, activator, self, 0.0f);
    }
    else if (Compare_140466D30(name, "OnImpact") == 0)
    {
        Variant value;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(input->activator), 0, &address);
        auto* activator = reinterpret_cast<Entity*>(address);
        Fire_140D0D140(reinterpret_cast<Output*>(reinterpret_cast<u8*>(self) + 0x1388), value, activator, self, 0.0f);
    }
}
