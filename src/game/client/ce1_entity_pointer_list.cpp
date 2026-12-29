#include "tier0/platform.h"

struct EntityPointerList {
    void** entries;
    byte reserved[16];
    int count;
};

extern EntityPointerList g_EntityPointers_16434DC40;

FORCEINLINE int FindEntityPointer(const EntityPointerList& list, const void* entity) {
    for (int index = 0; index < list.count; ++index) {
        if (list.entries[index] == entity)
            return index;
    }
    return -1;
}

// @decomp va=0x1405f5520 symbol=RemoveEntityPointer_1405F5520 status=matched name=sub_1405f5520 subsys=client_entities
extern "C" void RemoveEntityPointer_1405F5520(void* entity) {
    const int index = FindEntityPointer(g_EntityPointers_16434DC40, entity);
    if (index != -1 && g_EntityPointers_16434DC40.count > 0) {
        const int last = g_EntityPointers_16434DC40.count - 1;
        if (index != last)
            g_EntityPointers_16434DC40.entries[index] = g_EntityPointers_16434DC40.entries[last];
        --g_EntityPointers_16434DC40.count;
    }
}
