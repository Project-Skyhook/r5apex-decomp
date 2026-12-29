// Source Engine: Updates a weapon index state field and emits network change notification.
#include "tier0/platform.h"

struct WeaponIndexState
{
    u8 reserved[0x12c8];
    s32 index;
};
struct WeaponNotify
{
    virtual void OnFieldChanged(s32*) = 0;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char IndexError_1414BAC40[];

// @decomp va=0x14101e990 symbol=Weapon_SetIndex_14101E990 status=cleaned name=Weapon_SetIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetIndex_14101E990(WeaponIndexState* self, u32 index)
{
    if (index <= 4)
    {
        s32* field = &self->index;
        if (*field != static_cast<s32>(index))
        {
            auto* owner = reinterpret_cast<WeaponNotify*>(reinterpret_cast<u8*>(field) - 0x70);
            owner->OnFieldChanged(field);
            *field = static_cast<s32>(index);
        }
        return;
    }
    ScriptError_1408DDB70(IndexError_1414BAC40, index, 5);
}
