// @decomp-ltcg

// Register an activity in the client activity table.
#include "tier0/platform.h"

namespace ClientActivities
{
struct Entry
{
    s32 id;
    u16 sym;
    u16 flags;
};

struct Table
{
    Entry* data;
};

extern "C" Table g_Table_1647BEE50;
extern "C" void* volatile g_SymTable_1647D8B58;
extern "C" s32 g_MaxId_14D4D9650;
extern "C" s32 AppendGlyphSlot_140533710(Table*);
extern "C" u16 InsertName_1401B4CB0(void*, const char*, s32*);
}
using namespace ClientActivities;
struct ActivityFlags { u8 shared; };

// @decomp va=0x1407ba140 symbol=RegisterActivity_1407BA140 status=cleaned name=sub_1407ba140 subsys=client_entities
extern "C" DECOMP_NOINLINE Entry* RegisterActivity_1407BA140(const char* name, s32 id, ActivityFlags flag)
{
    // This build receives the shared flag but initializes both flag bytes to zero.
    const u8 shared = flag.shared;
    (void)shared;
    s32 idx = AppendGlyphSlot_140533710(&g_Table_1647BEE50);
    Entry& entry = g_Table_1647BEE50.data[idx];
    static_cast<volatile s32&>(entry.id) = id;
    s32 symbolIndex = idx;
    entry.sym = InsertName_1401B4CB0(g_SymTable_1647D8B58, name, &symbolIndex);
    entry.flags = 0;
    if (id > g_MaxId_14D4D9650)
        g_MaxId_14D4D9650 = id;
    return &entry;
}
