// Server AI save NPC.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct State
{
    short version;
    int flags;
    char schedule[128];
    unsigned checksum;
    char idealSchedule[128];
    char sequence[128];

    State() : version(5), flags(0), checksum(0)
    {
        schedule[0] = 0;
        idealSchedule[0] = 0;
        sequence[0] = 0;
    }
};
struct Save
{
    struct Methods
    {
        void* slots[4];
        void (*WriteAll)(Save*, State*, void*);
        void* pad;
        void (*StartBlock)(Save*);
        void* pad2;
        void (*EndBlock)(Save*);
        void* pad3[3];
        void (*WriteInt)(Save*, int*, int);
        void* pad4[9];
        void (*WriteString)(Save*, const char*);
    }* methods;
};
struct Schedule
{
    int id;
    byte pad[16];
    int count;
    byte tasks[160];
};
struct Navigator
{
    struct Path
    {
        byte pad[16];
        void* goal;
    };
    byte pad[64];
    Path* path;
};
struct Random
{
    struct Methods
    {
        void* pad;
        int (*GetSeed)(Random*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0xfe0 - 8];
    int sequence;
    byte pad2[0x5980 - 0xfe4];
    Schedule* schedule;
    byte pad3[0x59c0 - 0x5988];
    int idealSchedule;
    byte pad4[0x5a34 - 0x59c4];
    unsigned conditions[3], ignored[3];
    byte pad5[0x5c28 - 0x5a4c];
    Navigator* navigator;
    byte pad6[0x6608 - 0x5c30];
    Random random;
};
extern "C" const char* g_ScheduleNames_165DB0270[];
extern "C" const char* g_Conditions_165DB0F08[];
extern "C" Schedule g_Schedules_165C4EF30[];
extern "C" byte g_StateMap_14172B690[];
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void ProcessBuffer_14046DEE0(unsigned*, const void*, size_t);
extern "C" void* GetModel_140B38A40(NPC*);
extern "C" const char* SequenceName_140B4CCF0(NPC*, int);
extern "C" void SaveNavigator_140F0D8E0(Navigator*, Save*);
extern "C" int SaveBase_140CF9890(NPC*, Save*);

DECOMP_NOINLINE void SaveConditions(NPC*, Save* save, const unsigned* conditions)
{
    for (int i = 0; i < 78; ++i)
        if (conditions[i >> 5] & (1u << (i & 31)))
            save->methods->WriteString(save, i == -1 ? "<<null>>" : g_Conditions_165DB0F08[i]);
    save->methods->WriteString(save, "");
}

FORCEINLINE void CopyName(char* dest, const char* name)
{
    Copy_1411BD6D0(dest, name, 128);
    dest[127] = 0;
}

FORCEINLINE const char* Name(int id)
{
    return id == -1 ? "<<null>>" : g_ScheduleNames_165DB0270[id + 1];
}
}

// @decomp va=0x140eb6640 symbol=SaveNPC_140EB6640 status=cleaned name=SaveNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SaveNPC_140EB6640(NPC* npc, Save* save)
{
    State state;
    if (npc->methods->GetEnemy(npc))
        state.flags |= 1;
    if (npc->navigator->path->goal)
        state.flags |= 4;
    if (npc->schedule)
    {
        CopyName(state.schedule, Name(npc->schedule->id));
        state.checksum = ~0u;
        ProcessBuffer_14046DEE0(&state.checksum, npc->schedule->tasks, npc->schedule->count * size_t(8));
        state.checksum = ~state.checksum;
    }
    else
    {
        state.schedule[0] = 0;
        state.checksum = 0;
    }
    int id = npc->idealSchedule;
    if (id != 0 && id != -1 && id != 63)
    {
        Schedule* ideal = &g_Schedules_165C4EF30[id];
        if (ideal)
            CopyName(state.idealSchedule, Name(ideal->id));
    }
    if (npc->sequence != -1 && GetModel_140B38A40(npc))
    {
        const char* name = SequenceName_140B4CCF0(npc, npc->sequence);
        if (name && *name)
            CopyName(state.sequence, name);
    }
    save->methods->WriteAll(save, &state, g_StateMap_14172B690);
    save->methods->StartBlock(save);
    SaveConditions(npc, save, npc->conditions);
    SaveConditions(npc, save, npc->ignored);
    save->methods->EndBlock(save);
    save->methods->StartBlock(save);
    SaveNavigator_140F0D8E0(npc->navigator, save);
    save->methods->EndBlock(save);
    int seed = npc->random.methods->GetSeed(&npc->random);
    save->methods->WriteInt(save, &seed, 1);
    return SaveBase_140CF9890(npc, save);
}
