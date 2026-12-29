// Animation: sets a sound code controller value with null-entity validation.
// @decomp-flags /GF-
#include "decomp_types.h"

extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x1407d9a70 symbol=SetSoundCodeControllerValue_1407D9A70 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SetSoundCodeControllerValue_1407D9A70(u8* entity, float value)
{
    if (!entity)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        ScriptError_1408DDB70("Mustn't call SetSoundCodeControllerValue() from client script on a server entity!\n");
        return;
    }
    if (!entity[0x520])
    {
        ScriptError_1408DDB70("Mustn't call SetSoundCodeControllerValue() from client script on a server entity!\n");
        return;
    }
    entity[0x38C] = 1;
    *reinterpret_cast<float*>(entity + 0x390) = value;
}

