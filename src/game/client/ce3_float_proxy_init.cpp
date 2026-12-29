#include "tier0/platform.h"
#include <float.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CGaussianNoiseProxy::vfunc_0, CExponentialProxy::vfunc_0, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct Material;
struct KeyValues;
struct MaterialParam
{
    byte data[0x18];
};

struct GaussianNoiseProxy
{
    byte base[0x20];
    MaterialParam mean;
    MaterialParam halfWidth;
    MaterialParam minimum;
    MaterialParam maximum;
};

struct ExponentialProxy
{
    byte base[0x30];
    MaterialParam scale;
    MaterialParam offset;
    MaterialParam minimum;
    MaterialParam maximum;
};

struct LinearRampProxy
{
    byte base[0x20];
    MaterialParam rate;
    MaterialParam initialValue;
};

struct UniformNoiseProxy
{
    byte base[0x20];
    MaterialParam minimum;
    MaterialParam maximum;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};

extern "C" RandomStream* g_RandomStream_14D415020;
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" float __vectorcall RandomGaussian_1405A0240(float, float, float);
extern "C" void SetProxyValue_1406E7A50(void*, float);
extern "C" bool InitFunctionProxy_1406E7D10(void*, Material*, KeyValues*);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
extern "C" unsigned char InitMaterialParam_1406E74C0(MaterialParam*, Material*, KeyValues*, const char*, bool, float);
}

// @decomp va=0x140708720 symbol=InitGaussianNoiseProxy status=cleaned name=CGaussianNoiseProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitGaussianNoiseProxy(GaussianNoiseProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->mean, material, config, "mean", true, 0.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->halfWidth, material, config, "halfwidth", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "minVal", true, -FLT_MAX))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "maxVal", true, FLT_MAX) != 0;
}

// @decomp va=0x1407088f0 symbol=InitExponentialProxy status=cleaned name=CExponentialProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitExponentialProxy(ExponentialProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitFunctionProxy_1406E7D10(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->scale, material, config, "scale", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->offset, material, config, "offset", true, 0.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "minVal", true, -FLT_MAX))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "maxVal", true, FLT_MAX) != 0;
}


// @decomp va=0x140708820 symbol=BindGaussianNoiseProxy status=cleaned name=CGaussianNoiseProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindGaussianNoiseProxy(GaussianNoiseProxy* proxy)
{
    const float mean = ReadMaterialParam_1406E76A0(&proxy->mean);
    const float halfWidth = ReadMaterialParam_1406E76A0(&proxy->halfWidth);
    const float noise = RandomGaussian_1405A0240(halfWidth, mean, halfWidth);
    float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    float minimum = ReadMaterialParam_1406E76A0(&proxy->minimum);
    if (minimum > maximum)
    {
        const float oldMin = minimum;
        minimum = maximum;
        maximum = oldMin;
    }

    if (minimum <= noise)
        minimum = maximum < noise ? maximum : noise;
    SetProxyValue_1406E7A50(proxy, minimum);
}



// @decomp va=0x140708460 symbol=InitLinearRampProxy status=cleaned name=CLinearRampProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitLinearRampProxy(LinearRampProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->rate, material, config, "rate", true, 1.0f))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->initialValue, material, config, "initialValue", true, 0.0f) != 0;
}

// @decomp va=0x140708670 symbol=BindUniformNoiseProxy status=cleaned name=CUniformNoiseProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindUniformNoiseProxy(UniformNoiseProxy* proxy)
{
    auto* methods = g_RandomStream_14D415020->methods;
    const float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    SetProxyValue_1406E7A50(proxy, methods->RandomFloat(g_RandomStream_14D415020, ReadMaterialParam_1406E76A0(&proxy->minimum), maximum));
}

