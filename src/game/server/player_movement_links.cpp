#include <intrin.h>
#include "tier0/platform.h"

#include "mathlib/vector.h"

namespace PlayerMovement
{
struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];
bool        __fastcall Player_Check_140bde620(void* self);
void        __fastcall Player_VecOpA_140bf6d60(void* self, Vector* out, Vector* in);
void        __fastcall Player_VecOpB_140bf6a20(void* self, Vector* out, Vector* in);
}

static FORCEINLINE void* ResolveEntityHandle(u32 h)
{
    u32 copy;
    _addcarry_u32(0, 0, h, &copy);
    if (copy == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ent;
}

// @decomp va=0x140bf5750 symbol=Player_ClearLinkedEntity_140BF5750 status=cleaned name=sub_140bf5750 subsys=particles
extern "C" DECOMP_NOINLINE void Player_ClearLinkedEntity_140BF5750(u8* self)
{
    if (Player_Check_140bde620(self) && ResolveEntityHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        Vector a, b;
        Player_VecOpA_140bf6d60(self, &a, reinterpret_cast<Vector*>(self + 0x5e60));
        Player_VecOpB_140bf6a20(self, &b, &a);
        *reinterpret_cast<float*>(self + 0x5e60) = b.x;
        *reinterpret_cast<float*>(self + 0x5e64) = b.y;
        *reinterpret_cast<float*>(self + 0x5e68) = b.z;
    }
    void** vtbl = *reinterpret_cast<void***>(self + 0x6870);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(self + 0x6870, self + 0x6878);
    *reinterpret_cast<u32*>(self + 0x6878) = 0xFFFFFFFFu;
}
}
