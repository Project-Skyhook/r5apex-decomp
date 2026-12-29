// Server AI actor on new model.
// @decomp-ltcg
#include "tier0/platform.h"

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
    byte pad4[0x63f0 - 0x1794];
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
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, npc->modelIndex))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    return LookupPose(npc, studio && studio->header ? studio : nullptr, name);
}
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
