#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* reserved[238];
        void (*Configure)(Panel*, void*, void*, void*, void*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* reserved[33];
        void (*Activate)(Input*, void*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[112];
        void (*Enable)(Surface*, void*, bool);
    }* methods;
};
struct PanelRecord { u8 reserved[0x30]; void* value; };
extern "C" void* g_Parent_14D4DCFE8;
extern "C" void* g_Panels_14D423B18;
extern "C" Input* g_Input_14D40B3C0;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panel* InitPanel_140A23DA0(void*, void*, void*);
extern "C" void ShowPanel_1404C9710(Panel*);
extern "C" PanelRecord* LookupPanel_14098E380(void*, Panel*);
}

// @decomp va=0x140786230 symbol=CreateClientPanel_140786230 status=cleaned name=CreateClientPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientPanel_140786230(void* owner, void* data)
{
    void* memory = MemAlloc_Get()->AllocImpl(0x408);
    Panel* panel = memory ? InitPanel_140A23DA0(memory, g_Parent_14D4DCFE8, owner) : nullptr;
    Input* input = g_Input_14D40B3C0;
    input->methods->Activate(input, panel->methods->Handle(panel));
    panel->methods->Configure(panel, data, nullptr, nullptr, nullptr);
    ShowPanel_1404C9710(panel);
    Surface* surface = g_Surface_14D40B3B0;
    surface->methods->Enable(surface, panel->methods->Handle(panel), true);
    auto* endInput = g_Input_14D40B3C0;
    const auto* endMethods = PointerOps::ThroughCarry(endInput)->methods;
    endMethods->Activate(endInput, nullptr);
    PanelRecord* record = LookupPanel_14098E380(g_Panels_14D423B18, panel);
    return record ? record->value : nullptr;
}
