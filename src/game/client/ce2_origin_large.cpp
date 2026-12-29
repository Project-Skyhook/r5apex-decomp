// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CheckOrigin.
// ---------------------------------------------------------------------------

extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140624960 symbol=CheckOrigin_140624960 status=cleaned name=CheckOrigin subsys=client_entities
extern "C" bool CheckOrigin_140624960(const float* origin)
{
    const char* axes[] = {"X", "Y", "Z"};
    for (int i = 0; i < 3; ++i)
    {
        if (!(origin[i] < 65536.0f))
        {
            ScriptError_1408DDB70("SetOrigin to outside the map on %s axis. (%f) > (1<<16).\n", axes[i], origin[i]);
            return false;
        }
        if (!(origin[i] >= -65536.0f))
        {
            ScriptError_1408DDB70("SetOrigin to outside the map on -%s axis. (%f) < (-(1<<16)).\n", axes[i], origin[i]);
            return false;
        }
    }
    return true;
}
