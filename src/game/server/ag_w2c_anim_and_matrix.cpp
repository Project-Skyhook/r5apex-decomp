// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server animation dispatch and cached inverse matrix update helpers.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2CAnimAndMatrix
{

struct Matrix3x4
{
    __m128 row[3];
};
static_assert(sizeof(Matrix3x4) == 0x30, "Matrix3x4 size");

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct CModelInfoVtbl
{
    u8 pad00[0x08];
    void* (*GetModel)(void*, s32); // +0x08
};

struct CModelInfo
{
    CModelInfoVtbl* vtable;
};

struct CStudioHdr
{
    u8 pad00[0x08];
    void* m_pStudioHdr; // +0x08
};

struct CBaseEnt
{
    u8 pad00[0xde];
    s16 m_nModelIndex;              // +0xde
    u8 padE0[0x150];
    u32 m_iEFlags;                  // +0x230
    u8 pad234[0x1cc];
    Matrix3x4 m_rgflCoordinateFrame; // +0x400
    u8 pad430[0xba8];
    CStudioHdr* m_pStudioHdr;       // +0xfd8
    s32 m_nAnimFlag;                // +0xfe0
    u8 padFE4[0x45c];
    Matrix3x4 m_mat1440;            // +0x1440
    Matrix3x4 m_mat1470;            // +0x1470
    float m_flLastMatTime;          // +0x14a0
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern CModelInfo* g_pModelInfo_14D4EC360;
    extern u8 g_Callback_140B388E0;

    void LockStudioHdr_140B4F170(CBaseEnt* self);
    void AnimDispatch_140B405D0(s32 flag, void* cb, CStudioHdr* hdr, s32 arg, bool b, void* p, s32 z, s32 animFlag);
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
    void MatrixInvert_14042B730(const Matrix3x4* in, Matrix3x4* out);
    void MatrixConcat_14042BF70(const Matrix3x4* a, const Matrix3x4* b, Matrix3x4* out);
}

// @decomp va=0x140cc53a0 symbol=Entity_DispatchAnim_140CC53A0 status=cleaned name=sub_140cc53a0 subsys=server_and_world
// Ensures the studio header is locked when a model is present and dispatches the animation callback.
extern "C" DECOMP_NOINLINE void Entity_DispatchAnim_140CC53A0(CBaseEnt* self, s32 arg)
{
    s32 animFlag = self->m_nAnimFlag;
    if (!self->m_pStudioHdr)
    {
        s32 mdlIdx = self->m_nModelIndex;
        if (g_pModelInfo_14D4EC360->vtable->GetModel(g_pModelInfo_14D4EC360, mdlIdx))
            LockStudioHdr_140B4F170(self);
    }
    CStudioHdr* hdr = (self->m_pStudioHdr && self->m_pStudioHdr->m_pStudioHdr) ? self->m_pStudioHdr : nullptr;
    AnimDispatch_140B405D0(1, &g_Callback_140B388E0, hdr, arg, false, nullptr, 0, animFlag);
}

// @decomp va=0x140c1bfc0 symbol=UpdateCachedMatrix_140C1BFC0 status=cleaned name=sub_140c1bfc0 subsys=server_and_world
// Recomputes the cached inverse-transformed matrix once per simulation timestamp.
extern "C" DECOMP_NOINLINE void UpdateCachedMatrix_140C1BFC0(CBaseEnt* self)
{
    float curtime = gpGlobals_14D4EC368->curtime;
    if (self->m_flLastMatTime == curtime)
        return;
    self->m_flLastMatTime = curtime;
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    Matrix3x4 src = self->m_rgflCoordinateFrame;
    Matrix3x4 inv;
    MatrixInvert_14042B730(&src, &inv);
    MatrixConcat_14042BF70(&self->m_mat1440, &inv, &self->m_mat1470);
}

} // namespace AgW2CAnimAndMatrix
