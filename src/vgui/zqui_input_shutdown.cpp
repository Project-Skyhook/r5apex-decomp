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

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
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
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "id", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[42];
        int (*GetChildCount)(Panel*);
        Panel* (*GetChild)(Panel*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[9];
        Panel* (*GetEmbeddedPanel)(Surface*);
    }* methods;
};
extern "C" Surface* surface_14D410958;
struct VGui {
    struct Methods {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, KeyValues*, void*, float);
        void (*Update)(VGui*);
    }* methods;
};
extern "C" VGui vgui_1641E5740;
}

// @decomp va=0x140529550 symbol=VGui_Shutdown_140529550 status=cleaned name=vgui::CVGui::ShutdownMessage subsys=vgui_and_input
extern "C" void VGui_Shutdown_140529550(VGui*, int id)
{
    auto root = surface_14D410958->methods->GetEmbeddedPanel(surface_14D410958);
    for (int i = 0; i < root->methods->GetChildCount(root); ++i)
    {
        auto message = new KeyValues("ShutdownRequest", id);
        vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, root->methods->GetChild(root, i), message, nullptr, 0.0f);
    }
    auto message = new KeyValues("ShutdownRequest", id);
    vgui_1641E5740.methods->PostMessage(&vgui_1641E5740, root, message, nullptr, 0.0f);
}
