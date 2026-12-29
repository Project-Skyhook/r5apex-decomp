// Source Engine engine: CModelRender::DrawQueuedModelEntries implementation.
#include "tier0/platform.h"

namespace
{
struct ConVar
{
    byte reserved[0x68];
    float value;
};

struct RenderEntry
{
    byte reserved0[0x70];
    byte renderData[0x20];
    u64 duration;
    byte reserved1[0x200];
    void* handle;
    byte reserved2[0x200];
    byte drawData[0x10];
};

static_assert(sizeof(RenderEntry) == 0x4b0, "Render entry layout");

struct ModelRenderer
{
    struct Methods
    {
        void* reserved[21];
        void (*DrawEntry)(ModelRenderer*, void*, RenderEntry*, void*, void*, float, float, float);
    }* methods;
};

extern "C" ConVar* g_StartThreshold_141739658;
extern "C" ConVar* g_FullThreshold_141737628;
extern "C" RenderEntry* g_Entries_160676EA0;
extern "C" int g_EntryCount_160676EB8;
extern "C" double g_TimerScale_14D40BAC0;
}

// @decomp va=0x140244a60 symbol=DrawQueuedModelEntries_140244A60 status=cleaned name=CModelRender::DrawQueuedModelEntries subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawQueuedModelEntries_140244A60(ModelRenderer* renderer, void* context)
{
    if (!g_EntryCount_160676EB8)
        return;

    const float start = g_StartThreshold_141739658->value;
    const float full = g_FullThreshold_141737628->value;
    const float inverse = 1.0f / (full - start);
    for (int i = 0; i < g_EntryCount_160676EB8; ++i)
    {
        const float time = static_cast<float>(g_Entries_160676EA0[i].duration * g_TimerScale_14D40BAC0);
        if (time > start)
        {
            float intensity;
            float remainder;
            if (time >= full)
            {
                intensity = 1.0f;
                remainder = 0.0f;
            }
            else
            {
                intensity = (time - start) * inverse;
                remainder = 1.0f - intensity;
            }
            RenderEntry& entry = g_Entries_160676EA0[i];
            renderer->methods->DrawEntry(renderer, context, &entry, entry.renderData, entry.drawData,
                                         intensity, remainder, 0.0f);
        }
    }

    for (int i = g_EntryCount_160676EB8 - 1; i >= 0; --i)
        g_Entries_160676EA0[i].handle = nullptr;
    g_EntryCount_160676EB8 = 0;
}
