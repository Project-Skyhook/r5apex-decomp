// @decomp-flags /fp:precise
// Source Engine: CMixerControls::SetValue_Float updates mixer control levels and paired ConVars.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>

struct MixerControlItem
{
    unsigned id, count;
    bool enabled;
    u8 pad[3];
};
struct MixerDevice
{
    void* methods;
    HMIXEROBJ handle;
    unsigned id, count, type, microphone;
    MixerControlItem controls[3];
};
struct MixerVar
{
    struct Methods
    {
        void* pad[15];
        void (*setFloat)(MixerVar*, float);
        void (*setInt)(MixerVar*, int);
    }* methods;
};
extern "C" MixerVar* g_var_1417469F8;
extern "C" MixerVar* g_var_141746A98;
extern "C" MixerVar* g_var_141746B38;
extern "C" bool SetMixerBool_1402A4030(MixerDevice*, unsigned, unsigned, bool);

// @decomp va=0x1402a3dd0 symbol=SetMixerValue_1402A3DD0 status=cleaned name=CMixerControls::SetValue_Float subsys=engine_core
extern "C" DECOMP_NOINLINE bool SetMixerValue_1402A3DD0(MixerDevice* self, int channel, float value)
{
    if (unsigned(channel) > 2 || !self->controls[channel].enabled)
        return false;
    if (channel == 0)
    {
        bool active = value != 0.0f;
        g_var_1417469F8->methods->setInt(g_var_1417469F8, active);
        return SetMixerBool_1402A4030(self, self->controls[channel].id, self->controls[channel].count, active);
    }
    if (channel == 2)
    {
        bool active = value != 0.0f;
        g_var_141746A98->methods->setInt(g_var_141746A98, active);
        return SetMixerBool_1402A4030(self, self->controls[channel].id, self->controls[channel].count, active);
    }
    if (channel == 1)
    {
        g_var_141746B38->methods->setFloat(g_var_141746B38, value);
        DWORD level;
        MIXERCONTROLDETAILS details;
        details.cbStruct = sizeof(details);
        details.dwControlID = self->controls[channel].id;
        details.cChannels = 1;
        details.cMultipleItems = self->controls[channel].count;
        details.cbDetails = sizeof(level);
        details.paDetails = &level;
        level = DWORD(value * 65535.0f);
        return mixerSetControlDetails(self->handle, &details, 0) == 0;
    }
    return false;
}
