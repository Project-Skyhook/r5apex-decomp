// Source Engine entity network variable getters.

#include "tier0/platform.h"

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

void* __fastcall sub_1407bee60(void* ent);
s32   __fastcall sub_140c18a70(const char* name, void* table, s32 kind, s32 flag, void* out);
void  __fastcall sub_140c18ea0(void* target, const char* name, s32 idx, s32* out);
}

static FORCEINLINE void* ResolveHdl(u32 h)
{
    void* r = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        u32 idx = static_cast<u16>(h);
        if (g_EntityList_14241f1a8[idx].serial == (h >> 16))
            r = g_EntityList_14241f1a8[idx].ent;
    }
    return r;
}

// @decomp va=0x140b3fea0 symbol=Ent_GetNetVarInt status=cleaned name=sub_140b3fea0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Ent_GetNetVarInt(u8* self, const char* name)
{
    void* tbl = sub_1407bee60(self);
    s32 idx = sub_140c18a70(name, tbl, 3, -1, nullptr);
    if (idx < 0)
        return 0;
    s32 out = 0;
    void* ent = ResolveHdl(*reinterpret_cast<u32*>(self + 0xb10));
    sub_140c18ea0(ent, name, idx, &out);
    return out;
}
