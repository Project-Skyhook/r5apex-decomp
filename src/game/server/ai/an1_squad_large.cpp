// Server AI init sleep, weapon direction, set squad, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Weapon
{
    byte pad[0x2216];
    bool useAttachment;
};
struct Input
{
    byte pad[16];
    const char* name;
    byte pad2[12];
    int type;
};
struct NPC
{
    struct Methods
    {
        void* slots[85];
        bool (*IsMoving)(NPC*);
        void* pad[386 - 86];
        void (*Init)(NPC*);
    }* methods;
    byte pad[0xdc0 - 8];
    bool animating;
    byte pad2[0x59c8 - 0xdc1];
    float lastRealThinkTime;
    byte pad3[0x5aa4 - 0x59cc];
    int sleepState, sleepFlags;
    byte pad4[0x5ad0 - 0x5aac];
    unsigned short modifiers[36];
    long long modifierCount;
    byte pad5[0x5bf8 - 0x5b20];
    unsigned capabilities;
    byte pad6[0x5dd0 - 0x5bfc];
    void* squad;
    const char* squadName;
    byte pad7[0x5e64 - 0x5de0];
    Vector lastAutoMoveDelta;
    byte pad8[0x63ff - 0x5e70];
    bool allowPushDuringAnim;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void SetThink_140B5E900(NPC*, void*);
extern "C" void Sleep_140E8FB80(NPC*);
extern "C" int Attachment_140FF8B50(Weapon*);
extern "C" void AttachmentMatrix_140CC8140(Weapon*, int, float (*)[4]);
extern "C" void LeaveSquad_140CA3DE0(void*, NPC*);
extern "C" void* JoinSquad_140E85C60(NPC*, NPC*, const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int LookupSequence_140B48740(NPC*, const char*);
extern "C" int AddLayer_140CCE1B0(NPC*, int, bool, int);
extern "C" void UpdateLayer_140B439C0(NPC*, int);
}

// @decomp va=0x140e99ce0 symbol=InitSleep_140E99CE0 status=cleaned name=InitSleep subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitSleep_140E99CE0(NPC* npc)
{
    npc->methods->Init(npc);
    SetThink_140B5E900(npc, nullptr);
    if (npc->sleepState == 4)
    {
        npc->sleepFlags |= 1;
        npc->sleepState = 0;
    }
    if (npc->sleepState == 5)
    {
        npc->sleepFlags |= 2;
        npc->sleepState = 0;
    }
    if (npc->sleepState > 0)
        Sleep_140E8FB80(npc);
    npc->lastRealThinkTime = gpGlobals_14D4EC368->curtime;
}

// @decomp va=0x140ea1f60 symbol=WeaponDirection_140EA1F60 status=cleaned name=WeaponDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool WeaponDirection_140EA1F60(Weapon* weapon, Vector* out)
{
    if (!weapon)
        return false;
    if (!weapon->useAttachment)
        return false;
    int index = Attachment_140FF8B50(weapon);
    if (index < 0)
        return false;
    float matrix[3][4];
    AttachmentMatrix_140CC8140(weapon, index, matrix);
    out->x = matrix[0][0];
    out->y = matrix[1][0];
    out->z = matrix[2][0];
    return true;
}

// @decomp va=0x140eb90b0 symbol=SetSquad_140EB90B0 status=cleaned name=SetSquad subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetSquad_140EB90B0(NPC* npc, const Input* input)
{
    if (!(npc->capabilities & 0x40000))
        return;
    npc->squadName = input->type == 2 ? input->name : nullptr;
    if (!npc->squadName)
    {
        if (npc->squad)
        {
            LeaveSquad_140CA3DE0(npc->squad, npc);
            npc->squad = nullptr;
        }
    }
    else
        npc->squad = JoinSquad_140E85C60(npc, npc, npc->squadName);
}

// @decomp va=0x140eb9a30 symbol=AddSequenceLayer_140EB9A30 status=cleaned name=AddSequenceLayer subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddSequenceLayer_140EB9A30(NPC* npc, const char* name, bool loop)
{
    int seq = LookupSequence_140B48740(npc, name);
    if (seq == -1)
    {
        ScriptError_1408DDB70("Invalid sequence: %s", name);
        return;
    }
    int layer = AddLayer_140CCE1B0(npc, seq, loop, 0);
    if (layer != -1)
        UpdateLayer_140B439C0(npc, layer);
}

// @decomp va=0x140ebb090 symbol=CanPush_140EBB090 status=cleaned name=CanPush subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanPush_140EBB090(NPC* npc)
{
    if (npc->allowPushDuringAnim && npc->animating)
        return true;
    const Vector& v = npc->lastAutoMoveDelta;
    return !npc->methods->IsMoving(npc) && v.x * v.x + v.y * v.y + v.z * v.z <= 0.0f;
}
