// VGui cross-subsystem twins: Panel_DispatchChild70 and Panel_FindMsgEntry.
#include "tier0/platform.h"

namespace VguiTwinsW5J
{
// --- Panel find child + dispatch vfunc_70 (0x1404cd990) ---
struct VisPanel
{
    struct Methods
    {
        void* (*Handle)(VisPanel*);
        void* slots[13];
        bool (*Call70)(VisPanel*, void*);
        void* slots2[9];
        const char* (*Name)(VisPanel*);
    }* methods;
};

struct VisManager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(VisManager*, void*);
        void* (*Child)(VisManager*, void*, int);
        void* slots2[43];
        VisPanel* (*Resolve)(VisManager*, void*, const char*);
    }* methods;
};

extern "C" VisManager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE VisPanel* FindChild(VisPanel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}

// @decomp va=0x1404cd990 size=213 symbol=Panel_DispatchChild70_1404CD990 status=cleaned name=shared_vfunc_4cd990 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_DispatchChild70_1404CD990(VisPanel* panel, const char* name, void* arg)
{
    VisPanel* item = FindChild(panel, name);
    if (item)
        return item->methods->Call70(item, arg);
    return false;
}

// --- Panel message map lookup (0x1404c5f10) ---
static FORCEINLINE int StrCmpIUnrolled(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct MsgEntry { const char* name; u8 pad[0x38]; };
struct MsgMap { MsgEntry* entries; u8 pad_08[0x10]; int count; u8 pad_1c[0x0c]; MsgMap* base; };
struct MsgPanel { struct Methods { void* slots[0x120 / 8]; MsgMap* (*GetMsgMap)(MsgPanel*); }* methods; };

// @decomp va=0x1404c5f10 size=298 symbol=Panel_FindMsgEntry_1404C5F10 status=cleaned name=sub_1404c5f10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MsgEntry* Panel_FindMsgEntry_1404C5F10(MsgPanel* panel, const char* name)
{
    for (MsgMap* map = panel->methods->GetMsgMap(panel); map; map = map->base)
    {
        for (int i = 0; i < map->count; ++i)
        {
            MsgEntry* entry = &map->entries[i];
            if (!StrCmpIUnrolled(entry->name, name))
                return entry;
        }
    }
    return nullptr;
}
} // namespace VguiTwinsW5J
