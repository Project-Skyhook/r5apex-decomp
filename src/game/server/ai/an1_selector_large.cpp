// Server AI set behavior selector and get crouch activity.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetEnemy)(NPC*);
        void* reserved[426 - 128];
        void* (*GetTarget)(NPC*);
    }* methods;
    byte pad[0x68 - 8];
    const char* model;
    byte pad2[8];
    const char* classname;
    byte pad3[0x5a34 - 0x80];
    unsigned conditions;
    byte pad4[0x5a6c - 0x5a38];
    int state;
    byte pad5[0x5b38 - 0x5a70];
    const char* aiSettings;
    int settingsIndex;
    byte pad6[0x6430 - 0x5b44];
    int behaviorSelector;
};
extern "C" int FindSelector_140CA0660(const char*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Alert_140EC8E30(NPC*);
extern "C" bool CheckTarget_140CB5D20(NPC*, void*);

}

// @decomp va=0x140e98090 symbol=SetBehaviorSelector_140E98090 status=cleaned name=SetBehaviorSelector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetBehaviorSelector_140E98090(NPC* npc, const char* name)
{
    int selector = FindSelector_140CA0660(name);
    if (selector == -1)
        Error_1408DDB70("No AI behavior selector found with name %s", name);
    else
        npc->behaviorSelector = selector;
}

// @decomp va=0x140e96590 symbol=GetCrouchActivity_140E96590 status=cleaned name=GetCrouchActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetCrouchActivity_140E96590(NPC* npc)
{
    switch (npc->state)
    {
    case 2:
        return 75;
    case 3:
        if (!(static_cast<byte>(npc->conditions >> 6) & 1) && npc->methods->GetEnemy(npc)
            && (Alert_140EC8E30(npc) || CheckTarget_140CB5D20(npc, npc->methods->GetTarget(npc))))
            return 75;
        return 76;
    default:
        return 74;
    }
}
