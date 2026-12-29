// Server AI set activity.
#include "tier0/platform.h"

namespace
{
enum { Transition = 6, DoNotDisturb = 441, SpecificSequence = 442 };

struct NPC
{
    struct Methods
    {
        void* reserved[422];
        void (*SetActivity)(NPC*, int);
    }* methods;
    byte pad0[0x499 - 8];
    byte lifeState;
    byte pad1[0xcf4 - 0x49a];
    bool finished;
    byte pad2[0xd04 - 0xcf5];
    int activity;
    byte pad3[0xdc0 - 0xd08];
    bool locked;
    byte pad4[0xfe0 - 0xdc1];
    int sequence;
    byte pad5[0x5a6c - 0xfe4];
    int state;
    byte pad6[0x5ab0 - 0x5a70];
    int ideal, idealSequence, translated, weapon;
    bool keepSequence;
};
extern "C" void* Model_140B38A40(NPC*);
extern "C" void Select_140E96BC0(NPC*, int, int*, int*, int*);
extern "C" void Set_140E96D60(NPC*, int, int, int, int);

static FORCEINLINE void Select(NPC* npc, int act, int* sequence, int* translated, int* weapon)
{
    if (act == SpecificSequence)
    {
        *weapon = act;
        *translated = act;
        *sequence = npc->idealSequence;
    }
    else
        Select_140E96BC0(npc, act, sequence, translated, weapon);
}

}

// @decomp va=0x140e96e60 symbol=SetActivity_140E96E60 status=cleaned name=SetActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetActivity_140E96E60(NPC* npc, int activity)
{
    if (npc->activity == activity)
        return;
    if (activity && npc->activity == Transition && npc->ideal != DoNotDisturb)
        return;
    if (!Model_140B38A40(npc))
        return;
    npc->ideal = activity;
    Select(npc, activity, &npc->idealSequence, &npc->translated, &npc->weapon);
    Set_140E96D60(npc, npc->ideal, npc->idealSequence, npc->translated, npc->weapon);
}
