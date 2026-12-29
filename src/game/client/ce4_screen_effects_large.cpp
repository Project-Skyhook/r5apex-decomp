#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CScreenSpaceEffectManager::InitScreenSpaceEffects.
// ---------------------------------------------------------------------------

namespace
{
struct Effect
{
    virtual void Init() = 0;
    virtual void Shutdown() = 0;
    virtual void SetParameters(void*) = 0;
    virtual void Render(int, int, int, int) = 0;
    virtual void Enable(bool) = 0;
    virtual bool IsEnabled() = 0;
};
struct Manager
{
    virtual void Init() = 0;
    virtual void Shutdown() = 0;
    virtual Effect* Find(const char*) = 0;
};
struct Registration
{
    const char* name;
    Effect* effect;
    Registration* next;
};
struct CommandLine
{
    struct Methods
    {
        void* slots[11];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};

extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" Registration* g_Effects_14D44BBA8;
}

// @decomp va=0x1407449e0 symbol=InitScreenSpaceEffects_1407449E0 status=cleaned name=CScreenSpaceEffectManager::InitScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void InitScreenSpaceEffects_1407449E0(Manager* self)
{
    CommandLine* args = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (args->methods->FindParm(args, "-filmgrain"))
        self->Find("filmgrain")->Enable(true);

    for (Registration* it = g_Effects_14D44BBA8; it; it = it->next)
    {
        Effect* effect = it->effect;
        if (effect)
        {
            bool enabled = effect->IsEnabled();
            effect->Init();
            effect->Enable(enabled);
        }
    }
}
