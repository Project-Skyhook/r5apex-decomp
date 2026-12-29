#include <intrin.h>
#include <string.h>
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

    FORCEINLINE void Init(const char* name)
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


static FORCEINLINE KeyValues* CreateMove()
{
    KeyValues* message = static_cast<KeyValues*>(KeyValues::operator new(sizeof(KeyValues)));
    if (message)
        message->Init("Move");
    else
        message = reinterpret_cast<KeyValues*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)message)));
    return message;
}
struct Rect { int left, top, right, bottom; };
struct Window { void* handle; };
extern "C" int (*ShowWindow_141296C38)(void*, int);
extern "C" int (*GetWindowLongA_141296BB8)(void*, int);
extern "C" int (*SetWindowPos_141296C70)(void*, void*, int, int, int, int, unsigned);
extern "C" int (*GetWindowRect_141296C90)(void*, Rect*);
struct Panel
{
    struct Methods
    {
        void* start[2];
        Window* (*GetWindow)(Panel*);
        void* gap[9];
        void (*GetPos)(Panel*, int*, int*);
        void* gap2[5];
        void (*GetSize)(Panel*, int*, int*);
        void* gap3[19];
        bool (*Visible)(Panel*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* gap[9];
        Panel* (*Root)(Surface*);
        void* pad[94];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
        void* slot;
        void (*Invalidate)(Surface*, Panel*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* gap[23];
        void (*Post)(Manager*, Panel*, KeyValues*, Panel*, float);
    }* methods;
};
extern "C" Manager manager_1641E5740;
}

// @decomp va=0x140517BB0 symbol=Surface_Popups_140517BB0 status=cleaned name=vgui::Surface::UpdatePopupWindows subsys=vgui_and_input
extern "C" void Surface_Popups_140517BB0(Surface* self)
{
    int i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    if (self->methods->Count(self) <= 0)
        return;
    do
    {
        Panel* panel = self->methods->Popup(self, i);
        if (!panel->methods->GetWindow(panel))
            continue;
        Window* window = panel->methods->GetWindow(panel);
        if (panel == self->methods->Root(self))
        {
            ShowWindow_141296C38(window->handle, 0);
            continue;
        }
        if (!panel->methods->Visible(panel))
        {
            ShowWindow_141296C38(window->handle, 0);
            continue;
        }
        Rect rect;
        GetWindowRect_141296C90(window->handle, &rect);
        int left = rect.left, top = rect.top;
        int width = rect.right - left, height = rect.bottom - top;
        int x, y, w, h;
        panel->methods->GetPos(panel, &x, &y);
        panel->methods->GetSize(panel, &w, &h);
        if (x != left || y != top || w != width || h != height)
        {
            SetWindowPos_141296C70(window->handle, nullptr, x, y, w, h, 0x114);
            if (left > 0 || top > 0)
                manager_1641E5740.methods->Post(&manager_1641E5740, panel, CreateMove(), nullptr, 0.0f);
        }
        if (GetWindowLongA_141296BB8(window->handle, -16) & 0x10000000)
        {
            if (!panel->methods->Visible(panel))
                ShowWindow_141296C38(window->handle, 0);
        }
        else if (panel->methods->Visible(panel))
            ShowWindow_141296C38(window->handle, 8);
        if ((w != width || h != height) && panel->methods->Visible(panel))
            self->methods->Invalidate(self, panel);
    } while (++i < self->methods->Count(self));
}
