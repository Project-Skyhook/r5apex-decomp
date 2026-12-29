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


struct Input
{
    struct Table
    {
        void* pad[18];
        bool (*Down)(Input*, int);
        void* gap[2];
        void* (*Focus)(Input*);
        void* gap2[39];
        void (*Unhandled)(Input*, int);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* pad[9];
        void* (*Embedded)(Surface*);
        void* gap[68];
        bool (*Supports)(Surface*, int);
    }* methods;
};
struct Schemes
{
    struct Table
    {
        void* pad[2];
        void (*Reload)(Schemes*);
    }* methods;
};
struct Group
{
    struct Table
    {
        void* pad[4];
        void* (*Default)(Group*);
    }* methods;
};
struct Frame
{
    struct Table
    {
        void* (*Handle)(Frame*);
        void* pad[31];
        const char* (*Module)(Frame*);
        void* gap[6];
        bool (*Enabled)(Frame*);
        void* gap2[3];
        void (*Post)(Frame*, Frame*, KeyValues*, float);
        void (*PostHandle)(Frame*, void*, KeyValues*, float);
        void* gap3[27];
        void (*Reload)(Frame*, void*, bool);
        void* gap4[170];
        void (*BuildMode)(Frame*);
        void* gap5[15];
        Group* (*FocusGroup)(Frame*);
        void* gap6[9];
        void (*Close)(Frame*);
    }* methods;
    byte pad[0x358];
    Frame* closeButton;
    byte gap[0x35];
    byte flags;
};
struct Panels
{
    struct Table
    {
        void* pad[31];
        bool (*Visible)(Panels*, void*);
        void* gap[46];
        Frame* (*Resolve)(Panels*, void*, const char*);
        bool (*Enabled)(Panels*, void*);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" Surface* surface_14D40B3B0;
extern "C" Panels* panels_14D40B358;
extern "C" Schemes* schemes_14D40B3A8;
extern "C" void BaseKeyTyped_14049EA60(Frame*, int);
static FORCEINLINE bool Held(int key)
{
    return input_14D40B3B8->methods->Down(input_14D40B3B8, key);
}
}

// @decomp va=0x1404A7930 symbol=Frame_KeyTyped_1404A7930 status=cleaned name=vgui::Frame::OnKeyCodeTyped subsys=vgui_and_input
extern "C" void Frame_KeyTyped_1404A7930(Frame* self, int key)
{
    bool shift = Held(79) || Held(80);
    bool control = Held(83) || Held(84);
    bool alt = Held(81) || Held(82);
    if (control && shift)
    {
        if (alt && key == 12)
        {
            self->methods->BuildMode(self);
            return;
        }
    }
    if (control && shift)
    {
        if (alt && key == 28)
        {
            auto root = surface_14D40B3B0->methods->Embedded(surface_14D40B3B0);
            if (root)
            {
                schemes_14D40B3A8->methods->Reload(schemes_14D40B3A8);
                auto panels = panels_14D40B358;
                auto panel = panels->methods->Resolve(panels, root, self->methods->Module(self));
                if (panel)
                    panel->methods->Reload(panel, nullptr, true);
            }
            return;
        }
    }
    if (alt && key == 95)
    {
        if (self->closeButton->methods->Enabled(self->closeButton))
        {
            auto message = new KeyValues("CloseFrameButtonPressed");
            self->methods->Post(self, self, message, 0.0f);
            return;
        }
    }
    else if (key == 64)
    {
        auto group = self->methods->FocusGroup(self);
        auto button = group->methods->Default(group);
        if (button && panels_14D40B358->methods->Visible(panels_14D40B358, button) &&
            panels_14D40B358->methods->Enabled(panels_14D40B358, button))
        {
            auto message = new KeyValues("Hotkey");
            self->methods->PostHandle(self, button, message, 0.0f);
        }
        return;
    }
    else if (key == 70 && surface_14D40B3B0->methods->Supports(surface_14D40B3B0, 3) &&
             ([&]() { auto focus = input_14D40B3B8->methods->Focus(input_14D40B3B8); return focus == self->methods->Handle(self); })())
    {
        self->methods->Close(self);
        return;
    }
    if (self->flags & 16)
        BaseKeyTyped_14049EA60(self, key);
    else
        input_14D40B3B8->methods->Unhandled(input_14D40B3B8, key);
}
