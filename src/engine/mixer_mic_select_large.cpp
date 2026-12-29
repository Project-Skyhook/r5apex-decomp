// Source Engine: CMixerControls::FindMicSelectControl locates MIXER/MUX microphone selector controls.

#include "tier0/platform.h"
#include <windows.h>
#include <mmsystem.h>
#include <malloc.h>

struct MixerControls
{
    void *vtable;
    HMIXEROBJ mixer;
    DWORD selectID, multipleItems, selectType, selectIndex;

    FORCEINLINE bool GetLineControls(DWORD line, MIXERCONTROLA *controls, DWORD count)
    {
        MIXERLINECONTROLSA query;
        query.cbStruct = sizeof(query);
        query.dwLineID = line;
        query.cControls = count;
        query.cbmxctrl = sizeof(*controls);
        query.pamxctrl = controls;
        return mixerGetLineControlsA(mixer, &query, MIXER_GETLINECONTROLSF_ALL) == MMSYSERR_NOERROR;
    }
};

// @decomp va=0x1402a4090 symbol=CMixerControls_FindMicSelectControl_1402A4090 status=cleaned name=CMixerControls::FindMicSelectControl subsys=engine_core
extern "C" DECOMP_NOINLINE void CMixerControls_FindMicSelectControl_1402A4090(MixerControls *self, DWORD line, DWORD count)
{
    self->selectID = 0xffffffff;
    auto *controls = static_cast<MIXERCONTROLA *>(_alloca(count * sizeof(MIXERCONTROLA)));
    if (!self->GetLineControls(line, controls, count))
        return;

    for (DWORD i = 0; i < count; ++i)
    {
        if (controls[i].dwControlType != MIXERCONTROL_CONTROLTYPE_MIXER &&
            controls[i].dwControlType != MIXERCONTROL_CONTROLTYPE_MUX)
            continue;

        self->selectID = controls[i].dwControlID;
        self->selectType = controls[i].dwControlType;
        self->multipleItems = controls[i].cMultipleItems;
        self->selectIndex = i;

        using ListText = MIXERCONTROLDETAILS_LISTTEXTA;
        auto *items = static_cast<ListText *>(_alloca(self->multipleItems * sizeof(ListText)));
        MIXERCONTROLDETAILS details;
        details.cbStruct = sizeof(details);
        details.dwControlID = self->selectID;
        details.cChannels = 1;
        details.cMultipleItems = self->multipleItems;
        details.cbDetails = sizeof(ListText);
        details.paDetails = items;
        if (mixerGetControlDetailsA(self->mixer, &details, MIXER_OBJECTF_HMIXER | MIXER_GETCONTROLDETAILSF_LISTTEXT))
            return;

        for (DWORD j = 0; j < self->multipleItems; ++j)
        {
            MIXERLINEA source;
            source.cbStruct = sizeof(source);
            source.dwLineID = items[j].dwParam1;
            if (!mixerGetLineInfoA(self->mixer, &source, MIXER_OBJECTF_HMIXER | MIXER_GETLINEINFOF_LINEID) &&
                source.dwComponentType == MIXERLINE_COMPONENTTYPE_SRC_MICROPHONE)
            {
                self->selectIndex = j;
                break;
            }
        }
        break;
    }
}
