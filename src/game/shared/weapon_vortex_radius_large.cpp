// @decomp-flags /fp:precise
// Source Engine: Client and server KeyValue handlers for vortex sphere radius settings.
#include "tier0/platform.h"
#include <cstring>

extern "C" bool BaseKeyValue_1407D59C0(void*, const char*, const char*);
extern "C" bool BaseKeyValue_140B5B2E0(void*, const char*, const char*);
extern "C" double ToDouble_1411B2F0C(const char*);
extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x1409fb960 symbol=VortexSphere_KeyValue_1409FB960 status=cleaned name=C_VortexSphere::KeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool VortexSphere_KeyValue_1409FB960(void* entity, const char* key, const char* value)
{
    if (!strcmp(key, "radius"))
    {
        float radius = float(ToDouble_1411B2F0C(value));
        if (radius < 0.0f)
        {
            Warning_1408DDB70("Tried to set the \"radius\" of a vortex sphere to a negative number %f\n", radius);
            return false;
        }
    }
    return BaseKeyValue_1407D59C0(entity, key, value);
}

// @decomp va=0x140fbf790 symbol=VortexSphere_KeyValue_140FBF790 status=cleaned name=C_VortexSphere::KeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool VortexSphere_KeyValue_140FBF790(void* entity, const char* key, const char* value)
{
    if (!strcmp(key, "radius"))
    {
        float radius = float(ToDouble_1411B2F0C(value));
        if (radius < 0.0f)
        {
            Warning_1408DDB70("Tried to set the \"radius\" of a vortex sphere to a negative number %f\n", radius);
            return false;
        }
    }
    return BaseKeyValue_140B5B2E0(entity, key, value);
}
