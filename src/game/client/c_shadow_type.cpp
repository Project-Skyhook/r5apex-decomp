// @decomp-ltcg
#include "mathlib/vector.h"
#include "tier1/convar_ref.h"
#include "game/client/entity_root_parent.h"

static DECOMP_NOINLINE u8* FindRootParent_1407D8850(u8* entity)
{
    return FindRootParent(entity);
}

extern "C" ConsoleVariable::ConVar* g_ShadowSize_1422B6B28;

static FORCEINLINE int GetShadowType(u8* self)
{
    u8* entity = self - 0x10;
    u8* parent = FindRootParent_1407D8850(entity);
    if (parent != entity)
    {
        using ShadowType = int (*)(u8*);
        auto* renderable = parent + 0x10;
        return (*reinterpret_cast<ShadowType**>(renderable))[0x110 / 8](renderable);
    }
    if (self[0x12f2])
        return 2;
    using Bounds = void (*)(u8*, Vector*, Vector*);
    Vector mins, maxs;
    (*reinterpret_cast<Bounds**>(self))[0x98 / 8](self, &mins, &maxs);
    float y = maxs.y - mins.y;
    float x = maxs.x - mins.x;
    float z = maxs.z - mins.z;
    __m128 extent = _mm_max_ss(_mm_set_ss(x), _mm_set_ss(y));
    float size = _mm_cvtss_f32(_mm_max_ss(extent, _mm_set_ss(z)));
    return size >= g_ShadowSize_1422B6B28->number ? 3 : 0;
}

// @decomp va=0x140693a30 symbol=ClientShadowType_140693A30 status=cleaned name=ClientShadowType subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientShadowType_140693A30(u8* self)
{
    return GetShadowType(self);
}

// @decomp va=0x1406963b0 symbol=SimpleShadowType_1406963B0 status=cleaned name=SimpleShadowType subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned SimpleShadowType_1406963B0(u8* self)
{
    unsigned type = GetShadowType(self);
    return type > 1u ? 1u : type;
}
