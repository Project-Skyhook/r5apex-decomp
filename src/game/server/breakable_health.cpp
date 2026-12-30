#include "tier0/platform.h"

namespace
{
struct Breakable
{
    byte pad[0x48c];
    int m_iHealth;
};

struct Input
{
    void* activator;
    void* caller;
    int value;
    byte pad[0x10];
    int type;
};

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
