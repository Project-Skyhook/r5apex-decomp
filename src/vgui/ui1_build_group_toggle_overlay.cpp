// Source Engine vgui: vgui::BuildGroup::ToggleRulers implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[5];
        void (*Repaint)(Panel*);
    }* methods;
};

struct Label
{
    byte data[0x318];
};

struct BuildGroup
{
    struct Methods
    {
        void* slots[16];
        void (*SetRulersVisible)(BuildGroup*, bool);
    }* methods;
    byte reserved[0x88];
    Panel* parent;
    byte reserved2[0x68];
    Label* rulers[4];
    bool showRulers;
};

struct MemAlloc
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" u8* Construct_1404AAA00(u8*, void*, const char*, const char*);

static FORCEINLINE Label* CreateRuler(BuildGroup* group)
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    auto storage = static_cast<u8*>(allocator->methods->Allocate(allocator, sizeof(Label)));
    if (storage)
        return reinterpret_cast<Label*>(Construct_1404AAA00(storage, group->parent, nullptr, ""));
    return nullptr;
}
}

// @decomp va=0x14048bf00 symbol=BuildGroup_ToggleRulers_14048BF00 status=cleaned name=vgui::BuildGroup::ToggleRulers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ToggleRulers_14048BF00(BuildGroup* group)
{
    group->showRulers = !group->showRulers;
    if (!group->rulers[0])
    {
        group->rulers[0] = CreateRuler(group);
        group->rulers[1] = CreateRuler(group);
        group->rulers[2] = CreateRuler(group);
        group->rulers[3] = CreateRuler(group);
    }
    group->methods->SetRulersVisible(group, group->showRulers);
    auto parent = group->parent;
    parent->methods->Repaint(parent);
}

