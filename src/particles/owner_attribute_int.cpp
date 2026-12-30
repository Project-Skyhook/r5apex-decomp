#include <intrin.h>
// Source Engine particles: attribute int getter with handle target lookup.
#include "tier0/platform.h"

namespace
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
    void ReadAttrIntEnt_140C18EA0(void* ent, void* ctx, s32 idx, s32* out);
    void ReadAttrIntDefault_140C19070(void* ctx, s32 idx, s32* out);
}

static FORCEINLINE void* Resolve(u32 h)
{
    _addcarry_u32(0, 0, h, &h);
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ent;
}
} // namespace

// @decomp va=0x140bfa650 size=178 status=cleaned symbol=Owner_GetAttrInt_140BFA650 name=sub_140bfa650 subsys=particles
extern "C" DECOMP_NOINLINE s32 Owner_GetAttrInt_140BFA650(OwnerBFA* self, void* ctx)
{
    bool useB;
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(ctx), &address);
    ctx = reinterpret_cast<void*>(address);
    s32 idx = FindAttr_140BFA410(ctx, &useB);
    if (idx < 0)
        return 0;
    s32 result = 0;
    void* ent = useB ? Resolve(self->hTargetB) : Resolve(self->hTargetA);
    if (ent)
        ReadAttrIntEnt_140C18EA0(ent, ctx, idx, &result);
    else
        ReadAttrIntDefault_140C19070(ctx, idx, &result);
    return result;
}
