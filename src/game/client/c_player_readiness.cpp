// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct EntVtbl4B8
{
    void* reserved[0x4b8 / 8];
    bool (*CheckReady)(void*);
};
struct ConVar
{
    u8 pad00[0x6c];
    int value;
};
extern "C" ConVar* g_pConVar_141F2B238;
extern "C" void Player_PreCheck_140675DC0(u8*);
extern "C" bool BaseCombatChar_vfunc94_140608BA0(u8*);
}

// @decomp va=0x140678210 symbol=Player_vfunc94_140678210 status=cleaned name=C_Player::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Player_vfunc94_140678210(u8* self)
{
    u8 flag;
    if (self && reinterpret_cast<EntVtbl4B8*>(*reinterpret_cast<void**>(self))->CheckReady(self))
        flag = self[0x3a92];
    else
        flag = 0;
    const bool ready = flag != 0;
    if (g_pConVar_141F2B238->value != 0)
        Player_PreCheck_140675DC0(self);
    return BaseCombatChar_vfunc94_140608BA0(self) | ready;
}
