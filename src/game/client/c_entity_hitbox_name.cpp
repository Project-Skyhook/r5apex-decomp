#include "game/shared/studio_hitboxes.h"

namespace
{
using namespace StudioHitboxes;
struct IModelInfo
{
    struct Vtbl
    {
        void* pad0[31];
        Header* (*GetStudioModel)(IModelInfo*, const void* model); // +0xf8
    }* vtbl;
};

struct IRenderable
{
    struct Vtbl
    {
        void* pad0[11];
        const void* (*GetModel)(IRenderable*); // +0x58
    }* vtbl;
};

struct HitboxEnt
{
    u8 pad00[0x10];
    IRenderable renderable;
};

extern "C" IModelInfo* g_pModelInfo_14D413E20;

extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1407d9bf0 symbol=Ent_GetBodygroupFromHitbox_1407D9BF0 status=cleaned name=GetBodygroupNameFromHitboxId subsys=animation
extern "C" DECOMP_NOINLINE const char** Ent_GetBodygroupFromHitbox_1407D9BF0(HitboxEnt* self, const char** out, s32 hitboxId)
{
    if (hitboxId < 0)
    {
        ScriptError_1408DDB70("GetBodygroupNameFromHitboxId: Tried to get body group name with negative hitbox %i\n", hitboxId);
        *out = nullptr;
        return out;
    }
    const void* model = self->renderable.vtbl->GetModel(&self->renderable);
    Header* hdr = g_pModelInfo_14D413E20->vtbl->GetStudioModel(g_pModelInfo_14D413E20, model);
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
