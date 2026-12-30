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

namespace
{
struct State
{
    u8 reserved[8];
    u32 handle;
    u8 pad[0x6ed8 - 12];
    char name[64];
    int index;
    char alternate[64];
};
extern "C" State* GetState_140967BA0();
extern "C" void Release_140A4DE10(u8*, const char*);
extern "C" void Reset_140963A50(State*);
}

// @decomp va=0x140967ad0 symbol=ReleaseHudBindings_140967AD0 status=cleaned name=ReleaseHudBindings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ReleaseHudBindings_140967AD0()
{
    State* state = GetState_140967BA0();
    u32 handle = state->handle;
    if (ResolveClientHandle(handle))
    {
        u8* entity = ResolveClientHandle(handle);
        State* active = GetState_140967BA0();
        if (active->name[0])
        {
            Release_140A4DE10(entity, active->name);
            active->name[0] = 0;
            active->index = 0;
        }
        if (active->alternate[0])
        {
            Release_140A4DE10(entity, active->alternate);
            active->alternate[0] = 0;
        }
    }
    Reset_140963A50(state);
}
