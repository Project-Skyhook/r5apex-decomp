// Source Engine: Selects the microphone input device for wave capture in CMixerControls.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <malloc.h>
#include <string.h>

namespace
{
struct MixerControls
{
    void* methods;
    HMIXEROBJ handle;
    unsigned id;
    unsigned count;
    unsigned type;
    unsigned microphone;
};
}

// @decomp va=0x1402a3f20 symbol=SelectMicrophoneForWaveInput_1402A3F20 status=cleaned name=CMixerControls::SelectMicrophoneForWaveInput subsys=engine_core
extern "C" DECOMP_NOINLINE bool SelectMicrophoneForWaveInput_1402A3F20(MixerControls* self)
{
    int* values;
    if (self->id == ~0u)
        goto failed;
    values = static_cast<int*>(_alloca(self->count * sizeof(int)));
    MIXERCONTROLDETAILS details;
    details.cbStruct = sizeof(details);
    details.dwControlID = self->id;
    details.cChannels = 1;
    details.cMultipleItems = self->count;
    details.cbDetails = sizeof(int);
    details.paDetails = values;
    if (mixerGetControlDetailsA(self->handle, &details, MIXER_OBJECTF_HMIXER))
        goto failed;

    if (self->type == MIXERCONTROL_CONTROLTYPE_MUX)
        memset(values, 0, self->count * sizeof(int));
    values[self->microphone] = 1;
    details.cbStruct = sizeof(details);
    details.dwControlID = self->id;
    details.cChannels = 1;
    details.cMultipleItems = self->count;
    details.cbDetails = sizeof(int);
    details.paDetails = values;
    if (mixerSetControlDetails(self->handle, &details, MIXER_OBJECTF_HMIXER))
        goto failed;
    return true;
failed:
    return false;
}
