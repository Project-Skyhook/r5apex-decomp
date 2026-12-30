// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct DirtyList
{
    byte pad[0x40];
    s16 flags[32768];
};
struct Globals
{
    byte pad[0x78];
    DirtyList* dirty;
};
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" unsigned g_OffA_142388368;
extern "C" unsigned g_OffB_142387ECC;
struct Player
{
    struct Methods
    {
        void* pad[223];
        void (*NotifyFlags)(Player*, u32*);
        void* gap[45];
        void (*NotifyComponent)(Player*, float*);
    }* methods;
    byte pad[0x50];
    s16 dirtyIndex;
    byte pad2[0x234 - 0x5a];
    u32 flags;
    byte pad3[0x56c - 0x238];
    Vector value;
    byte pad4[0x5f08 - 0x578];
    byte* data;
    byte pad5[0x65f0 - 0x5f10];
    int stance;
};

static FORCEINLINE void Set(Vector* value, float& field, float next)
{
    if (field != next)
    {
        Player* player = reinterpret_cast<Player*>(reinterpret_cast<byte*>(value) - 0x56c);
        player->methods->NotifyComponent(player, &field);
        field = next;
    }
}
}

// @decomp va=0x140bfa0d0 symbol=Player_SetCrouchState_140BFA0D0 status=cleaned subsys=particles
extern "C" void Player_SetCrouchState_140BFA0D0(Player* self)
{
    u32 current = self->flags;
    u32 next = current | 2;
    if (current != next)
    {
        self->methods->NotifyFlags(self, &self->flags);
        self->flags = next;
    }
    if (self->stance != 2)
    {
        const s16 slot = self->dirtyIndex;
        if (slot != -1)
            _InterlockedOr16(&g_pGlobals_14D4EC368->dirty->flags[slot], 0x200);
        self->stance = 2;
    }
    const Vector& src = *reinterpret_cast<Vector*>(self->data + g_OffB_142387ECC + g_OffA_142388368);
    Vector* value = &self->value;
    Set(value, value->x, src.x);
    Set(value, value->y, src.y);
    Set(value, value->z, src.z);
}
