// @decomp-ltcg

// Register an activity in the server activity table.
#include "tier0/platform.h"

namespace ServerActivities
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

extern "C" Table g_Table_1657892E8;
extern "C" void* volatile g_SymTable_1657895E0;
extern "C" s32 g_MaxId_14D4E6F1C;
extern "C" s32 AppendGlyphSlot_140533710(Table*);
extern "C" u16 InsertName_1401B4CB0(void*, const char*, s32*);
}
using namespace ServerActivities;
struct ActivityFlags { u8 shared; };

// @decomp va=0x140b38da0 symbol=RegisterActivity_140B38DA0 status=cleaned name=sub_140b38da0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Entry* RegisterActivity_140B38DA0(const char* name, s32 id, ActivityFlags flag)
{
    // This build receives the shared flag but initializes both flag bytes to zero.
    const u8 shared = flag.shared;
    (void)shared;
    s32 idx = AppendGlyphSlot_140533710(&g_Table_1657892E8);
    Entry& entry = g_Table_1657892E8.data[idx];
    static_cast<volatile s32&>(entry.id) = id;
    s32 symbolIndex = idx;
    entry.sym = InsertName_1401B4CB0(g_SymTable_1657895E0, name, &symbolIndex);
    entry.flags = 0;
    if (id > g_MaxId_14D4E6F1C)
        g_MaxId_14D4E6F1C = id;
    return &entry;
}
