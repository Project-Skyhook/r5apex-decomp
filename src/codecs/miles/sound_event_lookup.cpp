#include "codecs/miles/sound_event_lookup.h"

// @decomp va=0x14095b480 symbol=Sound_SetName_14095b480 status=cleaned name=Sound_SetName subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Sound_SetName_14095b480(const char* name)
{
    SoundEvents::SetName(name);
}
