#include "tier0/platform.h"

// @decomp va=0x14034f770 size=8 symbol=Proxy_14034F770 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F770(void*, void*, const s8* data, int* out)
{
    *out = *data;
}

// @decomp va=0x14034f780 size=8 symbol=Proxy_14034F780 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F780(void*, void*, const s16* data, int* out)
{
    *out = *data;
}

// @decomp va=0x14034f790 size=7 symbol=Proxy_14034F790 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F790(void*, void*, const s32* data, int* out)
{
    *out = *data;
}

// @decomp va=0x14034f7a0 size=8 symbol=Proxy_14034F7A0 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F7A0(void*, void*, const u8* data, int* out)
{
    *out = *data;
}

// @decomp va=0x14034f7b0 size=8 symbol=Proxy_14034F7B0 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F7B0(void*, void*, const u16* data, int* out)
{
    *out = *data;
}

// @decomp va=0x14034f7c0 size=4 symbol=Proxy_14034F7C0 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_14034F7C0(void*, void*, void* data, void** out)
{
    *out = data;
}

// @decomp va=0x14034f7d0 size=4 symbol=Proxy_14034F7D0 status=cleaned
extern "C" DECOMP_NOINLINE void* Proxy_14034F7D0(void*, void*, void* data)
{
    return data;
}

// @decomp va=0x14034f7e0 size=4 symbol=Proxy_14034F7E0 status=cleaned
extern "C" DECOMP_NOINLINE void* Proxy_14034F7E0(void*, void*, void** data)
{
    return *data;
}

namespace
{
struct RecvValue
{
    byte pad[0x20];
    union { byte small; u16 word; u32 integer; };
};
}

// @decomp va=0x1405a7e00 size=8 symbol=Proxy_1405A7E00 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_1405A7E00(const RecvValue* value, void*, byte* out)
{
    *out = value->small;
}

// @decomp va=0x1405a7e10 size=9 symbol=Proxy_1405A7E10 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_1405A7E10(const RecvValue* value, void*, u16* out)
{
    *out = value->word;
}

// @decomp va=0x1405a7e20 size=7 symbol=Proxy_1405A7E20 status=cleaned
extern "C" DECOMP_NOINLINE void Proxy_1405A7E20(const RecvValue* value, void*, u32* out)
{
    *out = value->integer;
}

extern "C" bool g_NetworkMode_14C18A005;
extern "C" bool g_NetworkModeDirty_141845E61;

// @decomp va=0x14034cda0 size=24 symbol=EnableNetworkMode status=cleaned
extern "C" DECOMP_NOINLINE void EnableNetworkMode()
{
    if (!g_NetworkMode_14C18A005)
    {
        g_NetworkMode_14C18A005 = true;
        g_NetworkModeDirty_141845E61 = true;
    }
}

// @decomp va=0x14034cdc0 size=24 symbol=DisableNetworkMode status=cleaned
extern "C" DECOMP_NOINLINE void DisableNetworkMode()
{
    if (g_NetworkMode_14C18A005)
    {
        g_NetworkMode_14C18A005 = false;
        g_NetworkModeDirty_141845E61 = true;
    }
}
