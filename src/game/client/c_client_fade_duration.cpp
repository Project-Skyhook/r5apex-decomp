// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{
struct Arguments
{
    int reserved;
    int count;
    byte gap[0x410];
    const char* value;
};
struct Item { byte reserved[0x460]; float duration; float end; };
struct Globals { double time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" Item** volatile g_FadeItems_1647B4FB8;
extern "C" int g_FadeCount_1647B4FD0;
extern "C" int Parse_14047C560(const char*);
}

// @decomp va=0x140753e20 symbol=SetFadeDuration_140753E20 status=cleaned name=SetFadeDuration subsys=client_entities
extern "C" DECOMP_NOINLINE void SetFadeDuration_140753E20(Arguments* args)
{
    if (args->count < 1)
        return;
    const char* value = args->count <= 1 ? "" : args->value;
    float duration = static_cast<float>(Parse_14047C560(value));
    if (duration <= 0.0f)
        duration = 0.1f;
    int i = 0;
    if (g_FadeCount_1647B4FD0 <= 0)
        return;
    Globals* globals = g_Globals_14171F448;
    do
    {
        Item** entries = g_FadeItems_1647B4FB8;
        Item* item = entries[i];
        item->duration = duration;
        item->end = static_cast<float>(globals->time + duration);
    } while (++i < g_FadeCount_1647B4FD0);
}
