#include "game/server/player_lookup.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad0[0x2b8 / 8];
        bool (*IsSpecial)(Entity*);
        void* pad2c0[(0x8c8 - 0x2c0) / 8];
        bool (*CanTouch)(Entity*, Entity*);
    }* methods;
};
struct GameEnts
{
    struct Methods
    {
        void* unused;
        void (*Notify)(GameEnts*, s16, s16);
    }* methods;
};
static FORCEINLINE Entity* EntityFor(s16 index)
{
    if (index == -1)
        return nullptr;
    auto** slots = reinterpret_cast<Entity**>(ServerPlayers::gpGlobals_14D4EC368->pEdicts + 0x3c040);
    return slots[index];
}
}

// @decomp va=0x140d5af60 symbol=ServerGameEntsCheckTouch_140D5AF60 status=cleaned name=CServerGameEnts::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerGameEntsCheckTouch_140D5AF60(GameEnts* self, s16 firstEdict, s16 secondEdict)
{
    // Both edicts must be active when a touch is dispatched.
    Entity* first = EntityFor(firstEdict);
    Entity* second = EntityFor(secondEdict);
    Entity* active;
    Entity* other;
    if (first->methods->IsSpecial(first))
    {
        active = first;
        other = second;
    }
    else
    {
        if (!second->methods->IsSpecial(second))
        {
            self->methods->Notify(self, firstEdict, secondEdict);
            return;
        }
        active = second;
        other = first;
    }
    if (active->methods->CanTouch(active, other))
        self->methods->Notify(self, firstEdict, secondEdict);
}
