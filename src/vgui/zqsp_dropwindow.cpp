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
    void* brush;
    void* bitmap;
    byte gap[0x70 - 0x38];
    void* icon;
    byte tail[16];
};
struct Surface
{
    void** methods;
    byte pad[0x40];
    Object* root;
    void* gap;
    Object* current;
    void* unused;
    Object** windows;
    byte data[16];
    int count;
};
extern "C"
{
void* Move_14119E100(void*, const void*, size_t);
void Delete_14117FCF0(Window*, size_t);
extern int (*RevokeDragDrop_141297330)(void*);
extern s64 (*SetWindowLongPtr_141296C10)(void*, int, s64);
extern int (*SetWindowPos_141296C70)(void*, void*, int, int, int, int, u32);
extern int (*DeleteDC_141296248)(void*);
extern int (*DeleteObject_141296260)(void*);
extern int (*ReleaseDC_141296AB8)(void*, void*);
extern int (*DestroyWindow_141296C80)(void*);
}
}

// @decomp va=0x140517780 symbol=DropWindow_140517780 status=cleaned name=Surface::ReleasePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DropWindow_140517780(Surface* self, Object* panel)
{
    int index = -1;
    for (int i = 0; i < self->count; ++i)
    {
        if (self->windows[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index != -1)
    {
        s64 remaining = self->count - index - 1;
        if (remaining > 0)
            Move_14119E100(self->windows + index, self->windows + (index + 1), remaining * sizeof(Object*));
        --self->count;
    }
    if (panel == self->current)
        self->current = self->root;
    if (!Call<0x10, Window*>(panel))
        return;
    Window* window = Call<0x10, Window*>(panel);
    RevokeDragDrop_141297330(window->hwnd);
    if (window->icon)
        Call<0x330, void>(self, panel, nullptr, nullptr, nullptr);
    Call<0x1d0, void>(self, panel, false);
    SetWindowLongPtr_141296C10(window->hwnd, -21, -1);
    SetWindowPos_141296C70(window->hwnd, reinterpret_cast<void*>(1), 0, 0, 1, 1, 0x88);
    if (window->bitmap)
        DeleteObject_141296260(window->bitmap);
    if (window->backup)
        DeleteDC_141296248(window->backup);
    if (window->display)
        ReleaseDC_141296AB8(window->hwnd, window->display);
    DeleteDC_141296248(window->dc);
    DestroyWindow_141296C80(window->hwnd);
    DeleteObject_141296260(window->brush);
    Delete_14117FCF0(window, sizeof(Window));
    Call<0x18, void>(panel, nullptr);
}
