// Source Engine: Engine core version string query and hash map slot accessor.
#include "tier0/platform.h"
#include <string.h>

// =============================================================================
// 0x1401ff470 CEngineClient::vfunc_329
// =============================================================================
struct ConVarInt329
{
    u8 pad00[0x6c];
    s32 value; // +0x6c
};

extern u8 g_bGameVersionLoaded;       // 0x14c119b84
extern char g_szGameVersion[128];     // 0x16710a2b0
extern ConVarInt329* g_cvSpinnerDebug;// 0x14232e648
extern "C" bool __fastcall Engine_ReadVersionFile(const char* filename, char* outBuf, s32 bufSize); // 0x140344830

// @decomp va=0x1401ff470 symbol=CEngineClient_vfunc_329 status=cleaned name=CEngineClient::vfunc_329 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall CEngineClient_vfunc_329(void* /*self*/)
{
    if (!g_bGameVersionLoaded)
    {
        g_bGameVersionLoaded = 1;
        if (!Engine_ReadVersionFile("gameversion.txt", g_szGameVersion, 128))
            strcpy(g_szGameVersion, "(dev)");
        if (g_cvSpinnerDebug->value)
            strcat(g_szGameVersion, " - spinner_debug_info");
    }
    return g_szGameVersion;
}

// =============================================================================
// 0x1401efa00 HashMap_FindValueIfType3
// =============================================================================
struct HashMapSlot
{
    u8 pad00[0x10];
    u8 value[0x0e]; // +0x10
    u16 type;       // +0x1e
};

struct HashMapObj
{
    u32 count;      // +0x00
    u32 pad04;      // +0x04
    u64 basePtr;    // +0x08 (low 48 bits)
};

extern "C" HashMapSlot** __fastcall HashMap_FindSlot(HashMapObj* self, HashMapSlot** outIt, const void* key); // 0x1401f0ec0

// @decomp va=0x1401efa00 symbol=HashMap_FindValueIfType3 status=cleaned name=sub_1401efa00 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall HashMap_FindValueIfType3(HashMapObj* self, const void* key)
{
    HashMapSlot* it;
    HashMap_FindSlot(self, &it, key);
    HashMapSlot* end = (HashMapSlot*)((self->basePtr & 0xffffffffffffull) + ((u64)self->count << 5));
    if (it == end || it->type != 3)
        return nullptr;
    return it->value;
}
