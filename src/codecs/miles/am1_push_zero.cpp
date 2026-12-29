// Source Engine codecs/miles: ScriptGetSoundTags implementation.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

// @decomp va=0x141044740 symbol=Callback_141044740 status=cleaned name=ScriptGetSoundTags subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Callback_141044740(VM* vm)
{
    Value value;
    std::memset(&value.object, 0, sizeof(value.object));
    value.integer = 0;
    value.tag = 0x05000002;
    return Push(vm, value);
}
