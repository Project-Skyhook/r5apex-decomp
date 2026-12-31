// @decomp-ltcg
#include "tier0/platform.h"
#include "engine/button_code_remap.h"
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int RemapJoystick_1402298B0(int code)
{
    return ButtonCode::RemapJoystick(code);
}
}

static DECOMP_NOINLINE int ButtonCodeForJoystick_140229970(int code, int pad)
{
    if (code < 0x73 || code > 0x134 || pad == 0)
        return code;
    if (pad < 0)
        pad = 0;
    else if (pad > 3)
        pad = 3;
    int mapped = RemapJoystick_1402298B0(code);
    if (mapped >= 0x73 && mapped <= 0xf2)
        return mapped + pad * 32;
    if (mapped >= 0xf3 && mapped <= 0x102)
        return mapped + pad * 4;
    if (mapped >= 0x103 && mapped <= 0x132)
        return mapped + pad * 12;
    return mapped;
}


static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Controller
{
    byte pad[0x34c];
    s32 padIndex;
};
extern "C" Controller* g_Controller_14D4DCFE8;
extern "C" const char g_Ok_141367740[];
extern "C" const char g_Cancel_14137A8A0[];
}

// @decomp va=0x14093fdd0 symbol=DispatchDialogCommand_14093FDD0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchDialogCommand_14093FDD0(void* self, const char* command)
{
    int key;
    int result = Compare_140466D30(command, g_Ok_141367740);
    if (!result)
        key = result + 0x73;
    else
    {
        result = Compare_140466D30(command, g_Cancel_14137A8A0);
        if (result)
            return;
        key = result + 0x74;
    }

    using OnKey = void (*)(void*, int);
    const auto* methods = *reinterpret_cast<OnKey**>(self);
    const int mapped = ButtonCodeForJoystick_140229970(key, g_Controller_14D4DCFE8->padIndex);
    methods[128](self, mapped);
}
