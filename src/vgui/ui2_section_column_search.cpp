// Source Engine vgui: vgui::SectionedListPanel::FindSectionColumn implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Column
{
    char name[172];
};

struct Section
{
    int id;
    void* header;
    Column* columns;
    byte storage[16];
    int columnCount;
    byte attributes[12];
};

struct SectionList
{
    byte panel[0x298];
    Section* sections;
    byte storage[16];
    int sectionCount;
};

__forceinline int FindSection(const SectionList* list, int id)
{
    for (int i = 0; i < list->sectionCount; ++i)
        if (list->sections[i].id == id)
            return i;
    return -1;
}
}

// @decomp va=0x1404ea700 symbol=FindSectionColumn_1404EA700 status=cleaned name=vgui::SectionedListPanel::FindSectionColumn subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindSectionColumn_1404EA700(const SectionList* list, int id, const char* name)
{
    const int section = FindSection(list, id);
    if (section < 0)
        return 0;

    const Section& entry = list->sections[section];
    for (int i = 0; i < entry.columnCount; ++i)
        if (strcmp(entry.columns[i].name, name) == 0)
            return i;
    return -1;
}
