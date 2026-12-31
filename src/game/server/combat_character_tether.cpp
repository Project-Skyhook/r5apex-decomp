// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Tether
{
    byte data[0x20];
    int id;
    int reserved;
};

struct Character
{
    struct Methods
    {
        void* reserved[0xb98 / sizeof(void*)];
        void (*update)(Character*, Tether*);
    }* methods;
    byte pad[0x1720 - sizeof(void*)];
    Tether tethers[2];
};
static_assert(sizeof(Tether) == 0x28, "Tether stride");
static_assert(offsetof(Character, tethers) == 0x1720, "Tether array offset");

extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void ClearSlot_140CDFA00(Character*, int);
}

// @decomp va=0x140cdfc20 symbol=CombatCharacter_ClearTether status=cleaned name=CombatCharacter_ClearTether subsys=server_and_world
extern "C" DECOMP_NOINLINE void CombatCharacter_ClearTether(Character* self, int tetherId)
{
    const u32 slot = static_cast<u32>(tetherId) & 0xfu;
    if (slot < 2)
    {
        auto* entry = reinterpret_cast<byte*>(self) + sizeof(Tether) * slot;
        self->methods->update(self, reinterpret_cast<Tether*>(entry + offsetof(Character, tethers)));
        if (reinterpret_cast<Tether*>(entry + offsetof(Character, tethers))->id != tetherId)
        {
            DevWarning_8ddb70("Invalid tether ID %d", tetherId);
            return;
        }
        ClearSlot_140CDFA00(self, static_cast<int>(slot));
    }
    else
    {
        DevWarning_8ddb70("Invalid tether ID %d", tetherId);
        return;
    }
}
