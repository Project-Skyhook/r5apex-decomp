#include "tier0/platform.h"

namespace
{
struct PlayerQueryState
{
    u8 pad00[0x98];
    u32 m_flags98;
    u8 pad9C[0x1C];
    s32 originBits[3];
    u8 padC4[0x394];
    u8 collision[1];
    u8 pad459[0x1DE7];
    u8* settings;
    u8 pad2248[0x3E4];
    s32 m_n262C;
};

extern "C" void* GetBoundsMin_14086BC40(PlayerQueryState*);
extern "C" void* GetBoundsMax_14086BCA0(PlayerQueryState*);
extern "C" void SetCollisionBounds_1407EFEA0(void*, void*, void*);
extern "C" bool Dispatch_1408DE750(PlayerQueryState*, void*, void*, const float*, const float*);
extern "C" u32 g_OriginOffsetA_142388368, g_OriginOffsetB_142387ECC;
}

// @decomp va=0x1408df6f0 status=cleaned name=SetupAndDispatchEntityQuery subsys=client_entities symbol=SetupAndDispatchEntityQuery_1408DF6F0
extern "C" DECOMP_NOINLINE bool SetupAndDispatchEntityQuery_1408DF6F0(PlayerQueryState* self, void* a, void* b, const float* c, const float* d)
{
    self->m_flags98 |= 2;
    self->m_n262C = 2;
    s32* vec = reinterpret_cast<s32*>(self->settings + g_OriginOffsetB_142387ECC + g_OriginOffsetA_142388368);
    self->originBits[0] = vec[0];
    self->originBits[1] = vec[1];
    self->originBits[2] = vec[2];
    void* x = GetBoundsMin_14086BC40(self);
    void* y = GetBoundsMax_14086BCA0(self);
    SetCollisionBounds_1407EFEA0(self->collision, x, y);
    return Dispatch_1408DE750(self, a, b, c, d);
}
