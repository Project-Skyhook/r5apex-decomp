#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    byte pad00[0x98];
    u32 flags;
};
struct Entry
{
    byte pad00[0x10];
    void* key;
    byte reserved[24];
};
struct List
{
    Entry* entries;
    byte pad08[0x10];
    int count;
    byte pad1C[0x4];
    List* next;
};
struct Handler
{
    struct Methods
    {
        void* pad00[2];
        void (*Apply)(Handler*, Panel*, Entry*);
    }* methods;
};
extern "C" Handler* Find_1404CF2E0(void*);
}

// @decomp va=0x1404cf5c0 symbol=Panel_ApplyVariables status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ApplyVariables(Panel* panel, List* list)
{
    do
    {
        panel->flags &= ~0x200;
        int count = list->count;
        for (int i = 0; i < count; ++i)
        {
            auto* entry = list->entries + i;
            Handler* handler = Find_1404CF2E0(entry->key);
            if (handler)
                handler->methods->Apply(handler, panel, entry);
        }
        list = list->next;
    } while (list);
}
