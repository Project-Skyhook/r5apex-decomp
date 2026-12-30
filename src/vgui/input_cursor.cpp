#include "tier0/platform.h"

extern "C" __declspec(dllimport) void* SetCursor(void*);

namespace
{
struct Input
{
    byte reserved[0x1c];
    byte visible;
    bool hidden;
    byte pad[0x18e0 - 0x1e];
    void* cursor;
};
}

// @decomp va=0x1403a1420 symbol=Input_SetCursor_1403A1420 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Input_SetCursor_1403A1420(Input* self, void* cursor)
{
    self->cursor = cursor;
    int visible = self->visible;
    if (self->hidden)
        visible = 0;
    if (static_cast<byte>(visible))
        SetCursor(cursor);
    else
        SetCursor(nullptr);
}

// @decomp va=0x1403a1450 symbol=Input_RefreshCursor_1403A1450 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Input_RefreshCursor_1403A1450(Input* self)
{
    int visible = self->visible;
    if (self->hidden)
        visible = 0;
    if (static_cast<byte>(visible))
        SetCursor(self->cursor);
    else
        SetCursor(nullptr);
}
