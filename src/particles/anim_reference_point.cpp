// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
}

extern "C" EntHandleEntry g_EntityList_14241f1a8[];
extern "C" void  DevWarning_8ddb70(const char* fmt, ...);
extern "C" s32   CBaseAnimating_LookupSeqChecked(u8* ent, const char* name);
extern "C" void  ReleaseAnimationState_140CC9420(u8* ent);
extern "C" void  Entity_PlayAnim_140b455d0(void* ent, s32 idx, void* a, void* b, float c);

// @decomp va=0x140b45500 symbol=Anim_PlayWithRefPoint_140B45500 status=cleaned name=sub_140b45500 subsys=particles
extern "C" DECOMP_NOINLINE void Anim_PlayWithRefPoint_140B45500(
    u8* self, const char* animName, void* a, void* b, float blend)
{
    const auto& h = *reinterpret_cast<const u32*>(self + 0x310);
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ent)
        {
            DevWarning_8ddb70("Anim_PlayWithRefPoint cannot be used while parented.\n");
            return;
        }
    }
    s32 seq = CBaseAnimating_LookupSeqChecked(self, animName);
    if (seq == -1)
    {
        ReleaseAnimationState_140CC9420(self);
        const char* name = *reinterpret_cast<const char**>(self + 0x68);
        DevWarning_8ddb70("Anim_PlayWithRefPoint: Anim Sequence '%s' not found for model '%s'", animName, name ? name : "");
        return;
    }
    Entity_PlayAnim_140b455d0(self, seq, a, b, blend);
}
