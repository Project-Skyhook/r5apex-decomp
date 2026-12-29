#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace EndTouchSignals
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
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace EndTouchSignals;


namespace EndTouchSignals
{
struct Slot { Entity* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[value & 0xffff];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector
{
    Handle* data;
    s64 capacity, grow;
    int count;
    void Remove(int i);
};
struct Entity
{
    void** methods;
    Handle handle;
    byte pad[0xbe8 - 12];
    Output endTouch;
    byte gap[0x78];
    Vector touching;
    byte reserved[32];
    int callback;
};

struct Argument { void* object; unsigned unused, type; };
extern void* vm_14D4EA680;
extern int Find_140C7C040(Vector*, const Handle&);
extern void* Move_14119E100(void*, const void*, size_t);
extern void* GetInstance_140B5EB70(Entity*);
extern void Run_141055BF0(void*, void*, Argument*, int, void*, void*);

FORCEINLINE void Vector::Remove(int i)
{
    s64 tail = count - i - 1;
    if (tail > 0)
        Move_14119E100(data+i, data+(i+1), tail*sizeof(Handle));
    --count;
}

static DECOMP_NOINLINE void Call_1407A7F10(void* vm, void* hook, void*, void*, void* context, void* a, void* b)
{
    Argument args[2];
    args[0].object = a;
    args[0].type = 0x230000;
    args[1].object = b;
    args[1].type = 0x230000;
    Run_141055BF0(vm, hook, args, 2, context, nullptr);
}

__declspec(dllexport) void RunTouchCallback(void* vm, void* hook, void* context, void* a, void* b)
{
    Call_1407A7F10(vm, hook, nullptr, nullptr, context, a, b);
}
}

// @decomp va=0x140e27840 symbol=TriggerEndTouch_140E27840 status=cleaned name=TriggerEndTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerEndTouch_140E27840(Entity* self, Entity* other)
{
    if (Find_140C7C040(&self->touching, Handle{other ? other->handle.value : ~0u}) == -1)
        return;
    int pos = Find_140C7C040(&self->touching, Handle{other ? other->handle.value : ~0u});
    if (pos != -1)
        self->touching.Remove(pos);

    Variant value;
    Fire_140D0D140(&self->endTouch, value, other, self, 0.0f);
    using IsPlayer = bool (*)(Entity*);
    if (self->callback != 0x1000001 && reinterpret_cast<IsPlayer>(other->methods[114])(other))
        Call_1407A7F10(vm_14D4EA680, &self->callback, nullptr, nullptr, nullptr,
                       GetInstance_140B5EB70(self), GetInstance_140B5EB70(other));

    bool any = false;
    for (int i = self->touching.count - 1; i >= 0; --i)
    {
        unsigned value = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->touching.data[i].value));
        if (Handle{value}.Get())
            any = true;
        else
            self->touching.Remove(i);
    }
    if (!any)
    {
        using EndTouchAll = void (*)(Entity*, Entity*);
        reinterpret_cast<EndTouchAll>(self->methods[283])(self, other);
    }
}
