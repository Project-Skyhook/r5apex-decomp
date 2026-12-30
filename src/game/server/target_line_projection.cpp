// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include "mathlib/line_projection.h"

namespace
{
static DECOMP_NOINLINE f32 CalcLineParam_14042F970(const Vector* pPt, const Vector* pA, const Vector* pB, volatile Vector* pDir)
{
    return MathLib::LineParameter(pPt, pA, pB, pDir);
}

struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45C[0x6650 - 0x45c];
    Vector end;
    byte pad665C[12];
    u32 target;
    byte pad666C[0x66b8 - 0x666c];
    Vector start;
};
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE const Vector* Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return &entity->origin;
}

template<bool Check>
static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (Check && handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

}

// @decomp va=0x140cb1900 size=302 symbol=ProjectToTargetLine status=cleaned subsys=server_and_world
extern "C" void ProjectToTargetLine(Entity* self, Vector* out)
{
    Vector delta;
    float x, y, scale;
    if (Resolve<true>(self->target))
    {
        scale = CalcLineParam_14042F970(Origin(self), &self->start, Origin(Resolve<false>(self->target)), &delta);
        const volatile Vector& dir = delta;
        x = scale * dir.x;
        y = scale * dir.y;
        const Vector* start = &self->start;
        out->x = x + start->x;
        out->y = y + start->y;
        out->z = delta.z * scale + start->z;
    }
    else
    {
        scale = CalcLineParam_14042F970(Origin(self), &self->start, &self->end, &delta);
        x = delta.x * scale;
        y = delta.y * scale;
        const Vector* start = &self->start;
        out->x = x + start->x;
        out->y = y + start->y;
        out->z = delta.z * scale + start->z;
    }
}
