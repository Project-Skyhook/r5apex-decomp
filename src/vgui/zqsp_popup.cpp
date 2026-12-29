// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Window
{
    void* hwnd;
    void* dc;
    void* display;
    void* backup;
    void* reserved;
    void* region;
    void* bitmap;
    void* shadow;
    byte gap[16];
    bool active, disabled;
    byte gap52[14];
    Object* panel;
    void* gap68;
    void* icon;
    byte tail[16];
};
struct Surface
{
    void** methods;
    byte pad[0x40];
    Object* root;
    byte gap[24];
    Object** windows;
    byte data[16];
    int count;
};
extern "C"
{
extern Object* Allocator_14D40B538;
Object* CreateAllocator_140462930();
extern Object Panels_1641E5740;
extern Object Target_1417389D8;
extern bool Sound_1427D7D48;
void Append_14029F440(Object***);
extern void* (*GetModuleHandle_1412968C8)(const char*);
extern void* (*CreateWindowEx_141296BD8)(u32, const char*, const char*, u32, int, int, int, int, void*, void*, void*, void*);
extern void* (*CreateRectRgn_141296190)(int, int, int, int);
extern void* (*CreateCompatibleDC_141296238)(void*);
extern int (*SetBkMode_141296258)(void*, int);
extern s64 (*SetWindowLongPtr_141296C10)(void*, int, s64);
extern u32 (*SetTextAlign_1412961D8)(void*, u32);
extern int (*RegisterDragDrop_141297328)(void*, Object*);
extern int (*PlaySound_141296DE8)(const char*, void*, u32);
}
static FORCEINLINE Object* GetAllocator()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = CreateAllocator_140462930();
    return Allocator_14D40B538;
}
}

// @decomp va=0x140517410 symbol=CreatePopup_140517410 status=cleaned name=Surface::CreatePopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CreatePopup_140517410(Surface* self, Object* panel, bool minimized, bool taskbar,
    bool disabled, bool mouse, bool keyboard)
{
    if (Call<0x30, bool>(panel) && Call<0x10, Window*>(panel))
        return;
    if (!Call<0x168, Object*>(panel) && panel != self->root)
        Call<0x138, void>(panel, self->root);
    int x, y, width, height;
    Call<0x60, void>(panel, &x, &y);
    Call<0x90, void>(panel, &width, &height);
    Call<0x38, void>(panel, true);
    Call<0x1a8, void>(panel, keyboard);
    Call<0x1b0, void>(panel, mouse);

    void* parent = nullptr;
    Object* owner = panel;
    while (owner && !Call<0x10, Window*>(owner))
        owner = Call<0x168, Object*>(owner);
    Object* top = owner;
    if (top && owner != self->root)
        parent = Call<0x10, Window*>(top)->hwnd;

    Window* window = Call<8, Window*>(GetAllocator(), sizeof(Window));
    Call<0x18, void>(panel, window);
    u32 style, extended = 0;
    if (!taskbar)
    {
        style = 0x82000000;
        extended = 0x80;
        if (!parent)
            parent = Call<0x10, Window*>(self->root)->hwnd;
    }
    else
        style = 0x820a0000;
    if (panel != self->root && Call<0x130, bool>(panel))
        style |= 0x10000000;
    if (disabled)
        style |= 0x08000000;
    void* module = GetModuleHandle_1412968C8(nullptr);
    if (minimized)
        style |= 0x20000000;
    window->hwnd = CreateWindowEx_141296BD8(extended, "Surface", "", style, x, y, width, height, parent, nullptr, module, nullptr);
    window->region = CreateRectRgn_141296190(0, 0, 64, 64);
    window->dc = CreateCompatibleDC_141296238(nullptr);
    window->display = nullptr;
    window->bitmap = nullptr;
    static_cast<volatile Window*>(window)->shadow = nullptr;
    window->active = false;
    window->panel = panel;
    window->disabled = disabled;
    window->icon = nullptr;
    window->backup = nullptr;
    SetBkMode_141296258(static_cast<volatile Window*>(window)->dc, 1);
    SetWindowLongPtr_141296C10(window->hwnd, -21, Call<0x90, s64>(&Panels_1641E5740, panel));
    SetTextAlign_1412961D8(window->dc, 1);
    if (!Call<0x130, bool>(panel) || panel == self->root)
        Call<0x1d0, void>(self, panel, false);
    Call<0x358, void>(self, panel);
    RegisterDragDrop_141297328(window->hwnd, &Target_1417389D8);
    int index = self->count;
    Append_14029F440(&self->windows);
    self->windows[index] = panel;
    if (Sound_1427D7D48)
    {
        PlaySound_141296DE8("", nullptr, 0x22013);
        Sound_1427D7D48 = false;
    }
    Call<0x5e8, void>(self, self->root);
}
