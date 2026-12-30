#include "game/client/entity_root_parent.h"

namespace
{
struct Player
{
    u8  pad_00[0x38];
    s32 index;       // +0x38
    u8  pad_3C[0x2F94];
    u32 fallback;     // +0x2FD0
    u8  pad_2FD4[0xABF];
    u8  useTable;         // +0x3A93
};

struct ObserverSystemVtbl
{
    u8 pad_00[0x30];
    const u8* (*GetTable)(void* self);
};

struct ObserverSystem
{
    ObserverSystemVtbl* vtbl;
};

struct ClientSystemVtbl
{
    u8 pad_00[0x7F8];
    u8 (*Check)(void* self);
};

struct ClientSystem
{
    ClientSystemVtbl* vtbl;
};

extern "C" s32 ObserverMode_14066D190(Player*);
extern "C" ObserverSystem* g_Observers_141F34F78;
extern "C" ClientSystem* g_Client_14D415040;
static FORCEINLINE byte* ResolveHandle(u32 h)
{
    if (h == ~0u)
        return nullptr;
    const auto& slot = g_entList_141f33f58[u16(h)];
    return slot.serial == (h >> 16) ? slot.ent : nullptr;
}
}

// @decomp va=0x14066cf20 symbol=ObserverTarget_14066CF20 status=cleaned name=ObserverTarget subsys=client_entities
extern "C" DECOMP_NOINLINE void* ObserverTarget_14066CF20(Player* self)
{
    if (ObserverMode_14066D190(self) == 7)
        return nullptr;

    if (self->useTable && g_Observers_141F34F78)
    {
        const u8* tbl = g_Observers_141F34F78->vtbl->GetTable(g_Observers_141F34F78);
        if (tbl)
        {
            u32 hInput = *reinterpret_cast<const u32*>(tbl + s64(self->index) * 8 + 0x9FC);
            u32 h;
            _addcarry_u32(0, hInput, 0, &h);
            void* p = ResolveHandle(h);
            if (g_Client_14D415040->vtbl->Check(g_Client_14D415040) == 1)
                return p;
        }
    }
    self = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    return ResolveHandle(self->fallback);
}
