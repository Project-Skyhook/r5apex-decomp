#include <intrin.h>
// Animation: switch from the current offhand to the selected weapon.
#include "decomp_types.h"
namespace
{
struct Entry { u8* entity; u32 serial; u8 pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void Select_140B53910(u8*,int,u8*);
extern "C" bool Lower_141007AD0(u8*,bool);
extern "C" bool Raise_1410087B0(u8*,bool,bool);
extern "C" bool Ready_14101E070(u8*);
extern "C" void Begin_141009250(u8*,bool);
extern "C" void Set_14101E9E0(u8*);
extern "C" u8 State_140BF4690(u8*);
extern "C" void Update_14101EA30(u8*);
extern "C" void Restore_141007750(u8*,int);
extern "C" bool Active_141002F40(u8*);
extern "C" void Queue_140B534A0(u8*,int,u8*,u8);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Query = u8*(*)(u8*);
inline u8* Resolve(const u32& handle)
{
    if (handle != ~0u)
    {
        auto& entry = g_Entries_14241F1A8[_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle & 65535))];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
extern "C" u8* GetOffhand_140B53440(u8*, int);
using Check = bool (*)(u8*);
struct NetworkState
{
    virtual void Notify(u8*) = 0;
};
inline void SetFlag(u8* selected, int offset)
{
    if (selected[offset] != 1)
    {
        reinterpret_cast<NetworkState*>(selected + 0x1258)->Notify(selected + offset);
        selected[offset] = 1;
    }
}
}

// @decomp va=0x140b53af0 symbol=SwitchOffhand_140B53AF0 status=matched name=SwitchOffhand subsys=particles
extern "C" DECOMP_NOINLINE void SwitchOffhand_140B53AF0(u8* self,int slot)
{
    s64 index = slot;
    auto* selected = GetOffhand_140B53440(self,slot);
    auto* inventory = (*reinterpret_cast<Query**>(self))[0xa58/8](self);
    auto* old = Resolve(reinterpret_cast<u32*>(inventory+0x44)[index]);
    const int before = old ? field<int>(old,0x1234) : 0;
    const u8 pending = _mm_cvtsi128_si32(_mm_cvtsi32_si128((self+0x16f1)[index]));
    Select_140B53910(self,slot,selected);
    const int after = old ? field<int>(old,0x1234) : 0;
    auto* player = (*reinterpret_cast<Check**>(self))[0x2e8/8](self) ? self : nullptr;
    auto* info = field<u8*>(selected,0x15a8);
    if (field<int>(selected,0x2750) == 3)
    {
        if (pending)
        {
            SetFlag(selected, 0x1298);
            Raise_1410087B0(selected,0,false);
            if (pending == 1)
                SetFlag(selected, 0x1295);
        }
        else if (!Ready_14101E070(selected) || !info[0x277])
        {
            SetFlag(selected, 0x1298);
            Raise_1410087B0(selected,0,false);
        }
        else goto check;
        goto done;
    }
check:
    if (info[0x277])
        Begin_141009250(selected,true);
    else if (field<int>(selected,0x2750) == 4)
    {
        Set_14101E9E0(selected);
        if (player)
        {
            auto state = State_140BF4690(player);
            if (player[0x6387] != state)
            {
                player[0x6387] = state;
                player[0x638f] = true;
            }
        }
        Update_14101EA30(selected);
    }
    else
    {
        bool lower;
        if (old) lower = field<bool>(old,0x1965);
        else lower = false;
        Lower_141007AD0(selected,lower);
    }
done:
    if (old)
        Restore_141007750(old,before);
    const bool active = old && Active_141002F40(old) &&
        (field<int>(old,0x2750) != 3 || !old[0x1a7b]);
    if (field<int>(selected,0x2750) != 3 && old && old != selected && active)
        Queue_140B534A0(self,slot,old,2);
    if (old)
        Restore_141007750(old,after);
}
