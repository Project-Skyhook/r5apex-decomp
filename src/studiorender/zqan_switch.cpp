// Animation: switch from the current offhand to the selected weapon.
#include "decomp_types.h"
namespace
{
struct Entry { u8* entity; u32 serial; u8 pad[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" void Select_1407CFBF0(u8*,u32,u8*);
extern "C" void Lower_140A43B60(u8*,bool);
extern "C" void Raise_140A44520(u8*,int,bool);
extern "C" bool Ready_140A5AC80(u8*);
extern "C" void Begin_140A44E00(u8*,bool);
extern "C" void Set_140A4D620(u8*,u64,u64);
extern "C" u8 State_140869300(u8*);
extern "C" void Update_140A5B180(u8*);
extern "C" void Restore_140A43910(u8*,int);
extern "C" bool Active_140A3DDB0(u8*);
extern "C" void Queue_1407CF820(u8*,u32,u8*,u8);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Query = u8*(*)(u8*);
inline u8* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        auto& entry = g_Entries_141F33F58[handle & 65535];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
inline u8* GetOffhand(u8* self, u32 index)
{
    const s8 slot = reinterpret_cast<s8*>(self + 0x1716)[index];
    if (slot == -1)
        return nullptr;
    auto* inventory = (*reinterpret_cast<Query**>(self))[0x850 / 8](self);
    if (u8(slot) >= 6)
        return nullptr;
    const u32 handle = reinterpret_cast<u32*>(inventory + 0x2C)[slot];
    return Resolve(handle);
}
}

// @decomp va=0x1407cfd80 symbol=SwitchOffhand_1407CFD80 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SwitchOffhand_1407CFD80(u8* self,u32 slot)
{
    auto* selected = GetOffhand(self,slot);
    auto* inventory = (*reinterpret_cast<Query**>(self))[0x848/8](self);
    auto* old = Resolve(reinterpret_cast<u32*>(inventory+0x44)[slot]);
    const int before = old ? field<int>(old,0x1344) : 0;
    const u8 pending = (self+0x1719)[slot];
    Select_1407CFBF0(self,slot,selected);
    const int after = old ? field<int>(old,0x1344) : 0;
    auto* player = (*reinterpret_cast<Query**>(self))[0x550/8](self);
    auto* info = field<u8*>(selected,0x16b8);
    if (field<int>(selected,0x27e0) == 3)
    {
        if (pending)
        {
            selected[0x13a8] = true;
            Raise_140A44520(selected,0,false);
            if (pending == 1)
                selected[0x13a5] = true;
        }
        else if (!Ready_140A5AC80(selected) || !info[0x277])
        {
            selected[0x13a8] = true;
            Raise_140A44520(selected,0,false);
        }
        else goto check;
        goto done;
    }
check:
    if (info[0x277])
        Begin_140A44E00(selected,true);
    else if (field<int>(selected,0x27e0) == 4)
    {
        Set_140A4D620(selected,field<u64>(selected,0x1ad8),field<u64>(selected,0x1ae0));
        if (player)
        {
            auto state = State_140869300(player);
            if (player[0x32cb] != state)
            {
                player[0x32cb] = state;
                player[0x32d3] = true;
            }
        }
        Update_140A5B180(selected);
    }
    else
    {
        bool lower;
        if (old) lower = field<bool>(old,0x19f5);
        else lower = false;
        Lower_140A43B60(selected,lower);
    }
done:
    if (old)
        Restore_140A43910(old,before);
    const bool active = old && Active_140A3DDB0(old) &&
        (field<int>(old,0x27e0) != 3 || !old[0x1b0b]);
    if (field<int>(selected,0x27e0) != 3 && old && old != selected && active)
        Queue_1407CF820(self,slot,old,2);
    if (old)
        Restore_140A43910(old,after);
}
