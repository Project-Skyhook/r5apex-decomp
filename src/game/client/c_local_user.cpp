#include "vscript/script_instance.h"
#include <cstring>

namespace
{
using namespace ScriptBinding;
struct CEntInfo
{
    u8* m_pEntity;     // +0x00
    s32 m_nSerialNumber; // +0x08
    u8 m_pad0C[0x14];
};

struct CHandle
{
    u16 m_Index;
    u16 m_Serial;
};

extern "C" CHandle g_LocalPlayerHandle_141732B04;
extern "C" CEntInfo g_EntInfo_141F33F58[];

extern "C" const char* g_Names_141319D50[];
extern "C" u8 g_Context_14D4E7368[];
extern "C" int FindUser_14078D2D0(VM*, const char*, u64, void*);

static DECOMP_FORCEINLINE u8* ResolveLocalPlayer()
{
    u32 handle;
    std::memcpy(&handle, &g_LocalPlayerHandle_141732B04, sizeof(handle));
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo* info = &g_EntInfo_141F33F58[u16(handle)];
    if (info->m_nSerialNumber != static_cast<volatile CHandle&>(g_LocalPlayerHandle_141732B04).m_Serial)
        return nullptr;

    return info->m_pEntity;
}

}

static FORCEINLINE const char* GetPlatformName(u8* player)
{
    u8 index = player[0x2219];

    return g_Names_141319D50[index];
}

// @decomp va=0x1407a7ba0 symbol=FindLocalUser_1407A7BA0 status=cleaned name=FindLocalUser subsys=client_entities
extern "C" DECOMP_NOINLINE int FindLocalUser_1407A7BA0(VM* vm)
{
    u8* player = ResolveLocalPlayer();
    int count = player ? FindUser_14078D2D0(vm, GetPlatformName(player),
        *reinterpret_cast<u64*>(player + 0x2220), g_Context_14D4E7368) : 0;
    return Finish(vm, count);
}
