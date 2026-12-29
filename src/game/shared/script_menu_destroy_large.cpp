// Source Engine: Releases script menu items and optionally frees the menu instance.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct MenuItems
{
    void* owner;
    void* memory;
    s64 capacity;
    s64 growth;
};

struct Menu
{
    byte pad[0x3D8];
    MenuItems items;
};

extern "C" void ClearItems_140A24E00(MenuItems*);
extern "C" void BaseMenuDtor_1404A4CD0(Menu*);
extern "C" void DeleteMenu_14117FCF0(Menu*, size_t);
}

// @decomp va=0x140a240b0 symbol=ScriptMenu_Destroy_140A240B0 status=cleaned name=ScriptMenu::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Menu* ScriptMenu_Destroy_140A240B0(Menu* __restrict self, int flags)
{
    auto& items = self->items;
    ClearItems_140A24E00(&items);
    if (items.growth >= 0)
    {
        if (items.memory)
        {
            GetAllocator()->Free(items.memory);
            items.memory = nullptr;
        }
        items.capacity = 0;
    }
    BaseMenuDtor_1404A4CD0(self);
    if (flags & 1)
        DeleteMenu_14117FCF0(self, 0x408);
    return self;
}
