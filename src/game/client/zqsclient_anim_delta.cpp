// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Header { byte pad[0xc0]; int sequences; };
struct VirtualModel { byte pad[0x20]; int sequences; };
struct Studio { void* table; Header* header; VirtualModel* model; };
struct Renderable
{
    struct Table
    {
        void* reserve[11];
        const void* (*GetModel)(Renderable*);
    }* table;
};
struct Animating
{
    struct Table
    {
        void* reserved[0x120/8];
        Animating* (*GetSource)(Animating*);
    }* table;
    byte pad0[8];
    Renderable renderable;
    byte pad1[0xc4-0x18];
    float cycle;
    byte pad2[0xf2c-0xc8];
    int sequence;
    byte pad3[4];
    float poses[1];
    byte pad4[0x10e0-0xf38];
    Studio* studio;
    byte pad5[0x14bc-0x10e8];
    int layerSequence[54];
    float layerCycle[1];
};
struct CVar { byte pad[0x6c]; int value; };
extern "C"
{
    extern CVar* g_Enabled_1422C0998;
    void UpdateStudio_1407CA870(Animating*);
    float GetCycleRate_1401D6100(Studio*,int,const float*);
}
static FORCEINLINE float CycleRate(Animating* entity,int seq)
{
    if (!entity->studio && entity->renderable.table->GetModel(&entity->renderable))
        UpdateStudio_1407CA870(entity);
    auto* studio = entity->studio;
    if (studio)
    {
        const int count = !studio->model ? studio->header->sequences : studio->model->sequences;
        if (seq < count && seq >= 0)
            return GetCycleRate_1401D6100(studio,seq,entity->poses);
    }
    return 0.1f;
}
}

// @decomp va=0x1405f3520 symbol=CalculateAnimationDelta_1405F3520 status=cleaned name=CalculateAnimationDelta subsys=client_entities
extern "C" float CalculateAnimationDelta_1405F3520(Animating* self,const float* previous,const int* layer)
{
    if (!previous || !layer || !g_Enabled_1422C0998->value)
        return 0.0f;
    float cycle = 0.0f;
    float rate = 0.0f;
    if (*layer == 0)
    {
        rate = CycleRate(self,self->sequence);
        cycle = self->cycle;
    }
    else if (auto* source = self->table->GetSource(self))
    {
        const auto slot = *layer;
        rate = CycleRate(source,source->layerSequence[slot]);
        cycle = source->layerCycle[slot];
    }
    float delta = cycle - *previous;
    if (delta < 0.0f)
        delta += 1.0f;
    delta *= rate;
    if (0.2f >= delta)
        return 0.0f;
    return delta;
}
