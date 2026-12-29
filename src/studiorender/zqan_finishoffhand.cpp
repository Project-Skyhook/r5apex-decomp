// Animation: finish an offhand action and restore the player's weapon state.
#include "decomp_types.h"
#include <intrin.h>
namespace
{
struct Player
{
    u8 pad[0x2c7c];
    bool active;
    int state;
    u8 gap[12];
    int mode;
    bool pending;
};
struct Entry { u8* entity; u32 serial; u8 pad[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" void Reset_1407CFC90(u8*,int);
extern "C" u8* Get_1407CF710(u8*,int);
extern "C" void Restore_1407CE9F0(u8*,int,u8*);
extern "C" void Lower_140A43B60(u8*,bool);
extern "C" void Raise_140A44520(u8*,int,bool);
extern "C" void Activate_1408700B0(u8*,int);
extern "C" void Clear_140868F80(u8*);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Check = bool(*)(u8*);
using Query = u8*(*)(u8*);
using Stop = void(*)(u8*,u8*,int,float);
using Play = void(*)(u8*,u8*,int,float,float,bool);
}
// @decomp va=0x1407cffd0 symbol=FinishOffhand_1407CFFD0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void FinishOffhand_1407CFFD0(u8* self,u8* weapon)
{
    if (self[0x1750])
    {
        auto* info = field<u8*>(weapon,0x16b8);
        if ((*reinterpret_cast<Check**>(self))[0x598/8](self))
        {
            if (info[0x275])
            {
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x317,0.f);
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x31a,0.f);
            }
            if (info[0x276])
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x319,0.f);
        }
        if (info[0x275])
            (*reinterpret_cast<Play**>(self))[0x860/8](self,weapon,0x318,-1.f,-1.f,true);
        else if (info[0x274])
            (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x31a,field<float>(weapon,0x1e3c));
    }
    const int slot = field<int>(weapon,0x29c0);
    Reset_1407CFC90(self,slot);
    auto* player = (*reinterpret_cast<Query**>(self))[0x550/8](self);
    if (auto* selected = Get_1407CF710(self,slot))
    {
        if (player)
        {
            Restore_1407CE9F0(player,slot,selected);
            (player+0x1700)[u32(slot)] = 0xff;
        }
        if (player && field<u32>(weapon,0x27e0)-4 <= 1 && !weapon[0x19f5])
            Raise_140A44520(selected,0,true);
        else
            Lower_140A43B60(selected,field<bool>(weapon,0x19f5));
    }
    else
    {
        auto* inventory = (*reinterpret_cast<Query**>(self))[0x848/8](self);
        const u32 handle = reinterpret_cast<u32*>(inventory+0x44)[u32(slot)];
        if (handle != ~0u)
        {
            auto& entry = g_Entries_141F33F58[handle & 65535];
            if (entry.serial == handle >> 16 && entry.entity && !weapon[0x19f5])
            {
                if (player && field<u32>(weapon,0x27e0)-4 <= 1)
                    Raise_140A44520(entry.entity,0,true);
                else if (weapon[0x19f6])
                    Lower_140A43B60(entry.entity,false);
                else
                    Raise_140A44520(entry.entity,0,false);
            }
        }
    }
    if (player)
    {
        const u32 flags = field<u32>(player,0x25bc);
        const int action = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot))+1;
        if (!(flags & (1u << ((action-1)&255))) &&
            reinterpret_cast<float*>(player+0x259c)[slot] <= 0.f)
            Activate_1408700B0(player,action);
        auto* p = reinterpret_cast<Player*>(player);
        if (p->active)
        {
            p->active = false;
            p->state = 0;
            p->pending = false;
            Clear_140868F80(player);
            p->mode = 0;
            player[0x1bdd] = false;
        }
    }
}
