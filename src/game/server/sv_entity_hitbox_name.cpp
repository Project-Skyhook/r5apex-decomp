#include "game/shared/studio_hitboxes.h"

namespace
{
using namespace StudioHitboxes;
struct IModelInfo
{
    struct Vtbl
    {
        void* pad0;
        const void* (*GetModel)(IModelInfo*, int modelIndex); // +0x08
        void* pad1[29];
        Header* (*GetStudioModel)(IModelInfo*, const void* model); // +0xf8
    }* vtbl;
};

struct HitboxEnt
{
    u8 pad00[0xde];
    s16 modelIndex;
};

extern "C" IModelInfo* g_pModelInfo_14D4EC360;
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x140b5f1a0 symbol=Ent_GetBodygroupFromHitbox_140B5F1A0 status=cleaned name=GetBodygroupNameFromHitboxId subsys=particles
extern "C" DECOMP_NOINLINE const char** Ent_GetBodygroupFromHitbox_140B5F1A0(HitboxEnt* self, const char** out, s32 hitboxId)
{
    if (hitboxId < 0)
    {
        ScriptError_1408DDB70("GetBodygroupNameFromHitboxId: Tried to get body group name with negative hitbox %i\n", hitboxId);
        *out = nullptr;
        return out;
    }
    s32 modelIndex = self->modelIndex;
    const void* model = g_pModelInfo_14D4EC360->vtbl->GetModel(g_pModelInfo_14D4EC360, modelIndex);
    Header* hdr = g_pModelInfo_14D4EC360->vtbl->GetStudioModel(g_pModelInfo_14D4EC360, model);
    if (hdr && hdr->numSets > 0)
    {
        const s32 numSets = hdr->numSets;
        auto* sets = PointerOps::ThroughSimd(reinterpret_cast<HitboxSet*>(reinterpret_cast<u8*>(hdr) + hdr->offset));
        s32 i = 0;
        do
        {
            if (sets[i].count > hitboxId)
            {
                auto* boxes = reinterpret_cast<Hitbox*>(reinterpret_cast<u8*>(&sets[i]) + sets[i].offset);
                const Hitbox& box = boxes[hitboxId];
                if (box.nameOffset)
                {
                    const char* name = reinterpret_cast<const char*>(&box) + box.nameOffset;
                    if (*name)
                    {
                        *out = name;
                        return out;
                    }
                }
            }
            ++i;
        } while (i < numSets);
    }
    *out = nullptr;
    return out;
}
