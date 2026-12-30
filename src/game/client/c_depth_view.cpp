// @decomp-ltcg
#include "mathlib/vector.h"
#include "game/client/c_depth_view.h"

using ClientDepth::View;

static DECOMP_NOINLINE void BuildDepthMatrices_1405D9240(View* view)
{
    ClientDepth::BuildMatrices(view);
}

extern "C" void SubmitDepth_1405D8430(void*, void*, byte*, byte*, byte*, void*, int, unsigned, int, int, Vector);

// @decomp va=0x1405d9440 symbol=BuildDepthView_1405D9440 status=cleaned name=BuildDepthView subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildDepthView_1405D9440(void* self, void* camera, const Vector& position,
    int enabled, bool extra, int width, bool last, int height, View* view, void* output, int count)
{
    unsigned flags;
    if (!enabled)
        flags = 1;
    else
        flags = 7u | (extra ? 8 : 0) | (last ? 16 : 0);
    view->flags = flags;
    BuildDepthMatrices_1405D9240(view);
    auto data = reinterpret_cast<byte*>(view);
    SubmitDepth_1405D8430(self, camera, data + 0x40, data + 0x64b80, data + 0x65800,
                          output, count, flags, width, height, position);
    view->submittedFlags = view->flags;
}
