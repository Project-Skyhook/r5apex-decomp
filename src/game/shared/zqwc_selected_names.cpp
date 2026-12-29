// Shared weapons: pushes selected weapon mod names as a Squirrel array.
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::VM;

struct NameIndex
{
    s16 index;
    byte reserved[6];
};
struct NameTable
{
    byte prefix[0x2450];
    NameIndex names[(0x4550 - 0x2450) / sizeof(NameIndex)];
    u32 count;
};
struct NameSelection
{
    byte prefix[0x120c];
    u32 selected;
    byte reserved[0x1228 - 0x1210];
    NameTable* table;
};
extern "C" const char** g_modNames_165C4D1B8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Append_1410621F0(VM*, int);
}

// @decomp va=0x140fabf80 symbol=PushSelectedNames_140FABF80 status=cleaned name=PushSelectedNames subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int PushSelectedNames_140FABF80(NameSelection* selection, VM* vm)
{
    NewArray_141062040(vm, 0);
    NameTable* table = selection->table;
    if (table)
    {
        for (size_t i = 0; i < table->count; ++i)
        {
            NameTable* next = table;
            if (selection->selected & (1u << i))
            {
                PushString_141061A50(vm, g_modNames_165C4D1B8[table->names[i].index], -1);
                Append_1410621F0(vm, -2);
                next = selection->table;
            }
            table = next;
        }
    }
    return 1;
}
