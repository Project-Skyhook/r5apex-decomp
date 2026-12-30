// @decomp-ltcg
#include "mathlib/vector.h"

namespace ClientLinks
{
struct Entity
{
    byte data[0x118];
    u32 parent;
    byte pad0[0xa2e - 0x11c];
    bool enabled;
    byte pad1[0x2188 - 0xa2f];
    Vector position;
    byte pad2[0x2860 - 0x2194];
    u32 primary;
    byte pad3[8];
    u8 primaryFlag;
    byte pad4[0x2898 - 0x286d];
    u32 secondary;
    byte pad5[12];
    u8 secondaryFlag;
    byte pad6[0x2a4c - 0x28a9];
    int mode;
    byte pad7[0x3138 - 0x2a50];
    u32 partner;
};

struct EntSlot
{
    Entity* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_Entities_141F33F58[];

static FORCEINLINE Entity* ResolveClientHandle(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    return g_Entities_141F33F58[h & 0xffffu].serial == (h >> 16)
        ? g_Entities_141F33F58[h & 0xffffu].ent : nullptr;
}

static DECOMP_NOINLINE u8 GetHandleFlag854_140854090(Entity* self)
{
    if (ResolveClientHandle(self->primary))
        return self->primaryFlag;
    if (ResolveClientHandle(self->secondary))
        return self->secondaryFlag;
    return 0;
}
extern "C" void ToWorld_14086B530(Entity*, Vector*, Vector*);
extern "C" void FromWorld_14086B1F0(Entity*, Vector*, Vector*);

// @decomp va=0x140869fc0 symbol=ClearClientLink_140869FC0 status=cleaned name=ClearClientLink subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearClientLink_140869FC0(Entity* self)
{
    if (GetHandleFlag854_140854090(self) && ResolveClientHandle(self->parent))
    {
        Vector a, b;
        auto& position = self->position;
        ToWorld_14086B530(self, &a, &position);
        FromWorld_14086B1F0(self, &b, &a);
        position.x = b.x;
        position.y = b.y;
        position.z = b.z;
    }
    self->primary = 0xffffffffu;
}

extern "C" u8 GetState_1407D1380(Entity*);

// @decomp va=0x1408709e0 symbol=CheckEntityPair_1408709E0 status=cleaned name=CheckEntityPair subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckEntityPair_1408709E0(Entity* self)
{
    if (self->mode != 4)
        return false;
    if (!ResolveClientHandle(self->parent))
        return false;
    if (GetState_1407D1380(self) != 3)
        return false;
    // State 3 requires a live partner.
    Entity* other = ResolveClientHandle(self->partner);
    return other->enabled || self->enabled;
}
}
