#include "game/shared/entity_handle.h"
namespace {
struct Weapon { byte reserved[0x2040]; bool active; };
struct Slot { Weapon* entity; u32 serial; byte reserved[20]; };
extern "C" Slot g_EntList_141F33F58[65536];
struct Handle
{
    u32 value;
    FORCEINLINE u32 Index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE Weapon* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const Slot& slot = g_EntList_141F33F58[Index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};
struct HandleList { Handle* data; byte pad[16]; int count; };
extern "C" HandleList g_EntList2_142346820;
extern "C" void Ent_Notify_140A4D9D0(Weapon*);
}

// @decomp va=0x140a4d860 symbol=NotifyActiveWeapons_140A4D860 status=cleaned name=sub_140a4d860 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NotifyActiveWeapons_140A4D860()
{
    const s64 count = g_EntList2_142346820.count;
    if (count <= 0)
        return;
    for (s64 i = 0; i < count; ++i)
    {
        Weapon* entity = g_EntList2_142346820.data[i].Get();
        if (entity && entity->active)
            Ent_Notify_140A4D9D0(entity);
    }
}
