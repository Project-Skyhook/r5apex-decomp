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
    byte pad[0x68];
    void* icon;
};
struct Surface
{
    byte pad[0x50];
    void* listener;
    Object* panel;
    int image;
};
struct Entry
{
    byte pad[8];
    void* bitmap;
    byte pad10[16];
    void* icon;
    int width, height;
    byte pad30[16];
    const char* path;
};
struct Info
{
    int icon, x, y;
    void* mask;
    void* color;
};
struct Notification
{
    u32 size;
    void* hwnd;
    u32 id, flags, callback;
    void* icon;
    char tip[128];
    byte tail[0x210 - 0x28 - 128];
};
extern "C"
{
Entry* Find_140513550(Surface*, int);
int Format_14047CBE0(char*, size_t, const char*, ...);
char* Copy_1411BD6D0(char*, const char*, size_t);
void* Clear_14119FFD0(void*, int, size_t);
extern int (*ShellNotify_141296A58)(u32, Notification*);
extern void* (*LoadImage_141296CA0)(void*, const char*, u32, int, int, u32);
extern void* (*CreateBitmap_1412961D0)(int, int, u32, u32, const void*);
extern void* (*CreateIconIndirect_141296BA8)(Info*);
extern int (*DeleteObject_141296260)(void*);
}
}

// @decomp va=0x1405151f0 symbol=TrayIcon_1405151F0 status=cleaned name=Surface::SetNotifyIcon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TrayIcon_1405151F0(Surface* self, Object* panel, int image, void* listener, const char* text)
{
    while (panel && !Call<0x10, Window*>(panel))
        panel = Call<0x168, Object*>(panel);
    if (!panel)
        return;
    const char* tooltip = text ? text : "";
    if (self->image == image && self->listener == listener && Call<0x10, Window*>(panel)->icon)
    {
        Notification update;
        update.size = sizeof(update);
        update.hwnd = Call<0x10, Window*>(panel)->hwnd;
        update.id = 1;
        update.flags = 4;
        update.callback = 0x401;
        update.icon = Call<0x10, Window*>(panel)->icon;
        Clear_14119FFD0(update.tip, 0, sizeof(update) - offsetof(Notification, tip));
        Copy_1411BD6D0(update.tip, tooltip, 63);
        update.tip[63] = 0;
        ShellNotify_141296A58(1, &update);
        return;
    }
    self->image = image;
    self->listener = listener;
    u32 action;
    if (!image)
    {
        action = 2;
        Call<0x10, Window*>(panel)->icon = nullptr;
    }
    else
    {
        action = Call<0x10, Window*>(panel)->icon != nullptr;
        auto* entry = Find_140513550(self, image);
        if (!entry->icon)
        {
            Call<0x10, Window*>(self->panel);
            char path[256];
            Format_14047CBE0(path, sizeof(path), "%s.ico", entry->path);
            entry->icon = LoadImage_141296CA0(nullptr, path, 1, 16, 16, 0x50);
            int width, height;
            if (!entry->icon && (width = entry->width) <= 32 && (height = entry->height) <= 32)
            {
                byte bits[128];
                Clear_14119FFD0(bits, 0, sizeof(bits));
                auto* mask = CreateBitmap_1412961D0(width, height, 1, 1, bits);
                Info info = {1, 8, 8, mask, entry->bitmap};
                entry->icon = CreateIconIndirect_141296BA8(&info);
                DeleteObject_141296260(mask);
            }
        }
        Call<0x10, Window*>(panel)->icon = entry->icon;
    }

    Notification data;
    data.size = sizeof(data);
    data.hwnd = Call<0x10, Window*>(panel)->hwnd;
    data.id = 1;
    data.flags = 7;
    data.callback = 0x401;
    data.icon = Call<0x10, Window*>(panel)->icon;
    Clear_14119FFD0(data.tip, 0, sizeof(data) - offsetof(Notification, tip));
    Copy_1411BD6D0(data.tip, tooltip, 63);
    data.tip[63] = 0;
    ShellNotify_141296A58(action, &data);
}
