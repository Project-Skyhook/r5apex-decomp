#include "tier1/save_pointer_table.h"
#include "vscript/save_closure.h"

using namespace SavePointers;
using namespace ScriptSave;

namespace
{
struct ItemImage
{
    int kind, flags;
    int offset;
    unsigned reserved;
};
struct Item
{
    int kind;
    int flags;
    Closure* record;
};
static_assert(sizeof(ItemImage) == sizeof(Item), "Saved item stride");
}

// @decomp va=0x1410904e0 symbol=WriteItem_1410904E0 status=cleaned name=WriteItem subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteItem_1410904E0(Item* src, ItemImage* image, char** output, int flags)
{
    if (src->kind != 2)
    {
        if (src->kind == 5)
        {
            char* pointer;
            memcpy(&pointer, reinterpret_cast<char*>(image) + 8, sizeof(pointer));
            image->offset = int(pointer - g_State_1660AB2E8->base);
        }
        return;
    }
    if (src->record)
    {
        unsigned handle = PointerMap<Table*>::FindKey(reinterpret_cast<u64>(src->record));
        if (handle != ~0u)
        {
            image->offset = Lookup(handle);
        }
        else
        {
            *output += 8;
            char* dest = *output;
            image->offset = int(*output - g_SaveBase_1660AB2F0) + 1;
            PointerMap<Table*>::SetKey<u64>(reinterpret_cast<u64>(src->record), int(*output - g_SaveBase_1660AB2F0) + 1);
            memcpy(*output, src->record, sizeof(Closure));
            *output += sizeof(Closure);
            WriteClosure_14108FE90(src->record, dest, output, flags);
        }
    }
}
