#include "tier0/platform.h"
#include "tier0/memalloc.h"

namespace NetInit2A1FF0
{

struct ConVar
{
    u8 pad00[0x6c];
    s32 nValue; // +0x6c
};

struct IObj58
{
    struct Vtbl
    {
        u8 pad00[0x58];
        void (*Fn58)(void*, s32, s32);
    }* vtbl;
};

struct IObj18
{
    struct Vtbl
    {
        u8 pad00[0x18];
        void (*Fn18)(void*);
    }* vtbl;
};

struct SocketA
{
    struct Vtbl
    {
        void* fn00;
        void (*Destroy)(SocketA*);
        u8 pad10[0x28];
        bool (*Init)(SocketA*, u32); // +0x38
    }* vtbl;
    u64 f08;          // +0x08
    u64 f10;          // +0x10
    u64 f18;          // +0x18
    u64 f20;          // +0x20
    u64 f28;          // +0x28
    u64 f30;          // +0x30
    u64 f38;          // +0x38
    u8 pad40[0x07];
    u8 f47;           // +0x47
    u8 pad48[0x04];
    u32 f4c;          // +0x4c
};
static_assert(sizeof(SocketA) == 0x50, "SocketA size");

struct ChannelInner
{
    void* vtbl;       // +0x00
    s32 f08;          // +0x08
    u32 pad0c;
    u64 f10;          // +0x10
    u64 f18;          // +0x18
    u64 f20;          // +0x20
    s32 f28;          // +0x28
    u8 pad2c[0x34];
};
static_assert(sizeof(ChannelInner) == 0x60, "ChannelInner size");

#pragma pack(push, 4)
struct ChannelOuter
{
    struct Vtbl
    {
        void* fn00;
        bool (*Init)(ChannelOuter*, s32, u32); // +0x08
    }* vtbl;
    u8 pad08[0x800];
    s32 f808;            // +0x808
    u32 pad80c;
    ChannelInner* inner; // +0x810
    s32 f818;            // +0x818
    u64 f81c;            // +0x81c
    u32 pad824;
};
#pragma pack(pop)
static_assert(sizeof(ChannelOuter) == 0x828, "ChannelOuter size");

struct ChannelSlot
{
    ChannelOuter* ch;    // +0x00
    u8 pad08[0x40a28];
};
static_assert(sizeof(ChannelSlot) == 0x40a30, "ChannelSlot size");

extern "C"
{
    extern ConVar* g_pCvarEnable_141746298;
    extern ConVar* g_pCvarPostInit_141746338;
    extern IObj58 g_Obj58_141741310;
    extern IObj18* g_pObj18_14B3836B8;
    extern u8 g_bStarted_14B383392;
    extern u32 g_Port_141718B0C;
    extern SocketA* g_pSocketA_14B383678;
    extern ChannelOuter* g_pChanOuter_14B383698;
    extern ChannelSlot g_ChanSlots_1606AA9C0[2];

    extern void* g_VtblSocketA_14133C2B8[];
    extern bool (*g_pfnSocketAInit_14133C2F0)(SocketA*, u32);
    extern void* g_VtblInner_141354410[];
    extern void* g_VtblOuter_1413540F0[];

    void NetShutdown_1402A2320();
    void NetPostInit_1402A4250();
}

static FORCEINLINE ChannelOuter* AllocChannel()
{
    ChannelInner* inner = static_cast<ChannelInner*>(MemAlloc_Get()->AllocImpl(sizeof(ChannelInner)));
    if (inner)
    {
        inner->vtbl = g_VtblInner_141354410;
        inner->f10 = 0;
        inner->f18 = 0;
        inner->f20 = 0;
        inner->f28 = -1;
        inner->f08 = 0;
    }
    else
    {
        inner = nullptr;
    }

    ChannelOuter* outer = static_cast<ChannelOuter*>(MemAlloc_Get()->AllocImpl(sizeof(ChannelOuter)));
    if (outer)
    {
        outer->vtbl = reinterpret_cast<ChannelOuter::Vtbl*>(g_VtblOuter_1413540F0);
        outer->f808 = 0;
        outer->f81c = 0;
        outer->f818 = 0;
        outer->inner = inner;
    }
    else
    {
        outer = nullptr;
    }
    return outer;
}

} // namespace NetInit2A1FF0

using namespace NetInit2A1FF0;

// @decomp va=0x1402a1ff0 symbol=Net_InitSockets_1402A1FF0 status=cleaned name=sub_1402a1ff0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Net_InitSockets_1402A1FF0()
{
    if (!g_pCvarEnable_141746298->nValue)
        return false;

    NetShutdown_1402A2320();
    g_bStarted_14B383392 = 1;
    g_Obj58_141741310.vtbl->Fn58(&g_Obj58_141741310, -1, 0);

    u32 port = g_Port_141718B0C;
    SocketA* sock = static_cast<SocketA*>(MemAlloc_Get()->AllocImpl(sizeof(SocketA)));
    if (sock)
    {
        sock->vtbl = reinterpret_cast<SocketA::Vtbl*>(g_VtblSocketA_14133C2B8);
        sock->f4c = 0x3000;
        sock->f47 = 0;
        sock->f10 = 0;
        sock->f18 = 0;
        sock->f30 = 0;
        sock->f38 = ~0ull;
        sock->f20 = 0;
        sock->f08 = 0;
        if (g_pfnSocketAInit_14133C2F0(sock, port))
            goto sock_ok;
        sock->vtbl->Destroy(sock);
    }
    sock = nullptr;
sock_ok:
    g_pSocketA_14B383678 = sock;

    g_Obj58_141741310.vtbl->Fn58(&g_Obj58_141741310, -1, 0);
    ChannelOuter* primary = AllocChannel();
    ChannelOuter::Vtbl* pv = primary->vtbl;
    g_pChanOuter_14B383698 = primary;
    if (!pv->Init(primary, 5, g_Port_141718B0C))
    {
        NetShutdown_1402A2320();
        return false;
    }

    for (s64 off = 0; off < 2 * 0x40a30; off += 0x40a30)
    {
        g_Obj58_141741310.vtbl->Fn58(&g_Obj58_141741310, -1, 0);
        ChannelOuter* ch = AllocChannel();
        (*reinterpret_cast<ChannelSlot*>(reinterpret_cast<u8*>(g_ChanSlots_1606AA9C0) + off)).ch = ch;
        if (!ch->vtbl->Init(ch, 5, g_Port_141718B0C))
        {
            NetShutdown_1402A2320();
            return false;
        }
    }

    g_Obj58_141741310.vtbl->Fn58(&g_Obj58_141741310, -1, 0);
    NetPostInit_1402A4250();
    if (g_pCvarPostInit_141746338->nValue && g_pObj18_14B3836B8)
        g_pObj18_14B3836B8->vtbl->Fn18(g_pObj18_14B3836B8);
    return true;
}
