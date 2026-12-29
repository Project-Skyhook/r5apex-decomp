#include "tier0/platform.h"

namespace
{
struct Field
{
    u8 type, pad;
    u16 offset;
    int reserved;
};
struct Range { u16 first, count; };
struct Definition
{
    byte pad[0x30];
    Range* root;
    Field* fields;
};
struct Instance
{
    Definition* definition;
    byte pad[0x58];
    byte values[1];
};
struct Panel
{
    u32 handle, pad;
    Instance* instance;
    byte gap[8];
    byte state;
    byte gap19[7];
    u32 group, reserved;
};
struct Group
{
    u32 handle;
    u16 references;
    byte tail[154];
};
struct Record
{
    Instance* instance;
    u32 offset;
    u16 count, index;
};
struct Array { u16 count, type; };
using StringVisitor = void (*)(void*);
using PanelVisitor = void (*)(Instance*, u32);
extern "C"
{
extern Panel Panels_1646E4680[];
extern Group Groups_1646FED00[];
extern byte GroupPool_164713300[], PanelPool_1647132E0[];
extern byte Strings_1647148A8[], Builtin_141721B90[];
extern byte Allocator_14171C180[];
extern void (*Free_14171C188)(void*, void*);
void RemovePanel_14071C580(u32);
void FreeSlot_140436450(void*, u32);
void ReleaseString_1407A1D70(void*, const char*);
void VisitStrings_14071C6D0(Record*, u16, StringVisitor);
void VisitPanels_14071C840(Record*, u16, PanelVisitor);
void ClearString_14071C390(void*);
void ClearPanel_14071C810(Instance*, u32);
}
template<class Visitor>
static FORCEINLINE void Visit(Instance* instance, u32 offset, void (*fn)(Record*, u16, Visitor), Visitor visitor)
{
    auto* array = reinterpret_cast<Array*>(instance->values + offset);
    Record record = {instance, offset + 4, array->count, 0};
    fn(&record, array->type, visitor);
}
}

// @decomp va=0x14071c970 symbol=ReleasePanel_14071C970 status=cleaned name=ReleasePanel subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleasePanel_14071C970(u32 index)
{
    RemovePanel_14071C580(index);
    Panel& panel = Panels_1646E4680[index];
    if (panel.group != ~0u)
    {
        Group& group = Groups_1646FED00[u8(panel.group)];
        if (!--group.references)
        {
            u32 handle = group.handle;
            u8 slot = u8(handle);
            auto* mask = reinterpret_cast<u64*>(reinterpret_cast<byte*>(Panels_1646E4680) + 0x2ec40);
            mask[slot >> 6] &= ~(1ull << (slot & 63));
            FreeSlot_140436450(GroupPool_164713300, handle);
        }
    }
    Instance* instance = panel.instance;
    Definition* def = instance->definition;
    Range* range = def->root;
    for (u32 i = 0; i < range->count; ++i)
    {
        Field& field = def->fields[range->first + i];
        if (field.type == 1 || field.type == 2 || field.type == 12 || field.type == 13)
        {
            const char* text = *reinterpret_cast<const char**>(instance->values + field.offset);
            if (reinterpret_cast<u64>(text) - reinterpret_cast<u64>(Builtin_141721B90) >= 26)
                ReleaseString_1407A1D70(Strings_1647148A8, text);
        }
        else if (field.type == 15)
            Visit(instance, field.offset, VisitStrings_14071C6D0, ClearString_14071C390);
    }
    def = instance->definition;
    range = def->root;
    for (u32 i = 0; i < range->count; ++i)
    {
        Field& field = def->fields[range->first + i];
        if (field.type == 11)
        {
            u32 handle = *reinterpret_cast<u32*>(instance->values + field.offset);
            u32 child = handle & 0xfff;
            if (handle < 0xfffffffe && Panels_1646E4680[child].instance)
                ReleasePanel_14071C970(child);
        }
        else if (field.type == 15)
            Visit(instance, field.offset, VisitPanels_14071C840, ClearPanel_14071C810);
    }
    Free_14171C188(Allocator_14171C180, instance);
    panel.instance = nullptr;
    panel.state = 3;
    FreeSlot_140436450(PanelPool_1647132E0, panel.handle);
}
