// @decomp-ltcg
// Source Engine materialsystem: render context material binding helper.
#include "tier0/platform.h"

namespace
{
struct MatCtx_rc
{
    u8 pad00[0x120];
    void* curMat;     // +0x120
    u16 curMatFlags;  // +0x128
    u8 pad12a[0x06];
    void* prevMat;    // +0x130
    u16 prevMatFlags; // +0x138
};

extern "C" void* g_pErrorMaterial_14c1df3a8;
extern "C" u8 g_TrackBind_14d3f143c;
extern "C" void Mat_OnBind_14040be10(void* pMat, u16 zero, void* nextMat);
} // namespace

// @decomp va=0x1403d3690 symbol=CMatRenderContext_vfunc3 status=cleaned name=CMatRenderContext::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc3(MatCtx_rc* self, void* pMat)
{
    self->prevMat = self->curMat;
    self->prevMatFlags = self->curMatFlags;
    void* errMat = g_pErrorMaterial_14c1df3a8;
    void* nextMat = pMat ? pMat : errMat;
    self->curMat = nextMat;
    self->curMatFlags = 0;
    if (g_TrackBind_14d3f143c && nextMat != errMat)
    {
        Mat_OnBind_14040be10(pMat, 0, nextMat);
    }
}
