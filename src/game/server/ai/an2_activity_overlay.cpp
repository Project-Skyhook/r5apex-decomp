// Server AI start activity overlay.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[468];
        int (*SelectLayerActivity)(NPC*, int, bool);
    }* methods;
    byte base[0x5ad0 - 8];
    byte modifiers[0x48];
    int modifierCount;
    byte pad[0x5b40 - 0x5b1c];
    int settings;
    byte state[0x5bfc - 0x5b44];
    unsigned flags;
    byte overlay[0x5cf4 - 0x5c00];
    float layerStartTime;
};
struct Settings
{
    byte pad[0x1a55];
    bool overlayEnabled;
    byte reserved[0x1e10 - 0x1a56];
};
struct Globals
{
    byte pad[0x10];
    float time;
};
}
extern "C" Settings* g_AI_ActivitySettings;
extern "C" Globals* g_AI_ActivityGlobals;
extern "C" int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern "C" int FindLayer_140CCEBD0(NPC*, int);
extern "C" void RemoveLayer_140CCED40(NPC*, int, float, float);
extern "C" void AddLayer_140CCE370(NPC*, int, int, bool, int);

// @decomp va=0x140edc250 symbol=StartActivityOverlay status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void StartActivityOverlay(NPC* self, int context)
{
    if (g_AI_ActivitySettings[self->settings].overlayEnabled && !(self->flags & 0x100000))
    {
        const int activity = self->methods->SelectLayerActivity(self, context, true);
        const int sequence = SelectSequence_140B4C6F0(self, activity, self->modifiers, self->modifierCount);
        if (sequence != -1)
        {
            const int previous = FindLayer_140CCEBD0(self, activity);
            if (previous != -1)
                RemoveLayer_140CCED40(self, previous, 0.2f, 0.0f);
            AddLayer_140CCE370(self, activity, sequence, true, 0);
            self->layerStartTime = g_AI_ActivityGlobals->time;
        }
    }
}
