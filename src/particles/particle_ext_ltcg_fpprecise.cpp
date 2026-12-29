// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: FinishBatch implementation.
#include "tier0/platform.h"
#include <emmintrin.h>

extern "C" __declspec(selectany) int _fltused = 0;

namespace
{
struct RenderEntry;
struct RenderContext;
struct RenderOperator
{
    struct Methods
    {
        void* slots[52];
        void (*RenderBatch)(RenderOperator*, RenderEntry*&, RenderEntry*, RenderContext*);
    }* methods;
};
struct ParticleDefinition
{
    byte reserved[0x228];
    RenderOperator** renderers;
};
struct ParticleCollection
{
    byte reserved[0x98];
    ParticleDefinition* definition;
};
struct RenderEntry
{
    ParticleCollection* collection;
    void* state;
    u16 renderer, group;
    u32 flags;
};
struct View
{
    float viewAxes[32];
    float transform[16], combinedTransform[16];
    byte reserved100[0x90];
    float origin[3];
    byte reserved19C[4];
    int viewport[4];
    u32 viewFlags[4];
    byte stereoLeft, stereoRight;
    byte reserved1C2[0xe];
    u32 displayIndex, flags;
    byte reserved1D8[0x28];
    bool prepared;
};
struct MatrixStack
{
    struct Methods
    {
        void* slots[52];
        void (*Push)(MatrixStack*, int);
        void* reserved1A8[2];
        void (*Load)(MatrixStack*, int, const void*);
        void* reserved1C0;
        void (*Pop)(MatrixStack*, int);
    }* methods;
};
struct RenderContext
{
    View* currentView;
    View* alternateView;
    MatrixStack* matrices;
};
static DECOMP_NOINLINE void BuildOrthoMatrix(float* dst, double left, double top, double right,
    double bottom, double nearZ, double farZ)
{
    dst[0] = static_cast<float>(2.0 / (right - left));
    dst[1] = 0.0f;
    dst[2] = 0.0f;
    dst[3] = static_cast<float>((left + right) / (left - right));
    dst[4] = 0.0f;
    dst[5] = static_cast<float>(2.0 / (bottom - top));
    dst[6] = 0.0f;
    dst[7] = static_cast<float>((top + bottom) / (top - bottom));
    dst[8] = 0.0f;
    dst[9] = 0.0f;
    dst[10] = static_cast<float>(1.0 / (nearZ - farZ));
    dst[11] = static_cast<float>(nearZ / (nearZ - farZ));
    dst[12] = 0.0f;
    dst[13] = 0.0f;
    dst[14] = 0.0f;
    dst[15] = 1.0f;
}

// Keep view setup out of line so the render path retains its call boundary.
static DECOMP_NOINLINE void PrepareAlternateView_140B14950(View* target, const View* source)
{
    const float width = static_cast<float>(source->viewport[2]);
    const float height = static_cast<float>(source->viewport[3]);
    const float axes[32] = {
         0, 0, 0, -1, 0, 0, 1, 0,
         1, 0, 0, 0, 0, -1, 0, 0,
         1, 0, 0, 0, 0, 1, 0, 0,
         0, 0, 1, 0, 0, 0, 0, 1
    };
    for (int i = 0; i < 32; ++i)
        target->viewAxes[i] = axes[i];

    const __m128 maxDimension = _mm_max_ss(_mm_set_ss(width), _mm_set_ss(height));
    const float scale = 100.0f / _mm_cvtss_f32(_mm_max_ss(maxDimension, _mm_set_ss(1.0f)));
    const float x = width * scale;
    const float y = height * scale;
    BuildOrthoMatrix(target->transform, -x, -y, x, y, -100.0, 100.0);
    for (int i = 0; i < 4; ++i)
        _mm_storeu_ps(target->combinedTransform + 4*i, _mm_loadu_ps(target->transform + 4*i));

    target->origin[0] = 0.0f;
    target->origin[1] = 0.0f;
    target->origin[2] = 0.0f;
    target->displayIndex = source->displayIndex;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(target->viewport),
        _mm_loadu_si128(reinterpret_cast<const __m128i*>(source->viewport)));
    for (int i = 0; i < 4; ++i)
        target->viewFlags[i] = source->viewFlags[i];
    target->stereoLeft = source->stereoLeft;
    target->stereoRight = source->stereoRight;
    target->flags = source->flags;
}

FORCEINLINE void RestoreView(RenderContext* context, View* view)
{
    context->currentView = view;
    context->matrices->methods->Pop(context->matrices, 4);
    context->matrices->methods->Pop(context->matrices, 1);
    context->matrices->methods->Pop(context->matrices, 2);
}
}

// @decomp va=0x140b14b20 symbol=FinishBatch_140B14B20 status=cleaned name=FinishBatch subsys=particles
extern "C" DECOMP_NOINLINE void FinishBatch_140B14B20(RenderEntry* begin, RenderEntry* end, RenderContext* context)
{
    context->matrices->methods->Push(context->matrices, 0);
    View* view = context->currentView;
    bool alternate = false;
    RenderEntry* current = begin;
    do
    {
        bool useAlternate = (current->group >> 15) != 0;
        if (useAlternate != alternate)
        {
            if (useAlternate)
            {
                if (!context->alternateView->prepared)
                {
                    PrepareAlternateView_140B14950(context->alternateView, view);
                    context->alternateView->prepared = true;
                }
                context->currentView = context->alternateView;
                context->matrices->methods->Push(context->matrices, 1);
                context->matrices->methods->Push(context->matrices, 4);
                context->matrices->methods->Load(context->matrices, 2, context->currentView->transform);
            }
            else
                RestoreView(context, view);
            alternate = useAlternate;
        }

        auto* renderer = current->collection->definition->renderers[current->renderer];
        renderer->methods->RenderBatch(renderer, current, end, context);
    } while (current != end);

    if (alternate)
        RestoreView(context, view);
    context->matrices->methods->Pop(context->matrices, 0);
}
