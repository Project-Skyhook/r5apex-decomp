#include "tier0/platform.h"


namespace
{
struct MaterialLayerSet
{
    s32 count;
    byte pad04[0xc];
    s16* ids;
    byte pad18[8];
    void* extra;
};

struct MaterialLayerNode
{
    byte pad00[0x4e];
    u16 flags;
    byte pad50[8];
};

extern "C" MaterialLayerNode** g_Pages_167200588;
extern "C" s16 g_Base_141322F68;

static FORCEINLINE void UpdateLayerMode(s32 id, s32 base, byte mode)
{
    const u32 index = id - base;
    auto& flags = g_Pages_167200588[index >> 7][index & 127u].flags;
    flags &= 0xfffc;
    flags |= mode;
}
}

// @decomp va=0x1403ccd10 symbol=Material_SetLayerModes status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Material_SetLayerModes(MaterialLayerSet* material, byte mode)
{
    u32 i = 0;
    if (material->count <= 0)
        return;
    const s32 base = g_Base_141322F68;
    do
    {
        UpdateLayerMode(material->ids[i], base, mode);
        if (material->extra)
        {
            const auto alternate = material->count + (i + material->count * 2);
            UpdateLayerMode(material->ids[alternate], base, mode);
        }
    } while (static_cast<s32>(++i) < material->count);
}
