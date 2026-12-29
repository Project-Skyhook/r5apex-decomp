#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_BaseViewModel::vfunc_73 (ResetAppearance).
// ---------------------------------------------------------------------------

struct ViewModelAppearance
{
    byte pad[0x520];
    bool clientOnly;
    byte pad2[0x7fc - 0x521];
    bool predicted;
    byte pad3[0xe48 - 0x7fd];
    int skin;
    u16 body;
    byte pad4[6];
    int camo;
};

extern "C"
{
    void ResetBase_1405EC2D0(ViewModelAppearance*);
    void AppearanceChanged_14061A4D0(ViewModelAppearance*);
    void ScriptError_1408DDB70(const char*, ...);
    extern int *g_ClientState_14D4D9700;
    extern bool g_InPrediction_1423312E8;
    extern int *g_Camos_14D40B2C0;
}

// @decomp va=0x1406285a0 symbol=ResetAppearance_1406285A0 status=cleaned name=C_BaseViewModel::vfunc_73 subsys=client_entities
extern "C" void ResetAppearance_1406285A0(ViewModelAppearance *model)
{
    ResetBase_1405EC2D0(model);
    if (g_ClientState_14D4D9700[13] > 0)
    {
        if (model->predicted)
        {
            if (!g_InPrediction_1423312E8)
            {
                ScriptError_1408DDB70("This field may be set on the client only in prediction.");
                goto resetBody;
            }
        }
        else if (!model->clientOnly)
        {
            ScriptError_1408DDB70("This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            goto resetBody;
        }
    }
    if (model->skin)
    {
        model->skin = 0;
        AppearanceChanged_14061A4D0(model);
    }
resetBody:
    if (model->body)
    {
        model->body = 0;
        AppearanceChanged_14061A4D0(model);
    }
    if (g_Camos_14D40B2C0[4] <= 0)
        ScriptError_1408DDB70("Tried to set camo out of valid range\n");
    else
        model->camo = 0;
}
