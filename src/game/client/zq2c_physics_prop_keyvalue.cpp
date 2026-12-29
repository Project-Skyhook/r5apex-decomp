// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct PhysicsProp
{
    byte reservedBeforeModel[0x30];
    const char* modelName;
    byte reservedBeforeHealth[0x3e0 - 0x38];
    int health;
    byte reservedBeforeFadeIndex[0x742 - 0x3e4];
    unsigned short fadeIndex;
    byte reservedBeforeFadeDistance[0x804 - 0x744];
    float fadeDistance;
    byte reservedBeforePhysicsMode[0x1310 - 0x808];
    int physicsMode;
    byte reservedBeforeDamageScale[0x131c - 0x1314];
    float physicsDamageScale;
    unsigned spawnFlags;
    float inertiaScale;
    float gravityScale;
    float angularDamping;
    float linearDamping;
};

struct FadeRecord
{
    float distance;
    byte reserved[12];
};
DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

extern "C" byte g_ModelNamePool_1647CCF48;
extern "C" FadeRecord g_FadeRecords_1643F2B64[];
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" long long ParseInteger_14047C560(const char*);
extern "C" float ParseFloat_14047C650(const char*);
extern "C" const char* InternModelName_14047BDA0(void*, const char*);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, long long);
extern "C" bool BaseKeyValue_1407D59C0(PhysicsProp*, const char*, const char*);

// @decomp va=0x140738a70 symbol=PhysicsPropKeyValue_140738A70 status=cleaned name=C_PhysPropClientside::vfunc_29 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PhysicsPropKeyValue_140738A70(PhysicsProp* prop, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "physdamagescale"))
    {
        prop->physicsDamageScale = static_cast<float>(ParseDouble_1411B2F0C(value));
    }
    else if (!Compare_140466D30(key, "health"))
    {
        prop->health = static_cast<int>(ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "spawnflags"))
    {
        prop->spawnFlags = static_cast<unsigned>(ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "model"))
    {
        prop->modelName = value && *value ? InternModelName_14047BDA0(&g_ModelNamePool_1647CCF48, value) : nullptr;
    }
    else if (!Compare_140466D30(key, "fadedist"))
    {
        const float distance = ParseFloat_14047C650(value);
        const unsigned index = prop->fadeIndex;
        prop->fadeDistance = distance;
        g_FadeRecords_1643F2B64[index].distance = distance;
    }
    else if (!Compare_140466D30(key, "inertiaScale"))
    {
        prop->inertiaScale = ParseFloat_14047C650(value);
    }
    else if (!Compare_140466D30(key, "GravityScale"))
    {
        const __m128 gravity = _mm_set_ss(ParseFloat_14047C650(value));
        prop->gravityScale = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(gravity, _mm_setzero_ps()), _mm_set_ss(1.0f)));
    }
    else if (!Compare_140466D30(key, "AngularDamping"))
    {
        const __m128 damping = _mm_set_ss(ParseFloat_14047C650(value));
        prop->angularDamping = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), damping));
    }
    else if (!Compare_140466D30(key, "LinearDamping"))
    {
        const __m128 damping = _mm_set_ss(ParseFloat_14047C650(value));
        prop->linearDamping = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), damping));
    }
    else if (!Compare_140466D30(key, "skin"))
    {
        SetPropSkin_1405F9DE0(prop, ParseInteger_14047C560(value));
    }
    else if (!Compare_140466D30(key, "physicsmode"))
    {
        prop->physicsMode = static_cast<int>(ParseInteger_14047C560(value));
    }
    else if (!BaseKeyValue_1407D59C0(prop, key, value))
        return false;
    return true;
}

