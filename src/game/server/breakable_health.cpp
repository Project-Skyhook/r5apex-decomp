#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Breakable
{
    void** methods;
    byte pad[0x3b8 - 8];
    struct Physics
    {
        void** methods;
    }* physics;
    byte gap[0x48c - 0x3c0];
    int m_iHealth;
    byte gap2[0xb18 - 0x490];
    int m_Material;
    u32 m_hBreaker;
};

struct Input
{
    struct Entity
    {
        void* methods;
        u32 handle;
    }* activator;
    void* caller;
    union
    {
        int value;
        float mass;
    };
    byte pad[0x10];
    int type;
};

extern "C" void UpdateHealth_140D4BBD0(Breakable*, int, void*);
extern "C" void UpdateHealth_140DF2B50(Breakable*, int, void*);
}

// @decomp va=0x140df2ae0 size=42 symbol=InputAddHealth_140DF2AE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputAddHealth_140DF2AE0(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140DF2B50(self, self->m_iHealth + amount, input.activator);
}

// @decomp va=0x140df2b10 size=32 symbol=InputSubtractHealth_140DF2B10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputSubtractHealth_140DF2B10(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140DF2B50(self, self->m_iHealth - amount, input.activator);
}

// @decomp va=0x140df2b30 size=31 symbol=InputSetHealth_140DF2B30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputSetHealth_140DF2B30(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140DF2B50(self, amount, input.activator);
}

// @decomp va=0x140d4baf0 size=42 symbol=Breakable_InputAddHealth_140D4BAF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Breakable_InputAddHealth_140D4BAF0(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140D4BBD0(self, self->m_iHealth + amount, input.activator);
}

// @decomp va=0x140d4bb60 size=32 symbol=Breakable_InputRemoveHealth_140D4BB60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Breakable_InputRemoveHealth_140D4BB60(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140D4BBD0(self, self->m_iHealth - amount, input.activator);
}

// @decomp va=0x140d4bb80 size=31 symbol=Breakable_InputSetHealth_140D4BB80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Breakable_InputSetHealth_140D4BB80(Breakable* self, const Input& input)
{
    int amount = input.type == 5 ? input.value : 0;
    UpdateHealth_140D4BBD0(self, amount, input.activator);
}

// @decomp va=0x140d4bb20 size=58 symbol=Breakable_InputBreak_140D4BB20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Breakable_InputBreak_140D4BB20(Breakable* self, const Input& input)
{
    if (self->m_Material == 7)
        return;
    self->m_hBreaker = input.activator ? input.activator->handle : ~0u;
    _ReadWriteBarrier();
    using Break = void (*)(Breakable*);
    reinterpret_cast<Break>(self->methods[0x8a0 / 8])(self);
}

// @decomp va=0x140d4bba0 size=47 symbol=Breakable_InputSetMass_140D4BBA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Breakable_InputSetMass_140D4BBA0(Breakable* self, const Input& input)
{
    if (auto physics = self->physics)
    {
        using SetMass = void (*)(Breakable::Physics*, float);
        reinterpret_cast<SetMass>(physics->methods[0xc8 / 8])(physics, input.type == 1 ? input.mass : 0.0f);
    }
}
