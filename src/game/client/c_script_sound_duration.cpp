// @decomp-flags /fp:precise
#include "vscript/script_numeric.h"
#include <intrin.h>

#include "codecs/miles/sound_event_lookup.h"

namespace SoundEvents
{
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE float Duration(const char* name)
{
    if (!*name)
    {
        DevWarning_8ddb70("%s: Sound name was empty string!\n", "ScriptGetSoundDuration");
        return 0.0f;
    }
    SoundEvent* event = Find(name);
    if (!event)
        return 0.0f;
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_load_ss(&event->duration)));
}
}

// @decomp va=0x1409b6c10 symbol=ScriptGetSoundDuration_1409B6C10 status=cleaned name=ScriptGetSoundDuration subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int ScriptGetSoundDuration_1409B6C10(ScriptNumeric::VM* vm)
{
    float value = SoundEvents::Duration(vm->args[1].stringObject + 0x40);
    ScriptNumeric::Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return ScriptNumeric::Push(vm, result);
}
