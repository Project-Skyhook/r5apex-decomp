#include <intrin.h>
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
extern "C" int Activity_140CCB100(NPC*, int);
extern "C" int FindTransition_140B41910(void*, int, int, int*);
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

static FORCEINLINE int TransitionSequence(NPC* npc, int current, int goal, int* direction)
{
    void* model = Model_140B38A40(npc);
    if (!model)
        return goal;
    int result = FindTransition_140B41910(model, current, goal, direction);
    if (*direction != 1)
        return -1;
    return result;
}

static FORCEINLINE void StartTransition(NPC* npc, int next)
{
    int sequence, weapon, translated;
    int currentWeapon = Transition, currentTranslated = currentWeapon;
    weapon = currentWeapon;
    translated = currentWeapon;
    int act = Activity_140CCB100(npc, next);
    if (act == -1)
        goto done;
    if (act == SpecificSequence)
    {
        currentWeapon = act;
        currentTranslated = act;
    }
    else
    {
        Select_140E96BC0(npc, act, &sequence, &translated, &weapon);
        currentWeapon = weapon;
        currentTranslated = translated;
    }
done:
    Set_140E96D60(npc, Transition, next, currentTranslated, currentWeapon);
}
}

// @decomp va=0x140e97210 symbol=MaintainActivity_140E97210 status=cleaned name=MaintainActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void MaintainActivity_140E97210(NPC* npc)
{
    if (npc->lifeState == 2 || (npc->state == 6 && npc->activity != Transition))
        return;
    if (npc->ideal == DoNotDisturb || !Model_140B38A40(npc) || npc->locked)
        return;
    if (npc->activity == npc->ideal && npc->sequence == npc->idealSequence)
        return;

    if (npc->activity == Transition)
    {
        if (!npc->finished)
            return;
    }
    else
    {
        int ideal = npc->ideal;
        bool select = !npc->keepSequence || ideal != Activity_140CCB100(npc, npc->idealSequence);
        npc->keepSequence = false;
        if (select)
            Select(npc, ideal, &npc->idealSequence, &npc->translated, &npc->weapon);
    }
    int next;
    {
        int direction = 1;
        next = TransitionSequence(npc, npc->sequence, npc->idealSequence, &direction);
    }
    if (next != -1)
    {
        if (next != npc->idealSequence)
        {
            StartTransition(npc, next);
        }
        else
            Set_140E96D60(npc, npc->ideal, npc->idealSequence, npc->translated, npc->weapon);
    }
    else
        npc->methods->SetActivity(npc, npc->ideal);
}

