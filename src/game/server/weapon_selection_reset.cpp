// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/server/weapon_callback.h"
#include "game/server/entity_slot_handle.h"

namespace
{
using namespace WeaponCallback;
extern "C" byte* GetWeaponBySlot_140B53440(byte*, int);
extern "C" void UpdateSelection_140BF2CD0(byte*);
extern "C" void RefreshWeapon_141000B80(byte*);
extern "C" int g_Index_14172CAF4;

static FORCEINLINE byte* Resolve(const u32& handle)
{
    u32 id = handle;
    if (!ServerHandles::IsAssigned(id))
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[handle & 0xffff];
    if (slot.serial != id >> 16)
        return nullptr;
    return slot.entity;
}

template<class T>
static FORCEINLINE void Set(byte* self, int offset, T value)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
        field = value;
    }
}
}

// @decomp va=0x14101c950 size=671 symbol=ResetWeaponSelection_14101C950 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponSelection_14101C950(byte* self)
{
    byte* owner = Resolve(Field<u32>(self, 0x124c));
    using IsPlayer = bool (*)(byte*);
    if (owner && (*reinterpret_cast<IsPlayer**>(owner))[0x2e8 / 8](owner))
    {
        byte* player = (*reinterpret_cast<IsPlayer**>(owner))[0x2e8 / 8](owner) ? owner : nullptr;
        byte* weapon = GetWeaponBySlot_140B53440(player, Field<int>(self, 0x2930));
        if ((!(self[0x1254] & 0x20) || !weapon ||
            unsigned(Field<int>(weapon, 0x2750)) - 4 > 1) && player[0x6ecc])
            UpdateSelection_140BF2CD0(player);
    }
    Set(self, 0x1244, -1);
    Set(self, 0x1248, -1);
    const auto& ownerHandle = Field<ServerHandles::SlotHandle>(self, 0x124c);
    u32 id = ownerHandle.index;
    if (ServerHandles::IsAssigned(id) &&
        ServerHandles::g_EntInfoList_14241F1A8[u16(id)].serial == ownerHandle.index >> 16 &&
        ServerHandles::g_EntInfoList_14241F1A8[u16(id)].entity)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
        Field<int>(self, 0x124c) = -1;
    }
    Set(self, 0x1250, 0.f);
    RefreshWeapon_141000B80(self);
    Set(self, 0x1530, byte(1));
    Set(self, 0x11f8, g_Globals_14D4EC368->curtime);
    Invoke(self, Field<void*>(self, 0x1708), g_Index_14172CAF4);
}
