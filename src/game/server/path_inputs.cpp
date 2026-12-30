#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    byte pad[0x78];
    short* flags;
};

extern "C" ServerGlobals* g_server_14D4EC368;

struct Path
{
    byte pad[0x58];
    short index;
    byte gap[0x5b4 - 0x5a];
    u32 spawnFlags;
    byte gap2[0xb20 - 0x5b8];
    Path* alternate;

    FORCEINLINE void SetFlags(u32 flags)
    {
        if (spawnFlags != flags)
        {
            if (index != -1)
                _InterlockedOr16(g_server_14D4EC368->flags + index + 32, 0x200);
            spawnFlags = flags;
        }
    }
};
}

// @decomp va=0x140d765b0 size=78 symbol=InputEnableAlternatePath_140D765B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputEnableAlternatePath_140D765B0(Path* self)
{
    if (self->alternate)
        self->SetFlags(self->spawnFlags | 0x8000);
}

// @decomp va=0x140d76600 size=78 symbol=InputDisableAlternatePath_140D76600 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputDisableAlternatePath_140D76600(Path* self)
{
    if (self->alternate)
        self->SetFlags(self->spawnFlags & ~0x8000);
}

// @decomp va=0x140d76650 size=32 symbol=InputToggleAlternatePath_140D76650 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputToggleAlternatePath_140D76650(Path* self)
{
    if (!self->alternate)
        return;
    if (!(self->spawnFlags & 0x8000))
        InputEnableAlternatePath_140D765B0(self);
    else
        InputDisableAlternatePath_140D76600(self);
}

// @decomp va=0x140d76670 size=67 symbol=InputEnablePath_140D76670 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputEnablePath_140D76670(Path* self)
{
    self->SetFlags(self->spawnFlags & ~1u);
}

// @decomp va=0x140d766c0 size=67 symbol=InputDisablePath_140D766C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InputDisablePath_140D766C0(Path* self)
{
    self->SetFlags(self->spawnFlags | 1u);
}
