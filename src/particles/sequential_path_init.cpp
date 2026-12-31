#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

#include "tier0/platform.h"
#include <cfloat>

namespace
{
struct SequentialPathConfig
{
    u8 pad_00[0x78];
    s32 startPoint;
    s32 endPoint;
    u8 pad_80[0x10];
    f32 count;
    bool useParticleCount;
    u8 pad_95;
    bool useControlPointRange;
    u8 pad_97;
    bool reverse;
};
struct SequentialPathCollection
{
    u8 pad_00[0x5c];
    s32 particleCount;
};
struct SequentialPathContext
{
    f32 position;
    f32 step;
    f32 extent;
};
}

// @decomp va=0x140aba7e0 size=197 symbol=InitializeSequentialPath_140ABA7E0 status=cleaned name=C_INIT_CreateSequentialPath::vfunc_5 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeSequentialPath_140ABA7E0(
    const SequentialPathConfig* config, const SequentialPathCollection* collection, SequentialPathContext* context)
{
    [&]() -> void
    {
        context->position = 0.0f;
        const f32 count = config->useParticleCount ? static_cast<f32>(collection->particleCount) : config->count;
        f32 extent = 1.0f;
        const f32 step = count > extent ? (1.0f - FLT_EPSILON) / (count - extent) : 0.0f;
        context->step = step;
        context->extent = extent;

        if (config->useControlPointRange)
        {
            const s32 pointCount = config->endPoint - config->startPoint;
            if (pointCount > 0 && count > extent)
            {
                extent = static_cast<f32>(pointCount);
                context->extent = extent;
                context->step = extent * step;
            }
            else
            {
                context->step = 0.0f;
            }
        }
        if (config->reverse && context->step > 0.0f)
        {
            const f32 reversedStep = context->step * -1.0f;
            context->position = extent;
            context->step = reversedStep;
            context->extent = extent * -1.0f;
        }
    }();
}
