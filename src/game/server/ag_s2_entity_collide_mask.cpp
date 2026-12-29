// EntityShouldCollideMask: evaluates entity solid/model-type/effect flags against a trace contents mask.
#include "tier0/platform.h"

namespace EntC41160
{
struct ModelInfo
{
    void** vtbl;
};

struct BaseEntity
{
    byte pad00[0xd8];
    u32 m_fFlags;       // +0xd8
    byte padDC[0x02];
    s16 m_nModelIndex;  // +0xde
    byte padE0[0x150];
    u32 m_iEFlags;      // +0x230
    byte pad234[0xd4];
    u8 m_MoveType;      // +0x308
    byte pad309[0x4b];
    u8 m_nSolid;        // +0x354
};

extern "C" ModelInfo* g_pModelInfo_14D4EC360;

using GetModelFn = void* (*)(ModelInfo*, s32);
using GetModelTypeFn = s32 (*)(ModelInfo*, void*);
using IsBrushFn = bool (*)(ModelInfo*, void*);
} // namespace EntC41160

// @decomp va=0x140c41160 symbol=EntityShouldCollideMask_140C41160 status=cleaned name=sub_140c41160 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool EntityShouldCollideMask_140C41160(EntC41160::BaseEntity* ent, u32 mask)
{
    using namespace EntC41160;
    if (!ent)
        return true;
    if (u8(ent->m_fFlags >> 18) & 1)
        return false;
    u8 solid = ent->m_nSolid;
    if (solid == 5)
        return true;

    s32 modelIdx = ent->m_nModelIndex;
    void* model = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
        g_pModelInfo_14D4EC360, modelIdx);
    s32 modelType = reinterpret_cast<GetModelTypeFn>(g_pModelInfo_14D4EC360->vtbl[0x60 / 8])(
        g_pModelInfo_14D4EC360, model);
    if (modelType == 1 || solid == 1 || solid == 6 || (u8(ent->m_iEFlags >> 8) & 1) || (mask & 0x02000000u))
    {
        if ((mask & 0x60080802u) ||
            reinterpret_cast<IsBrushFn>(g_pModelInfo_14D4EC360->vtbl[0x78 / 8])(g_pModelInfo_14D4EC360, model))
        {
            if ((mask & 0x4000u) || ent->m_MoveType != 8)
                return true;
        }
    }
    return false;
}
