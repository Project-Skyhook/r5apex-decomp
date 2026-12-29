// Server AI weapon state check helper.
#include <intrin.h>
// @decomp-flags /fp:precise
namespace AIWeaponCheck
{
struct Entry { void* entity; unsigned serial; char pad[36]; };
struct Inventory { char pad[0x44]; unsigned active; };
struct Globals { char pad[0x10]; float curtime; };
struct NPC
{
    void** methods;
    char pad[0x5a38 - 8];
    unsigned flags;
    char pad2[0x5f30 - 0x5a3c];
    void* target;
    char pad3[0x5fb4 - 0x5f38];
    float deadline;
    char pad4[0x5fd0 - 0x5fb8];
    int state;
};
extern Entry entries_14241F1A8[];
extern Globals* globals_14D4EC368;
extern void UpdateTarget_140EC0780(NPC*);
extern void RefreshWeapon_140EC0830(NPC*);

static __forceinline void* Resolve(unsigned handle)
{
    unsigned copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (copy == ~0u)
        return nullptr;
    const Entry& entry = entries_14241F1A8[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}
using namespace AIWeaponCheck;

// @decomp va=0x140ec0440 symbol=AI_CheckWeaponState_140EC0440 status=cleaned name=AI_CheckWeaponState subsys=ai_and_nav
extern "C" __declspec(noinline) bool AI_CheckWeaponState_140EC0440(NPC* self, int* activity)
{
    using Check = void* (*)(NPC*);
    using GetInventory = Inventory* (*)(NPC*);
    if (!self->state && !reinterpret_cast<Check>(self->methods[127])(self))
        return false;
    Inventory* inventory = reinterpret_cast<GetInventory>(self->methods[331])(self);
    if (!Resolve(inventory->active))
        return false;
    bool blocked = (self->flags >> 5) & 1;
    if (blocked || (static_cast<unsigned char>(self->flags >> 4) & 1))
    {
        if (self->target)
            UpdateTarget_140EC0780(self);
        RefreshWeapon_140EC0830(self);
        if (blocked)
            return false;
    }
    *activity = globals_14D4EC368->curtime > self->deadline ? 103 : 0;
    return true;
}
