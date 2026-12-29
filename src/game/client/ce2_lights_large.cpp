#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DynamicLight_SetColor, DynamicLight_SetExponent, DynamicLight_SetCockpitLight.
// ---------------------------------------------------------------------------

namespace
{
struct DynamicLight
{
    byte pad[0x50];
    byte color[3];
    byte pad1[0x520 - 0x53];
    bool clientOnly;
    byte pad2[0xA00 - 0x521];
    byte flags;
    byte pad3[7];
    int exponent;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);

FORCEINLINE bool IsClientOnly(DynamicLight* light)
{
    if (!light)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return light->clientOnly;
}
}

// @decomp va=0x140630880 symbol=DynamicLight_SetColor status=cleaned name=DynamicLight_SetColor subsys=client_entities
extern "C" void DynamicLight_SetColor(DynamicLight* light, const float* color)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    byte red = (byte)(int)(color[0] * 255.0f);
    byte blue = (byte)(int)(color[2] * 255.0f);
    byte green = (byte)(int)(color[1] * 255.0f);
    light->color[0] = red;
    light->color[2] = blue;
    light->color[1] = green;

}

// @decomp va=0x140630960 symbol=DynamicLight_SetExponent status=cleaned name=DynamicLight_SetExponent subsys=client_entities
extern "C" void DynamicLight_SetExponent(DynamicLight* light, int exponent)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    light->exponent = exponent;
}

// @decomp va=0x1406309b0 symbol=DynamicLight_SetCockpitLight status=cleaned name=DynamicLight_SetCockpitLight subsys=client_entities
extern "C" void DynamicLight_SetCockpitLight(DynamicLight* light, bool enabled)
{
    if (!IsClientOnly(light))
        return ScriptError_1408DDB70("Tried to modify a server DynamicLight");
    if (enabled)
        light->flags |= 0x10;
    else
        light->flags &= ~0x10;
}
