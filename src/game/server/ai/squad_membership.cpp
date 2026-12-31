#include "tier0/platform.h"

namespace
{
struct SquadName { const char* text; };
struct AISquad;
struct AIActor;
extern "C" byte g_squads_165C4EEF0[];
extern "C" AISquad* FindAISquad_140CA3550(void*, const char*);
extern "C" AISquad* CreateAISquad_140CA35C0(void*, const char*);
extern "C" void AddActorToSquad_140CA3F70(AISquad*, AIActor*);
}

// @decomp va=0x140e85c60 symbol=AI_JoinSquadByName_140E85C60 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AISquad* AI_JoinSquadByName_140E85C60(void* squads, AIActor* actor, SquadName key)
{
    AISquad* squad = FindAISquad_140CA3550(squads, key.text);
    if (!squad)
        squad = CreateAISquad_140CA35C0(g_squads_165C4EEF0, key.text);
    AddActorToSquad_140CA3F70(squad, actor);
    return squad;
}
