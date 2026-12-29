// Source Engine game/shared: ScriptMenu::AppendIndexedPointer implementation.
#include "tier0/platform.h"

namespace
{
struct PointerArray
{
    void** data;
    s64 capacity;
    s64 growth;
    s32 size;
};
struct Record
{
    byte reserved[0x28];
    PointerArray* pointers;
};
struct RecordIndex
{
    byte reserved[0x3e0];
    Record* records;
};

extern "C" void GrowPointerArray_14029F440(PointerArray*);
}

// @decomp va=0x140a24870 symbol=AppendIndexedPointer_140A24870 status=cleaned name=ScriptMenu::AppendIndexedPointer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AppendIndexedPointer_140A24870(RecordIndex* owner, u16 index, void* value)
{
    PointerArray* pointers = owner->records[index].pointers;
    s32 offset = pointers->size;
    GrowPointerArray_14029F440(pointers);
    pointers->data[offset] = value;
}
