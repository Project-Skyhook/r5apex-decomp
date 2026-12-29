// Source Engine particles: attribute float getter with handle target lookup.
#include "tier0/platform.h"

namespace AgW4nPartBFA710
{
struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct OwnerBFA
{
    u8 pad00[0x7A80];
    u32 hTargetA;       // +0x7A80
    u32 hTargetB;       // +0x7A84
};

extern "C"
{
    extern HandleEntry g_EntityList_14241F1A8[];
    s32 FindAttr_140BFA410(void* ctx, bool* outUseB);
    void ReadAttrEnt_140C18F50(void* ent, void* ctx, s32 idx, f32* out);
    void ReadAttrDefault_140C19110(void* ctx, s32 idx, f32* out);
}

static FORCEINLINE void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16))
            return e->ent;
    }
    return nullptr;
}
} // namespace AgW4nPartBFA710

using namespace AgW4nPartBFA710;

// @decomp va=0x140bfa710 size=176 status=cleaned symbol=Owner_GetAttrFloat_140BFA710 name=sub_140bfa710 subsys=particles
extern "C" DECOMP_NOINLINE f32 Owner_GetAttrFloat_140BFA710(OwnerBFA* self, void* ctx)
{
    bool useB;
    s32 idx = FindAttr_140BFA410(ctx, &useB);
    if (idx < 0)
        return 0.0f;
    f32 result = 0.0f;
    void* ent = useB ? Resolve(self->hTargetB) : Resolve(self->hTargetA);
    if (ent)
        ReadAttrEnt_140C18F50(ent, ctx, idx, &result);
    else
        ReadAttrDefault_140C19110(ctx, idx, &result);
    return result;
}
