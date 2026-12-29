// Source Engine vphysics: CMatSystemSurface::vfunc_110 (MovePopupToFront) implementation.
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[42];
        bool (*HasParent)(Panel*, void*, void*);
        void* more[17];
        const char* (*Name)(Panel*, void*);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* slots[21];
        void* (*Modal)(Input*);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

struct PopupList;
extern "C" Panel* g_Panel_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
static bool g_SpewFocus_14D4109DA;
extern "C" void Remove_14038D5C0(PopupList*, int);
extern "C" void Grow_14029F440(PopupList*);

struct PopupList
{
    void** items;
    u64 capacity, grow;
    int count;

    FORCEINLINE int Find(void* panel)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == panel)
                return i;
        return -1;
    }

    FORCEINLINE void Move(int index, void* panel)
    {
        Remove_14038D5C0(this, index);
        int tail = count;
        Grow_14029F440(this);
        items[tail] = panel;
    }
};

struct Surface
{
    byte pad[0xd0];
    PopupList popups;
};

static FORCEINLINE void* Modal()
{
    return g_Input_14D40B3B8->methods->Modal(g_Input_14D40B3B8);
}
}

// @decomp va=0x140548570 symbol=MovePopupToFront_140548570 status=cleaned name=CMatSystemSurface::vfunc_110 subsys=physics
extern "C" DECOMP_NOINLINE void MovePopupToFront_140548570(Surface* self, void* panel)
{
    int index = self->popups.Find(panel);
    if (index == -1)
        return;
    if (index != self->popups.count - 1)
    {
        self->popups.Move(index, panel);
        if (g_SpewFocus_14D4109DA)
            g_Panel_14D40B358->methods->Name(g_Panel_14D40B358, panel);
    }
    if (Modal())
    {
        auto methods = g_Panel_14D40B358->methods;
        if (!methods->HasParent(g_Panel_14D40B358, panel, Modal()))
        {
            void* modal = Modal();
            index = self->popups.Find(modal);
            if (index != -1)
                self->popups.Move(index, modal);
        }
    }
    g_VGui_14D40B3C0->methods->Post(g_VGui_14D40B3C0, panel, new KeyValues("OnMovedPopupToFront"), nullptr, 0.0f);
}
