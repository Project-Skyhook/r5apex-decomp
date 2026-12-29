// Source Engine vgui: Dragger::OnCursorMoved implementation.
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

struct Dragger
{
    struct Methods
    {
        void* (*Handle)(Dragger*);
        void* slots[46];
        void* (*Parent)(Dragger*);
    }* methods;
    byte reserved[0x270];
    int column;
    bool dragging;
    byte reserved2[3];
    int lastX;
};

struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int&, int&);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void SetInteger(KeyValues* message, const char* name, int number)
{
    auto value = FindKey_1404744E0(message, name, true);
    if (value)
    {
        *reinterpret_cast<int*>(&value->data) = number;
        reinterpret_cast<byte*>(&value->type)[0] = 2;
    }
}
}

// @decomp va=0x1404ae840 symbol=Dragger_OnCursorMoved_1404AE840 status=cleaned name=Dragger::OnCursorMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Dragger_OnCursorMoved_1404AE840(Dragger* dragger, int x, int y)
{
    if (!dragger->dragging)
        return;
    auto input = g_Input_14D40B3B8;
    input->methods->GetCursorPosition(input, x, y);
    auto message = new KeyValues("ColumnResized");
    SetInteger(message, "column", dragger->column);
    SetInteger(message, "delta", x - dragger->lastX);
    dragger->lastX = x;
    if (dragger->methods->Parent(dragger))
    {
        auto vgui = g_VGui_14D40B3C0;
        auto methods = vgui->methods;
        const auto sender = dragger->methods->Handle(dragger);
        methods->PostMessage(vgui, dragger->methods->Parent(dragger), message, sender, 0.0f);
    }
}
