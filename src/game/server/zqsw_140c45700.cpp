// Server: reads and validates the IsTestMap boolean setting.
#include "tier0/platform.h"
extern "C" int g_CurrentIndex_14D4EB690;
extern "C" u8 g_TestMap_14D4EA6CC[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptNode { const char* name; int type; int pad; s64 val; };
struct ScriptEntry { u64 pad; ScriptNode* node; };

// @decomp va=0x140c45700 symbol=ReadTestMap_140C45700 status=cleaned name=ReadTestMap subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadTestMap_140C45700(int index, const ScriptEntry* entry)
{
    ScriptNode* node = entry->node;
    g_CurrentIndex_14D4EB690 = index;
    if (!node || Compare_1411C3A50(node->name, "IsTestMap"))
        return;
    if (node->type == 0x10)
        g_TestMap_14D4EA6CC[index] = node->val > 0;
    else
        Error_140464C60("Expected bool value for \"IsTestMap\" in \"%s\"\n", "scripts/vscripts/scripts.rson");
}
