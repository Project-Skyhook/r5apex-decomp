#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Model
{
    u8 pad0[0xc8];
    s32 val; // 0xc8
};

struct ModelList
{
    u8 pad0[0x68];
    u8* entries;    // 0x68
    u8 pad70[0x10];
    s32 count;      // 0x80
};

struct ModelGroup
{
    u8 pad0[0x08];
    Model* primary; // 0x08
    ModelList* list;      // 0x10
    Model** cache;      // 0x18
    u8 pad20[0x10];
    s32 cacheCount;               // 0x30
    u32 pad34;
    s32 cacheGen;                 // 0x38
    u32 pad3c;
    s32* pGen;                    // 0x40
};

struct ModelCache
{
    struct Vtbl
    {
        void* pad0[13];
        Model* (*GetItem)(ModelCache*, u16, s32); // +0x68
    }* vtbl;
};

extern "C" ModelCache* g_ModelCache_14D40B328; // 0x14d40b328
extern "C" s32 g_ModelGroupWarnCount_1696A9E78; // 0x1696a9e78

}

// @decomp va=0x14033df50 symbol=ModelGroup_GetMinValue status=cleaned name=ModelGroup::GetMinValue subsys=network
extern "C" DECOMP_NOINLINE s32 ModelGroup_GetMinValue(ModelGroup* self)
{
    if (!self->list)
        return self->primary->val;

    unsigned minValBits;
    _addcarry_u32(0, self->primary->val, 0, &minValBits);
    s32 minVal = static_cast<s32>(minValBits);

    for (s32 i = 1; i < self->list->count; ++i)
    {
        if (self->cacheGen != *self->pGen)
        {
            memset(self->cache, 0, (size_t)self->cacheCount * sizeof(void*));
            self->cacheGen = *self->pGen;
        }
        Model* child;
        if (i >= 0 && i < self->cacheCount)
        {
            child = self->cache[i];
            if (!child)
            {
                u16 id = *reinterpret_cast<u16*>(self->list->entries + (s64)i * 0xf0);
                child = g_ModelCache_14D40B328->vtbl->GetItem(g_ModelCache_14D40B328, id, 0);
                self->cache[i] = child;
            }
        }
        else
        {
            s32 count = g_ModelGroupWarnCount_1696A9E78;
            if (count < 5)
                g_ModelGroupWarnCount_1696A9E78 = count + 1;
            child = self->primary;
        }
        s32 value = child->val;
        if (minVal < value) value = minVal;
        minVal = value;
    }
    return minVal;
}
