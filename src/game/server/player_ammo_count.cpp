#include "vscript/script_variant.h"
#include <intrin.h>

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* ScriptInstance_140B5EB70(void*);

struct Player
{
    byte pad[0x5e70];
    u32 maximum;
    byte pad5e74[0x6b08 - 0x5e74];
    struct Property
    {
        void (**methods)(Property*, u32*);
        byte pad[0x18];
    } property;
    u32 values[8];
};
extern "C" void* g_AmmoCountChanged_141729728;
}

static FORCEINLINE void UpdateSlot(u32* field, u32 next, Player::Property& prop)
{
    prop.methods[0](&prop, field);
    *field = next;
}

// @decomp va=0x140be84d0 symbol=SetAmmoPoolCount_140BE84D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAmmoPoolCount_140BE84D0(Player* self, int slot, u32 value)
{
    u32 old = self->values[slot];
    if (old == value)
        return;
    auto* values = self->values;
    UpdateSlot(&values[slot], value < self->maximum ? value : self->maximum, self->property);
    void* callback = g_AmmoCountChanged_141729728;
    if (!callback)
        return;
    void* instance = ScriptInstance_140B5EB70(self);
    Variant args[3];
    args[0].flags = 0;
    args[1].flags = 0;
    args[2].flags = 0;
    args[0].kind = 35;
    args[1].kind = 5;
    args[2].kind = 5;
    args[0].object = instance;
    args[1].object = nullptr;
    args[2].object = nullptr;
    args[1].integer = slot;
    args[2].integer = old;
    ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 3, nullptr, nullptr);
}
