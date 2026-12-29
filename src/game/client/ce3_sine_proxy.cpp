// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CSineProxy::vfunc_0 (InitSineProxy), CSineProxy::vfunc_1 (BindSineProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Material;
struct KeyValues;
struct MaterialParam
{
    byte data[0x18];
};

struct SineProxy
{
    byte base[0x20];
    MaterialParam period;
    MaterialParam maximum;
    MaterialParam minimum;
    MaterialParam timeOffset;
};

struct ClientGlobals
{
    byte padding[0x10];
    float time;
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" void SetProxyValue_1406E7A50(void*, float);
extern "C" bool InitResultVar_1406E7910(void*, Material*, KeyValues*);
extern "C" unsigned char InitMaterialParam_1406E74C0(MaterialParam*, Material*, KeyValues*, const char*, bool, float);
}

// @decomp va=0x140707e30 symbol=InitSineProxy status=cleaned name=CSineProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitSineProxy(SineProxy* proxy, Material* material, KeyValues* config)
{
    if (!InitResultVar_1406E7910(proxy, material, config))
        return false;

    if (!InitMaterialParam_1406E74C0(&proxy->period, material, config, "sinePeriod", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->maximum, material, config, "sineMax", true, 1.0f))
        return false;
    if (!InitMaterialParam_1406E74C0(&proxy->minimum, material, config, "sineMin", true, 0.0f))
        return false;
    return InitMaterialParam_1406E74C0(&proxy->timeOffset, material, config, "timeOffset", true, 0.0f) != 0;
}

// @decomp va=0x140707f20 symbol=BindSineProxy status=cleaned name=CSineProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindSineProxy(SineProxy* proxy)
{
    const float offset = ReadMaterialParam_1406E76A0(&proxy->timeOffset);
    const float maximum = ReadMaterialParam_1406E76A0(&proxy->maximum);
    const float minimum = ReadMaterialParam_1406E76A0(&proxy->minimum);
    float period = ReadMaterialParam_1406E76A0(&proxy->period);
    if (period == 0.0f)
        period = 1.0f;

    const double phase = (g_ClientGlobals_14171F448->time - offset) * 6.283185307179586 / period;
    const float wave = static_cast<float>(sin(phase) * 0.5 + 0.5);
    SetProxyValue_1406E7A50(proxy, wave * (maximum - minimum) + minimum);
}


