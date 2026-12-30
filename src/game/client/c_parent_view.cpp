// @decomp-ltcg
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

#include "mathlib/vector.h"

extern "C" Vector g_Origin_167215060;

// @decomp va=0x14067e650 symbol=GetOwnerPosition_14067E650 status=cleaned name=GetOwnerPosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetOwnerPosition_14067E650(u8* self, Vector* out)
{
    u8* owner = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x2f44));
    if (!owner)
    {
        *out = g_Origin_167215060;
        return out;
    }
    using Query = bool (*)(u8*);
    using Get = const Vector* (*)(u8*);
    Vector result;
    if ((*reinterpret_cast<Query**>(owner))[0x4f0 / 8](owner) || (*reinterpret_cast<Query**>(owner))[0x4e0 / 8](owner))
    {
        Vector* v = reinterpret_cast<Vector*>(self + 0x19bc);
        result.x = v->x;
        result.y = v->y;
        result.z = v->z;
    }
    else
    {
        const Vector* v = (*reinterpret_cast<Get**>(owner))[0x40 / 8](owner);
        result.x = v->x;
        result.y = v->y;
        result.z = v->z;
    }
    *out = result;
    return out;
}

extern "C" void GetView_140619ED0(u8*, Vector*, Vector*);

// @decomp va=0x1405fa5d0 symbol=GetParentView_1405FA5D0 status=cleaned name=GetParentView subsys=client_entities
extern "C" DECOMP_NOINLINE void GetParentView_1405FA5D0(u8* self, int, Vector* position, Vector* angles)
{
    u8* parent = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x118));
    using Query = bool (*)(u8*);
    using Get = Vector* (*)(u8*, Vector*);
    if ((*reinterpret_cast<Query**>(parent))[0x4b8 / 8](parent))
    {
        Vector temp;
        Vector* pos = (*reinterpret_cast<Get**>(parent))[0x638 / 8](parent, &temp);
        position->x = pos->x;
        position->y = pos->y;
        position->z = pos->z;
        Vector* rot = (*reinterpret_cast<Get**>(parent))[0x648 / 8](parent, &temp);
        angles->x = rot->x;
        angles->y = rot->y;
        angles->z = rot->z;
    }
    else
        GetView_140619ED0(parent, position, angles);
}
