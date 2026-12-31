// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Input
{
    struct Methods
    {
        void* reserved[0x240 / 8];
        void (*SetControllerInput)(Input*, bool);
    }* methods;
    byte reserved08[0x84];
    bool suppressKeys;
};
struct ClientMode
{
    struct Methods
    {
        void* reserved[0x70 / 8];
        s32 (*HandleKey)(ClientMode*, bool, s32);
    }* methods;
};
extern "C" ClientMode* g_Mode_167F508D8;
}

// @decomp va=0x140701f50 symbol=CInput_KeyEvent_140701F50 status=cleaned name=CInput::KeyEvent subsys=client_entities
extern "C" s32 CInput_KeyEvent_140701F50(Input* input, bool pressed, s32 code)
{
    const u32 key = static_cast<u32>(code);
    input = PointerOps::ThroughSimd(input);
    if (key <= 0x6b || key - 0x6c <= 6)
        input->methods->SetControllerInput(input, false);
    else if (key - 0x73 <= 0xc1)
        input->methods->SetControllerInput(input, true);

    if (key - 0x6c <= 1 && input->suppressKeys)
        return 0;
    if (auto* mode = g_Mode_167F508D8)
        return mode->methods->HandleKey(mode, pressed, code);
    return 1;
}
