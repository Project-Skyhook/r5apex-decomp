#include "tier0/platform.h"

namespace
{
struct CursorEntry
{
    s32 left, right, parent, color;
    void* key;
    void* handle;
};

struct CursorList
{
    CursorEntry* data;
    u32 capacity;
    u8 pad0c[0x18];
    s32 maxIndex;
};

struct Surface
{
    u8 pad00[0x114];
    u32 cursor;
    void* window;
};

struct WindowSystem
{
    struct Methods
    {
        void* reserved[12];
        void (*SetWindowCursor)(WindowSystem*, void*, void*);
    }* methods;
};

struct InputSystem
{
    struct Methods
    {
        void* reserved[39];
        void (*SetCursorVisible)(InputSystem*, bool);
    }* methods;
};

extern "C"
{
    extern bool g_Locked_14D4109D9;
    extern bool g_Visible_14171BC8F;
    extern void* g_Cursor_14D4109E0;
    extern void* g_DefaultCursors_167F50720[];
    extern CursorList g_UserCursors_141F0B0D8;
    extern WindowSystem* g_Window_14D40B350;
    extern InputSystem* g_System_14D40B380;
    CursorEntry* Tree32_Links_53C220(void*, s32 index);
}
}

// @decomp va=0x1405460c0 symbol=CMatSystemSurface_SetCursor_1405460C0 status=cleaned name=CMatSystemSurface::SetCursor subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursor_1405460C0(Surface* self, u32 cursor)
{
    if (g_Locked_14D4109D9 || self->cursor == cursor)
        return;

    self->cursor = cursor;
    void* window = self->window;
    g_Visible_14171BC8F = true;
    void* handle;
    constexpr u32 userCursor = 0x80000000u;
    if (cursor <= 1)
        goto hide;
    if (cursor > 14)
        goto custom;
    {
        handle = g_DefaultCursors_167F50720[cursor];
        g_Cursor_14D4109E0 = handle;
        goto apply;
    }

custom:
    if (cursor == 15 || !(cursor & userCursor))
        goto hide;
    cursor &= ~userCursor;
    if (cursor >= g_UserCursors_141F0B0D8.capacity || s32(cursor) > g_UserCursors_141F0B0D8.maxIndex)
        goto hide;
    if (Tree32_Links_53C220(self, cursor)->left == s32(cursor))
        goto hide;

    handle = g_UserCursors_141F0B0D8.data[cursor].handle;
    if (handle)
        g_Cursor_14D4109E0 = handle;
    else
        goto hide;
    if (!g_Visible_14171BC8F)
        goto hidden;
    goto apply;

hide:
    g_Visible_14171BC8F = false;
hidden:
    handle = nullptr;
apply:
    g_Window_14D40B350->methods->SetWindowCursor(g_Window_14D40B350, window, handle);
    g_System_14D40B380->methods->SetCursorVisible(g_System_14D40B380, g_Visible_14171BC8F);
}
