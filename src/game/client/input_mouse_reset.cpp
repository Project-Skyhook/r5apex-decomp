// @decomp-flags /volatile:iso
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client input helper: CInput::ResetMouse state and slot reset.
// ---------------------------------------------------------------------------

namespace
{
#pragma pack(push, 4)
struct MouseState
{
    u32 color;
    int index;
    u64 position;
    u64 flags;
    u32 tail;

    FORCEINLINE void Reset() volatile
    {
        color = 0xffffff;
        index = -1;
        position = 0;
        flags = 0;
        tail = 0;
    }
};

struct Input
{
    u8 pad[0x100];
    volatile u64 data;
    MouseState states[3];
    u32 color;
    int lastIndex;
    u64 position;
    u32 flags;
    u8 reserved[10];
    u8 buttons[2];
    int index;
    u8 mode;
};
#pragma pack(pop)
}

// @decomp va=0x1407049e0 symbol=CInput_ResetMouse_1407049E0 status=cleaned name=CInput::ResetMouse subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_ResetMouse_1407049E0(Input* input)
{
    input->buttons[0] = 0;
    input->buttons[1] = 0xff;
    input->index = -1;
    input->mode = 6;
    input->data = 0;
    input->states[0].Reset();
    input->states[1].Reset();
    input->states[2].Reset();
    input->color = 0xffffff;
    input->lastIndex = -1;
    input->position = 0;
    input->flags = 0;
}
