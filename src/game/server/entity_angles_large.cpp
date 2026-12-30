#include <intrin.h>
// Server entity angle setter helpers.
// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

namespace ServerAngles
{
struct Angles { float pitch, yaw, roll; };
struct Message { u8 header[9]; char text[0x10f]; };
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void ScriptError_141057610(void*, const char*);
extern "C" void* g_vm_14D4EA680;

extern "C" Angles* ConvertAngles_140BF6D60(u8*, Angles*, const Angles*);

static FORCEINLINE bool HasParent(u32 handle)
{
    if (handle == ~0u)
        return false;
    auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 && entry.entity;
}

template<bool parentSpace, bool alternate>
static FORCEINLINE void ApplyAngles(u8* entity, const Angles* input)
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
    using IsPlayer = bool (*)(u8*);
    if (parentSpace && HasParent(*reinterpret_cast<u32*>(entity + 0x310)) &&
        (*reinterpret_cast<IsPlayer**>(entity))[93](entity))
    {
        Angles output;
        const Angles* convertedInput = ConvertAngles_140BF6D60(entity, &output, &angles);
        u64 convertedBits;
        _addcarry_u64(0, reinterpret_cast<u64>(convertedInput), 0, &convertedBits);
        const Angles* converted = reinterpret_cast<const Angles*>(convertedBits);
        angles.pitch = converted->pitch;
        angles.yaw = converted->yaw;
        angles.roll = converted->roll;
    }

    using Teleport = void (*)(u8*, const void*, const Angles*, const void*, bool, bool, bool, bool);
    (*reinterpret_cast<Teleport**>(entity))[0x438 / 8](entity, nullptr, &angles, nullptr, true, parentSpace, alternate, true);
}
}
using namespace ServerAngles;

// @decomp va=0x140d05f10 size=221 symbol=SetAngles_140D05F10 status=cleaned name=SetAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAngles_140D05F10(u8* entity, const Angles* input)
{
    ApplyAngles<false, false>(entity, input);
}

// @decomp va=0x140d05ff0 size=221 symbol=SetAnglesAlternate_140D05FF0 status=cleaned name=SetAnglesAlternate subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAnglesAlternate_140D05FF0(u8* entity, const Angles* input)
{
    ApplyAngles<false, true>(entity, input);
}

// @decomp va=0x140d060d0 size=365 symbol=SetParentSpaceAngles_140D060D0 status=cleaned name=SetParentSpaceAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetParentSpaceAngles_140D060D0(u8* entity, const Angles* input)
{
    ApplyAngles<true, false>(entity, input);
}
