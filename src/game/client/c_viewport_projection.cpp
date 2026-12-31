// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"
#include <xmmintrin.h>

namespace
{
struct ViewportContext
{
    struct Methods
    {
        void* reserved[0x1d0 / 8];
        void (*LoadIdentity)(ViewportContext*, int);
        void* reserved1;
        void (*LoadMatrix)(ViewportContext*, int, const VMatrix*);
        void* reserved2;
        void (*SetViewport)(ViewportContext*, int, int, int, int);
    }* methods;
};
}

// @decomp va=0x14075ad50 symbol=SetViewportProjection_14075AD50 status=cleaned name=SetViewportProjection subsys=client_entities
extern "C" DECOMP_NOINLINE void SetViewportProjection_14075AD50(ViewportContext* self, const int* rect)
{
    self->methods->SetViewport(self, rect[0], rect[1], rect[2], rect[3]);

    const float width = float(rect[2]);
    const float height = float(rect[3]);
    const float x = 1.0f / (0.0f - width);
    const float y = 1.0f / (height - 0.0f);
    alignas(16) VMatrix matrix = {
        -2.0f * x, 0.0f, 0.0f, (width + 0.0f) * x,
        0.0f, -2.0f * _mm_cvtss_f32(_mm_set_ss(y)), 0.0f, (height + 0.0f) * _mm_cvtss_f32(_mm_set_ss(y)),
        0.0f, 0.0f, 1.0f / 199998.0f, 0.5f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    self->methods->LoadMatrix(self, 2, &matrix);
    self->methods->LoadIdentity(self, 1);
    self->methods->LoadIdentity(self, 0);
}
