#include "tier0/platform.h"

namespace
{
struct Door
{
    byte reserved[0x38c];
    bool cached;
    byte pad[3];
    float value;
    byte gap[0x1444 - 0x394];
    int mode;
    byte gap2[0x14b4 - 0x1448];
    float fallback;
};
extern "C" float ComputeValue_140890AE0(Door*);
}

// @decomp va=0x140890db0 symbol=GetDoorValue_140890DB0 status=cleaned name=GetDoorValue subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetDoorValue_140890DB0(Door* self, float* out)
{
    *out = self->value;
    if (self->cached)
        return true;
    switch (-static_cast<s64>(self->mode))
    {
    case 0:
        *out = self->fallback;
        break;
    case -4:
        *out = ComputeValue_140890AE0(self);
        break;
    default:
        *out = 0.0f;
        return false;
    }
    return true;
}
