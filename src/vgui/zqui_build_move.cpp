// @decomp-ltcg
#include <intrin.h>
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
    byte type;
    byte pad[3];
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
        *reinterpret_cast<u32*>(&type) = 0;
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


struct Group;
struct Panel
{
    struct Table
    {
        void* (*Handle)(Panel*);
        void* pad[4];
        void (*Repaint)(Panel*);
        void* gap[40];
        Panel* (*Parent)(Panel*);
        void* gap2[197];
        Group* (*BuildGroup)(Panel*);
    }* methods;
};
struct Input
{
    struct Table
    {
        void* pad[8];
        void (*Cursor)(Input*, int&, int&);
        void* gap[9];
        bool (*Down)(Input*, int);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*SetPos)(Panels*, void*, int, int);
        void* gap[75];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Table
    {
        void* pad[19];
        void* (*Handle)(VGui*, s64);
        void* gap[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Input* input_14D40B3B8;
extern "C" Panels* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
extern "C" byte panelType_1428825B0[], editableType_1428825D8[];
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetSize_1404C3890(Panel*, int, int);
extern "C" void Update_14048E610(Group*, Panel*);
extern "C" void Post_1404C4FB0(Panel*, KeyValues*);
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = vgui_14D40B3C0->methods->Handle(vgui_14D40B3C0, id);
        if (handle)
            return panels_14D40B358->methods->Resolve(panels_14D40B358, handle, module_167F4FAF0);
    }
    return nullptr;
}
static FORCEINLINE bool Down(int key)
{
    return input_14D40B3B8->methods->Down(input_14D40B3B8, key);
}
static FORCEINLINE void Move(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}
struct Group
{
    struct Table
    {
        void* pad[3];
        Panel* (*Current)(Group*);
        void* gap[15];
        bool (*Moved)(Group*, int, int, Panel*);
    }* methods;
    byte pad[0x24];
    bool dragging;
    int key, x, y, startX, startY, width, height;
    byte gap[0x3c];
    s64 dialog;
    byte gap2[0x10];
    s64* selection;
    size_t capacity, growth;
    int count;
    int* xs;
    byte gap3[0x18];
    int* ys;
    FORCEINLINE void Notify(KeyValues* message)
    {
        auto target = Resolve(dialog);
        auto vgui = vgui_14D40B3C0;
        vgui->methods->Post(vgui, target->methods->Handle(target), message, nullptr, 0.0f);
    }
};
}

// @decomp va=0x14048C870 symbol=Build_Move_14048C870 status=cleaned name=vgui::BuildGroup::CursorMoved subsys=vgui_and_input
extern "C" bool Build_Move_14048C870(Group* self, int x, int y, Panel* panel)
{
    if (Resolve(self->dialog))
    {
        if (self->dragging)
        {
            input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
            if (self->key == 109)
            {
                int w = self->width - self->startX + x;
                if (w < 1)
                    w = 1;
                int h = self->height - self->startY + y;
                auto input = input_14D40B3B8;
                auto table = input->methods;
                if (h < 1)
                    h = 1;
                bool shift = table->Down(input, 79) || Down(80);
                bool control = Down(83) || Down(84);
                if (shift)
                    w = self->width;
                if (control)
                    h = self->height;
                SetSize_1404C3890(panel, w, h);
                Update_14048E610(self, panel);
            }
            else
            {
                for (int i = 0; i < self->count; ++i)
                {
                    auto selected = Resolve(self->selection[i]);
                    int py = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->ys[i] - self->startY + y)) + self->y;
                    u64 base;
                    _addcarry_u64(0, 0, (u64)self->xs, &base);
                    int px = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*reinterpret_cast<int*>(base + (u64)i * sizeof(int)) - self->startX + x)) + self->x;
                    Move(selected, px, py);
                    Update_14048E610(self, selected);
                }
            }
            if (Resolve(self->dialog))
            {
                auto message = new KeyValues("UpdateControlData");
                auto current = self->methods->Current(self);
                if (auto key = FindKey_1404744E0(message, "panel", true))
                {
                    key->data = current;
                    key->type = 4;
                }
                self->Notify(message);
                self->Notify(new KeyValues("EnableSaveButton"));
            }
            panel->methods->Repaint(panel);
            Post_1404C4FB0(panel, new KeyValues("Repaint"));
        }
        return true;
    }
    if (panel->methods->Parent(panel))
    {
        auto parent = Cast_14119FA5C(panel->methods->Parent(panel), 0, panelType_1428825B0, editableType_1428825D8, 0);
        if (parent)
        {
            auto group = parent->methods->BuildGroup(parent);
            if (group && group != self)
                group->methods->Moved(group, x, y, panel);
        }
    }
    return false;
}
