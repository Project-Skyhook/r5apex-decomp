// Server entity angle setter helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerAngles
{
struct Angles { float pitch, yaw, roll; };
struct Message { u8 header[9]; char text[0x10f]; };
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void ScriptError_141057610(void*, const char*);
extern "C" void* g_vm_14D4EA680;
}
using namespace ServerAngles;

// @decomp va=0x140d05f10 symbol=SetAngles_140D05F10 status=cleaned name=SetAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAngles_140D05F10(u8* entity, const Angles* input)
{
    Message messages[3];
    Angles angles = { input->pitch, input->yaw, input->roll };
    if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
        return;
    }
    if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
        return;
    }
    if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
        return;
    }
    using Teleport = void (*)(u8*, const void*, const Angles*, const void*, bool, bool, bool, bool);
    (*reinterpret_cast<Teleport**>(entity))[0x438 / 8](entity, nullptr, &angles, nullptr, true, false, false, true);
}

// @decomp va=0x140d05ff0 symbol=SetAnglesAlternate_140D05FF0 status=cleaned name=SetAnglesAlternate subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAnglesAlternate_140D05FF0(u8* entity, const Angles* input)
{
    Message messages[3];
    Angles angles = { input->pitch, input->yaw, input->roll };
    if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
        return;
    }
    if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
        return;
    }
    if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
    {
        ScriptError_141057610(g_vm_14D4EA680, Format_140222110(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
        return;
    }
    using Teleport = void (*)(u8*, const void*, const Angles*, const void*, bool, bool, bool, bool);
    (*reinterpret_cast<Teleport**>(entity))[0x438 / 8](entity, nullptr, &angles, nullptr, true, false, true, true);
}
