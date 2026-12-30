#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Variant { void* object; u32 count; u16 flags; u16 type; };
struct EntHandleEntry { u8* ptr; s32 serial; byte reserved[20]; };
extern "C" EntHandleEntry g_EntHandles_141F33F58[];
extern "C" void* GetScriptInstance_1407D9330(u8*);

static __forceinline u8* LookupEnt(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == static_cast<s32>(h >> 16))
            return e->ptr;
    }
    return nullptr;
}
}

// @decomp va=0x1408b0f40 symbol=ToVariant8B0_1408B0F40 status=cleaned name=ToVariant subsys=client_entities
extern "C" DECOMP_NOINLINE void ToVariant8B0_1408B0F40(u8* src, Variant* out)
{
    switch (*reinterpret_cast<s32*>(src))
    {
    case 1:
    case 3:
        *out = *reinterpret_cast<Variant*>(src + 8);
        break;
    case 2:
    {
        u8* ent = LookupEnt(*reinterpret_cast<u32*>(src + 4));
        void* instance = ent ? GetScriptInstance_1407D9330(ent) : nullptr;
        out->type = 0x23;
        out->object = instance;
        break;
    }
    }
}
