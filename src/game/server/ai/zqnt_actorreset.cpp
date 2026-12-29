#include <intrin.h>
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
    byte pad[0xde];
    short modelIndex;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x1794 - 0xfe0];
    int attachment[2];
    byte pad4[0x5a34 - 0x179c];
    unsigned flags;
    byte pad5[0x66a8 - 0x5a38];
    float goals[9];
    byte pad6[0x66e8 - 0x66cc];
    volatile int lookCount;
    byte pad7[0x6708 - 0x66ec];
    volatile int randomCount;
    byte pad8[0x6770 - 0x670c];
    volatile int headYaw, headPitch, headRoll;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" void SetPose_140CC6BD0(NPC*, Studio*, int, float);
extern "C" void Reset_140CC7490(NPC*, void*, void*, void*, bool, bool, bool, bool);
static FORCEINLINE void ResetPose(NPC* npc, int index)
{
    int model = npc->modelIndex;
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, model))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    SetPose_140CC6BD0(npc, studio && studio->header ? studio : nullptr, index, 0.0f);
}
}

// @decomp va=0x140e82f10 symbol=Actor_Reset_140E82F10 status=cleaned name=Actor_Reset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Actor_Reset_140E82F10(NPC* npc, void* origin, void* angles, void* velocity,
    bool a, bool b, bool c, bool d)
{
    npc->lookCount = 0;
    npc->randomCount = 0;
    _ReadWriteBarrier();
    ResetPose(npc, npc->headYaw);
    ResetPose(npc, npc->headPitch);
    ResetPose(npc, npc->headRoll);
    for (int i = 0; i < 6; ++i)
        npc->goals[i] = 0.f;
    npc->goals[6] = 0.f;
    npc->goals[7] = 0.f;
    npc->goals[8] = 0.f;
    Reset_140CC7490(npc, origin, angles, velocity, a, b, c, d);
    npc->attachment[0] = npc->attachment[1] = -1;
    npc->flags |= 2;
}
