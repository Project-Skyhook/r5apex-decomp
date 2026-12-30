#include "tier0/platform.h"

namespace
{
struct Indices { u16* items; u8 reserved[16]; int count; };
extern "C" Indices g_Indices_16447ABF0;
extern "C" u8 g_Lock_164323518[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// A nonempty list requires id to be registered.
// @decomp va=0x1405c8d50 symbol=RemoveEntityIndex_1405C8D50 status=cleaned name=RemoveEntityIndex subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveEntityIndex_1405C8D50(void*, u16 id)
{
    EnterCriticalSection(g_Lock_164323518);
    Indices& list = g_Indices_16447ABF0;
    int count = list.count;
    int index;
    u16* items = list.items;
    for (int i = 0; i < count; ++i)
    {
        if (items[i] == id)
        {
            index = i;
            goto removeSlot;
        }
    }
    index = -1;
removeSlot:
    if (count > 0)
    {
        if (index != count - 1)
            items[index] = items[count - 1];
        --list.count;
    }
    LeaveCriticalSection(g_Lock_164323518);
}
