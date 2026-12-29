// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct Text
{
    int line;
    float time, r, g, b;
    bool fixed;
};
struct Engine
{
    struct Methods
    {
        byte pad[0x658];
        void (*Print)(Engine*, Text*, const char*, ...);
    } *methods;
};
struct Variable { byte pad[0x68]; float value; };
struct Entry
{
    unsigned type : 2;
    float weight, age;
    byte pad[0xd8 - 12];
    char lines[4][256];
};
struct List
{
    int state, first;
    u64 unused;
    Entry* entries;
    u64 capacity, grow;
    int count;
};
extern "C" Variable *g_Time_14232FAB8, *g_Weight_14232FA18;
extern "C" Engine* g_Engine_14D415040;
FORCEINLINE float Ratio(float value, float max)
{
    float result;
    if (max > 0)
        result = value / max;
    else
        result = value > 0 ? 1.0f : 0.0f;
    _ReadWriteBarrier();
    return result;
}
}

// @decomp va=0x1409105e0 symbol=DrawEntries_1409105E0 status=cleaned name=CPoseDebuggerImpl::DrawEntries subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawEntries_1409105E0(List* list, int& line)
{
    Text text = {};
    _mm_storeu_ps(&text.time, _mm_setr_ps(-1,1,1,1));
    text.fixed = true;
    float time = g_Time_14232FAB8->value;
    float weight = g_Weight_14232FA18->value;
    for (int i = list->first; i < list->count; ++i)
    {
        auto& entry = list->entries[i];
        switch (entry.type & 3)
        {
        case 3:
            text.r = 1;
            text.g = 1;
            text.b = 1;
            if (entry.age > time)
                break;
        case 1:
            if (time > 0)
            {
                text.r = entry.age / time;
                text.g = 1;
                text.b = entry.age / time;
            }
            else
            {
                text.r = Ratio(entry.age, 0);
                text.g = 1;
                text.b = Ratio(entry.age, 0);
            }
            break;
        case 0:
        case 2:
            text.r = Ratio(entry.weight, weight);
            text.g = text.b = 0;
            break;
        }
        text.line = ++line;
        g_Engine_14D415040->methods->Print(g_Engine_14D415040, &text, "%s", entry.lines[0]);
        for (int j = 1; j < 4 && entry.lines[j][0]; ++j)
        {
            text.line = ++line;
            g_Engine_14D415040->methods->Print(g_Engine_14D415040, &text, "%s", entry.lines[j]);
        }
    }
    list->first = list->count;
}
