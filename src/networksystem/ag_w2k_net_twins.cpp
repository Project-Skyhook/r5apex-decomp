// Network subsystem client address lookup and slot helper.
#include "tier0/platform.h"
#include <cstring>

namespace AgW2KNetTwins
{
#pragma pack(push, 4)
struct NetAdr
{
    s32 type;
    u64 ip[2];
    u16 port;
    u8 pad;
    u8 scope;

    FORCEINLINE bool Equals(const NetAdr& other) const
    {
        if (other.type != type || scope != other.scope)
            return false;
        if (type == 1)
            return true;
        return type == 2 && port == other.port && !std::memcmp(ip, other.ip, 16);
    }
};
#pragma pack(pop)

struct NetChan
{
    u8 pad00[0x1ab0];
    NetAdr remote;
};

struct ClientSlot
{
    u8 pad00[0x3a0];
    NetChan* chan;
    u8 pad3a8[8];
    s32 state;
    u8 pad3b4[0x1ec];
    u8 isFake;
    u8 pad5a1[0x4a4c0 - 0x5a1];
};
static_assert(sizeof(ClientSlot) == 0x4a4c0, "ClientSlot size");

struct NetServer
{
    u8 pad00[0x3bc];
    s32 maxClients;
    u8 pad3c0[0x40];
    ClientSlot slots[1];
};

// @decomp va=0x140310c20 size=163 status=cleaned symbol=NetServer_FindClientByAdr_140310C20 subsys=network
extern "C" DECOMP_NOINLINE ClientSlot* NetServer_FindClientByAdr_140310C20(NetServer* self, const NetAdr* adr)
{
    for (s32 i = 0; i < self->maxClients; ++i)
    {
        ClientSlot* slot = &self->slots[i];
        if (!slot->isFake && slot->state >= 2 && adr->Equals(slot->chan->remote))
            return slot;
    }
    return nullptr;
}

struct NetSlotObj
{
    u8 pad00[0x0c];
    u16 m_wC;
    u8 pad0E[0x32];
    s32 m_n40;
    s32 m_n44;
};

extern "C" s32 (__stdcall *__imp_NetCall_14C119A88)(s32, u32, void*, s32, u16);

// @decomp va=0x1402f3970 size=51 status=cleaned symbol=NetSlot_CallHelper_1402F3970 subsys=network
extern "C" DECOMP_NOINLINE void NetSlot_CallHelper_1402F3970(NetSlotObj* self, void* arg)
{
    u32 v = self->m_wC;
    self->m_n40 = __imp_NetCall_14C119A88(0x10, v, arg, 0, 0x10);
    self->m_n44 = 0;
}
} // namespace AgW2KNetTwins
