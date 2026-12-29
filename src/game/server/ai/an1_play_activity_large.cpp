// Server AI play activity.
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
extern "C" __declspec(noalias) void Select_140E96BC0(NPC*, int, int*, int*, int*);
extern "C" bool HasEvent_140B4C790(NPC*, int, int);
extern "C" float EventCycle_140CC5A90(NPC*, int, int, float);
extern "C" bool Play_140EBE820(NPC*, int, float, float, int, void*);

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

// @decomp va=0x140e96ff0 symbol=PlayActivity_140E96FF0 status=cleaned name=PlayActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool PlayActivity_140E96FF0(NPC* npc, int act, int event, int flags, void* params)
{
    int sequence, translated, weapon;
    Select(npc, act, &sequence, &translated, &weapon);
    if (sequence)
    {
        if ((flags & 4) && HasEvent_140B4C790(npc, sequence, 24))
            event = 24;
        float end = 1.0f;
        if (event != -1)
            end = EventCycle_140CC5A90(npc, sequence, event, 1.0f);
        if (Play_140EBE820(npc, sequence, 0, end, flags, params))
        {
            npc->ideal = act;
            npc->translated = act;
            npc->weapon = act;
            npc->idealSequence = sequence;
            npc->keepSequence = true;
            return true;
        }
    }
    return false;
}
