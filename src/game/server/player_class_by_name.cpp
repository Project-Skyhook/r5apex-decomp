#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PlayerClass;
struct NetworkState
{
    struct Methods { void (*Changed)(NetworkState*, PlayerClass**); };
    Methods* methods;
    byte reserved[0x10];
    PlayerClass* current;
};
struct Player
{
    byte pad[0x5de0];
    NetworkState state;
};
}

extern "C" PlayerClass* FindPlayerClass_140FB3590(const char*);
extern "C" void Msg_140464C60(const char*, ...);

// @decomp va=0x140dd6cd0 size=110 symbol=Player_SetClassByName_140DD6CD0 status=cleaned name=CPlayer::SetClassByName subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetClassByName_140DD6CD0(Player* self, const char* className)
{
    self = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(self))));
    PlayerClass* pClass = FindPlayerClass_140FB3590(className);
    u64 selfValue;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
    self = reinterpret_cast<Player*>(selfValue);
    PlayerClass* pCur = self->state.current;
    if (pCur != pClass)
    {
        NetworkState* state = &self->state;
        state->methods->Changed(state, &self->state.current);
        pCur = pClass;
        self->state.current = pClass;
    }
    if (!pCur)
        Msg_140464C60("Player class \"%s\" does not exist", className);
}
