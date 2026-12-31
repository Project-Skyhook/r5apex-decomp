// @decomp-ltcg
#include "tier0/memalloc.h"
#include <string.h>
#include <intrin.h>
namespace VideoOptions {
namespace
{
template<class T, class N>
struct Buffer
{
    T* data;
    u64 capacity;
    s64 grow;
    N count;
    FORCEINLINE void Purge()
    {
        count = 0;
        if (grow >= 0)
        {
            if (data)
            {
                auto* allocator = g_pMemAlloc_14D40B538;
                T* storage = data;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    storage = data;
                    g_pMemAlloc_14D40B538 = allocator;
                }
                allocator->FreeImpl(storage);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Option
{
    Buffer<char, u64> name, value;
    u64 flags;
};
struct Selector
{
    byte pad[0x4a8];
    int selected;
    byte gap[0x548 - 0x4ac];
    Buffer<Option, int> options;
};
struct Panel
{
    byte pad[0x3f0];
    Selector* mode;
    void* other;
    Selector* resolutions;
    byte gap[0x524 - 0x408];
    struct { int width, height; byte pad[12]; } modes[1];
};
struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
struct Setting { byte pad[0x6c]; int value; };
extern "C" Panel* g_Panel_14D4E6D08;
extern "C" Engine* g_Engine_14D415040;
extern "C" Setting* g_Reset_142335CF8;
extern "C" byte g_Changed_14D4DCFCF;
extern "C" void Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Rebuild_1409AD2F0(Panel*);
extern "C" void Refresh_1409AE910(Panel*);
}

// @decomp va=0x1409ac110 linkage=internal symbol=ResolutionChanged_1409AC110 status=cleaned name=VideoOptionsPanel::ResolutionChanged subsys=hud_and_rui
static DECOMP_NOINLINE void ResolutionChanged_1409AC110(void*, int, int, int, int, int width, int height)
{
    Panel* panel = g_Panel_14D4E6D08;
    int mode = panel->mode->selected;
    if (g_Reset_142335CF8->value)
        g_Engine_14D415040->methods->Execute(g_Engine_14D415040, "uiscript_reset");
    char command[256];
    Format_14047CBE0(command, sizeof(command), "uiscript_resolutionchanged %d\n", g_Changed_14D4DCFCF);
    g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
    g_Changed_14D4DCFCF = 0;
    if ((panel->modes[mode].width != width || panel->modes[mode].height != height) && !g_Reset_142335CF8->value)
    {
        auto* list = panel->resolutions;
        list->selected = 0;
        _ReadWriteBarrier();
        for (int i = list->options.count - 1; i >= 0; --i)
        {
            auto& item = list->options.data[i];
            item.value.Purge();
            item.name.Purge();
        }
        list->options.Purge();
        Rebuild_1409AD2F0(panel);
        Refresh_1409AE910(panel);
    }
}

// @decomp va=0x1409a9d10 symbol=OnResolutionChanged_1409A9D10 status=cleaned name=OnResolutionChanged_1409A9D10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void OnResolutionChanged_1409A9D10(void* context, int a, int b, int c, int width, int height)
{
    ResolutionChanged_1409AC110(context, a, b, c, 0, width, height);
}
}
