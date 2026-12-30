#include "tier0/platform.h"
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

struct OwnerTriggerState
{
    void* methods;
    Entity* owner;
    byte pad10[0xb3 - 0x10];
    bool active;
    byte padb4[0x0c];
    Output output;
};

// @decomp va=0x140ee02b0 symbol=AI_FireOwnerOutput_140EE02B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_FireOwnerOutput_140EE02B0(OwnerTriggerState* self)
{
    auto owner = self->owner;
    self->active = false;
    Variant value;
    Fire_140D0D140(&self->output, value, owner, owner, 0.0f);
}
