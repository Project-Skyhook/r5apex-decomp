// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from an1_actor_pose_large.cpp ---
namespace src_u0 {
// Server AI actor on new model.

namespace
{
struct Studio
{
    void* reserved;
    void* header;
};
struct NPC
{
    struct Methods
    {
        void* slots[54];
        int (*LookupAttachment)(NPC*, const char*);
    }* methods;
    byte pad[0xde - 8];
    short modelIndex;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x178c - 0xfe0];
    int propGun, propGunAlt;
    byte pad4[0x59d8 - 0x1794];
    int pitch, yaw, moveYaw, sprintTilt;
    byte padPose[0x63f0 - 0x59e8];
    bool initialized;
    byte pad5[0x6758 - 0x63f1];
    int headFocus, chestFocus, offset;
    int bodyYaw, spineYaw, neckTrans;
    int headYaw, headPitch, headRoll;
    int gestureHeight, gestureWidth;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
        void* reserved2;
        const char* (*GetModelName)(ModelInfo*, void*);
    }* methods;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" void BaseOnNewModel_140CC9790(NPC*);
extern "C" void Reset_140B528E0(NPC*);
extern "C" void Init_140E97B00(NPC*, bool);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" bool HasPoses_14033D9C0(Studio*);
extern "C" int NumPoses_14033DD60(Studio*);
extern "C" const int* Pose_14033DD80(Studio*, int);
extern "C" int Compare_140466D30(const char*, const char*);

DECOMP_NOINLINE int LookupPose(NPC*, Studio* studio, const char* name)
{
    if (!studio || !HasPoses_14033D9C0(studio))
        return 0;
    for (int i = 0; i < NumPoses_14033DD60(studio); ++i)
    {
        const int* pose = Pose_14033DD80(studio, i);
        if (!Compare_140466D30(reinterpret_cast<const char*>(pose) + *pose, name))
            return i;
    }
    return -1;
}

FORCEINLINE int Lookup(NPC* npc, const char* name)
{
    const int index = npc->modelIndex;
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, index))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    return LookupPose(npc, studio && studio->header ? studio : nullptr, name);
}
}

// @decomp va=0x140e8a0e0 symbol=InitPoseParameters_140E8A0E0 status=cleaned name=shared_vfunc_e8a0e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitPoseParameters_140E8A0E0(NPC* npc)
{
    npc->pitch = Lookup(npc, "aim_pitch");
    npc->yaw = Lookup(npc, "aim_yaw");
    npc->moveYaw = Lookup(npc, "move_yaw");
    npc->sprintTilt = Lookup(npc, "sprinttilt");
}

// @decomp va=0x140e82600 symbol=ActorOnNewModel_140E82600 status=cleaned name=ActorOnNewModel subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActorOnNewModel_140E82600(NPC* npc)
{
    BaseOnNewModel_140CC9790(npc);
    npc->propGun = npc->methods->LookupAttachment(npc, "PROPGUN");
    npc->propGunAlt = npc->methods->LookupAttachment(npc, "PROPGUN_ALT");
    Reset_140B528E0(npc);
    if (!npc->initialized)
        Init_140E97B00(npc, true);
    int index = npc->modelIndex;
    void* model = index > 0 ? g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, index) : nullptr;
    const char* name = model ? g_Models_14D4EC360->methods->GetModelName(g_Models_14D4EC360, model) : nullptr;
    if (!name || !*name)
    {
        ScriptError_1408DDB70("Creating CAI_BaseActor with no model");
        return;
    }
    npc->bodyYaw = Lookup(npc, "body_yaw");
    npc->spineYaw = Lookup(npc, "spine_yaw");
    npc->neckTrans = Lookup(npc, "neck_trans");
    npc->headYaw = Lookup(npc, "head_yaw");
    npc->headPitch = Lookup(npc, "head_pitch");
    npc->headRoll = Lookup(npc, "head_roll");
    npc->gestureHeight = Lookup(npc, "gesture_height");
    npc->gestureWidth = Lookup(npc, "gesture_width");
    npc->headFocus = npc->methods->LookupAttachment(npc, "HEADFOCUS");
    npc->chestFocus = npc->methods->LookupAttachment(npc, "CHESTFOCUS");
    npc->offset = npc->methods->LookupAttachment(npc, "OFFSET");
}
} // namespace src_u0

// --- Merged from an1_save_large.cpp ---
namespace src_u1 {
// Server AI save NPC.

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
} // namespace src_u1
