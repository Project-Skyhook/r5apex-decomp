// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entities (4 functions): CEqualsProxy::vfunc_1, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual void Reserved103();
    virtual void Reserved104();
    virtual void Reserved105();
    virtual void Reserved106();
    virtual int GetInt(unsigned short);
    virtual float GetFloat(unsigned short);
    virtual const float* GetVector(unsigned short);
    virtual void GetVector2(unsigned short, float*);
    virtual void GetVector3(unsigned short, float*);
    virtual void GetVector4(unsigned short, float*);
    virtual void Reserved113();
    virtual void Reserved114();
    virtual void Reserved115();
    virtual void Reserved116();
    virtual void Reserved117();
    virtual void SetInt(unsigned short, int);
    virtual void SetFloat(unsigned short, float);
    virtual void Reserved120();
    virtual void SetVector2(unsigned short, float, float);
    virtual void Reserved122();
    virtual void SetVector3(unsigned short, float, float, float);
    virtual void Reserved124();
    virtual void SetVector4(unsigned short, float, float, float, float);
};

struct MaterialParam
{
    Material* material;
    short id;
    int type;
    float fallback;
    int component;
};

struct Proxy
{
    void* methods;
    Material* material;
    short resultVar;
    int resultType;
    int component;
    int reserved;
    unsigned short leftVar;
    unsigned short rightVar;
    int leftType;
    int rightType;
};

DECOMP_FORCEINLINE void ReadValue(Material* material, unsigned short id, int type, float* value)
{
    float scalar;
    switch (type)
    {
    case 0:
        scalar = _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(material->GetInt(id))));
        break;
    case 1:
        scalar = material->GetFloat(id);
        break;
    case 2:
        material->GetVector2(id, value);
        value[2] = 0.0f;
        value[3] = 0.0f;
        return;
    case 3:
        material->GetVector3(id, value);
        _mm_store_ss(value + 3, _mm_setzero_ps());
        return;
    case 4:
        material->GetVector4(id, value);
        return;
    default:
        return;
    }
    _mm_storeu_ps(value, _mm_set1_ps(scalar));
}

extern "C" void SetValue_1406E7A50(Proxy*, float);
extern "C" void SetValue_1406E7C30(Proxy*, float, float, float, float);
}

// @decomp va=0x140708070 symbol=BindEqualsProxy status=cleaned name=CEqualsProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindEqualsProxy(Proxy* proxy)
{
    float value[4];
    ReadValue(proxy->material, proxy->leftVar, proxy->leftType, value);

    if (proxy->component >= 0)
        SetValue_1406E7A50(proxy, value[0]);
    else
        SetValue_1406E7C30(proxy, value[0], value[1], value[2], value[3]);
}

// @decomp va=0x140708c30 symbol=BindAbsProxy status=cleaned name=CAbsProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindAbsProxy(Proxy* proxy)
{
    float value[4];
    ReadValue(proxy->material, proxy->leftVar, proxy->leftType, value);

    for (int i = 0; i < 4; ++i)
        value[i] = static_cast<float>(fabs(static_cast<double>(value[i])));

    if (proxy->component >= 0)
        SetValue_1406E7A50(proxy, value[0]);
    else
        SetValue_1406E7C30(proxy, value[0], value[1], value[2], value[3]);
}




// @decomp va=0x1406e76a0 symbol=ReadMaterialParam_1406E76A0 status=cleaned name=ReadMaterialParam subsys=client_entities
extern "C" DECOMP_NOINLINE float ReadMaterialParam_1406E76A0(MaterialParam* param)
{
    if (param->id == -1)
        return param->fallback;
    if (param->type == 1)
        return param->material->GetFloat(param->id);
    if (param->type == 0)
        return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(param->material->GetInt(param->id))));
    if (param->component >= param->type)
        return 0.0f;
    return param->material->GetVector(param->id)[param->component];
}



// @decomp va=0x1406e7c30 symbol=SetValue_1406E7C30 status=cleaned name=SetValue subsys=client_entities
extern "C" DECOMP_NOINLINE void SetValue_1406E7C30(Proxy* proxy, float x, float y, float z, float w)
{
    switch (proxy->resultType)
    {
    case 0:
        return proxy->material->SetInt(proxy->resultVar, static_cast<int>(x));
    case 1:
        return proxy->material->SetFloat(proxy->resultVar, x);
    case 2:
        return proxy->material->SetVector2(proxy->resultVar, x, y);
    case 3:
        return proxy->material->SetVector3(proxy->resultVar, x, y, z);
    case 4:
        return proxy->material->SetVector4(proxy->resultVar, x, y, z, w);
    }
}

