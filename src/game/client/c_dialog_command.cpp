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

extern "C" void Frame_DispatchHotkey_1404A7CF0(void*, u16);

// @decomp va=0x14093fff0 size=85 symbol=GenericConfirmation_vfunc_129 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void GenericConfirmation_vfunc_129(void* self, s32 code)
{
    using OnKey = void (*)(void*, int);
    switch (code)
    {
    case 0x40:
    case 0x41:
    {
        const auto* methods = *reinterpret_cast<OnKey**>(self);
        const int mapped = ButtonCodeForJoystick_140229970(0x73, g_Controller_14D4DCFE8->padIndex);
        methods[128](self, mapped);
        return;
    }
    case 0x46:
    {
        const auto* methods = *reinterpret_cast<OnKey**>(self);
        const int mapped = ButtonCodeForJoystick_140229970(code + 0x2e, g_Controller_14D4DCFE8->padIndex);
        methods[128](self, mapped);
        return;
    }
    default:
        Frame_DispatchHotkey_1404A7CF0(self, static_cast<u16>(code));
    }
}


namespace
{
struct ActiveFlyout
{
    byte padding[0x2d8];
    u8* owner;
};
extern "C" ActiveFlyout* g_ActiveFlyout_14D4DCFD8;
extern "C" void CL4_93DAB0(u8* owner);
}

// @decomp va=0x140927d10 size=138 symbol=CBaseModFrame_OnKeyCodeTyped_140927D10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseModFrame_OnKeyCodeTyped_140927D10(u8* self, s32 code)
{
    using OnKey = void (*)(void*, int);
    switch (code)
    {
    case 0x46:
        if (auto* flyout = g_ActiveFlyout_14D4DCFD8)
        {
            CL4_93DAB0(flyout->owner);
            break;
        }
        if (*reinterpret_cast<s32*>(self + 0x418) != 2)
        {
            const auto* methods = *reinterpret_cast<OnKey**>(self);
            const s32 mapped = ButtonCodeForJoystick_140229970(0x74, g_Controller_14D4DCFE8->padIndex);
            methods[128](self, mapped);
        }
        break;
    case 0x41:
        if (*reinterpret_cast<s32*>(self + 0x418) != 2)
        {
            const auto* methods = *reinterpret_cast<OnKey**>(self);
            const s32 mapped = ButtonCodeForJoystick_140229970(0x73, g_Controller_14D4DCFE8->padIndex);
            methods[128](self, mapped);
        }
        break;
    }
    Frame_DispatchHotkey_1404A7CF0(self, static_cast<u16>(code));
}
