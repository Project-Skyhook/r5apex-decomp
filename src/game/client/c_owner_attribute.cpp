#include "tier0/platform.h"

namespace
{
struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x14];
};
static_assert(sizeof(HandleEntry) == 0x20, "HandleEntry size");

struct AttributeOwner
{
    u8 pad00[0x403C];
    u32 hTargetA;       // +0x403C
    u32 hTargetB;       // +0x4040
};

extern "C"
{
    extern HandleEntry g_EntityList_141F33F58[];
    s32 FindAttr_14086E990(void* ctx, bool* outUseB);
    void ReadAttrEnt_1408899D0(void* ent, void* ctx, s32 idx, f32* out);
    void ReadAttrDefault_140889BA0(void* ctx, s32 idx, f32* out);
}

static FORCEINLINE void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry* e = &g_EntityList_141F33F58[static_cast<u16>(h)];
        if (e->serial == (h >> 16))
            return e->ent;
    }
    return nullptr;
}
}



// @decomp va=0x14086ec80 size=170 status=cleaned symbol=Owner_GetAttrFloat_14086EC80 name=Owner_GetAttrFloat subsys=client_entities
extern "C" DECOMP_NOINLINE f32 Owner_GetAttrFloat_14086EC80(AttributeOwner* self, void* ctx)
{
    bool useB;
    s32 idx = FindAttr_14086E990(ctx, &useB);
    if (idx < 0)
        return 0.0f;
    f32 result = 0.0f;
    void* ent = useB ? Resolve(self->hTargetB) : Resolve(self->hTargetA);
    if (ent)
        ReadAttrEnt_1408899D0(ent, ctx, idx, &result);
    else
        ReadAttrDefault_140889BA0(ctx, idx, &result);
    return result;
}
