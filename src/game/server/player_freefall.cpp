#include "vscript/script_variant.h"
#include "game/server/weapon_clip_network.h"

namespace
{
struct Player
{
    byte pad[0x58];
    short index;
    byte reserved[0x7b60 - 0x5a];
    int freefallState;
    byte pad2[4];
    u32 endStamp;
    u32 state2Stamp, state1Stamp;

    FORCEINLINE void Dirty()
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<const byte*>(&index));
    }
};
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* g_EndCallback_141725E78;
extern "C" void Anim_Finish_140B468C0(void*);
extern "C" void* g_State2Callback_141725EB8;
extern "C" void* g_State1Callback_141725ED8;
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" void* ScriptInstance_140B5EB70(void*);

extern "C" DECOMP_NOINLINE void SetFreefallState_140BFE140(Player* self);

template<int State>
static FORCEINLINE void ChangeFreefallState(Player* self)
{
    if (!self->freefallState)
        Report_1408DDB70("Player is not currently in freefall");
    if (State == 0)
    {
        Anim_Finish_140B468C0(self);
        SetFreefallState_140BFE140(self);
    }
    self->Dirty();
    self->freefallState = State;
    _ReadWriteBarrier();
    self->Dirty();
    u32& stamp = State == 0 ? self->endStamp : (State == 2 ? self->state2Stamp : self->state1Stamp);
    stamp = *reinterpret_cast<const u32*>(reinterpret_cast<const byte*>(NetworkScript::g_entityList_14D4EC368) + 0x10);
    void* callback = State == 0 ? g_EndCallback_141725E78 :
        (State == 2 ? g_State2Callback_141725EB8 : g_State1Callback_141725ED8);
    if (callback)
    {
        void* instance = ScriptInstance_140B5EB70(self);
        Variant arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.object = instance;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &arg, 1, nullptr, nullptr);
    }
}
}

// @decomp va=0x140bfe060 symbol=SetFreefallState_140BFE060 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetFreefallState_140BFE060(Player* self)
{
    ChangeFreefallState<2>(self);
}

// @decomp va=0x140bfe140 symbol=SetFreefallState_140BFE140 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetFreefallState_140BFE140(Player* self)
{
    ChangeFreefallState<1>(self);
}

// @decomp va=0x140bfdf70 symbol=Player_EndFreefall_140BFDF70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_EndFreefall_140BFDF70(Player* self)
{
    ChangeFreefallState<0>(self);
}
