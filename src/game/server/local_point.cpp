#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

namespace ServerLocalPoint
{
struct Entity;
extern "C" void Update_140D00790(Entity*);
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
    }
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;

    byte pad2[0x400 - 0x234];
    float frame[3][4];
};
struct LocalPoint
{
    byte pad[0x1c];
    Handle parent;
    Vector offset;
};
}
using namespace ServerLocalPoint;

// @decomp va=0x140de5a40 symbol=GetWorldPoint_140DE5A40 status=cleaned name=sub_140de5a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* GetWorldPoint_140DE5A40(Vector* out, LocalPoint* point)
{
    if (point->parent.get())
    {
        Entity* entity = point->parent.get();
        if (static_cast<byte>(entity->flags >> 11) & 1)
            Update_140D00790(entity);
        const Vector& p = point->offset;
        auto& m = entity->frame;
        out->x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
        out->y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
        out->z = PointerOps::ThroughCarry(m[2])[0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
    }
    return out;
}
