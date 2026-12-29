// Source Engine: Trace/physics filter entity flag and studiohdr check (client and server).
#include "tier0/platform.h"

namespace
{
struct StudioHdrBlock
{
    uint8_t pad_0000[0x4];
    int32_t count; // 0x4
};

struct StudioHdr
{
    uint8_t pad_0000[0xb4];
    int32_t blockOffset; // 0xb4
};

struct ModelHandle
{
    uint8_t pad_0000[0x8];
    StudioHdr* hdr; // 0x8
};

struct FilterState
{
    uint8_t pad_0000[0xed];
    uint8_t m_bTriggered; // 0xed
};

struct ClientEntity
{
    void** vtable;
    uint8_t pad_0008[0x4d4];
    uint32_t m_flags; // 0x4dc
};

struct ServerEntity
{
    void** vtable;
    uint8_t pad_0008[0x3a0];
    uint32_t m_flags; // 0x3a8
};

typedef void* (*GetModelFn)(void* ent);
} // namespace

extern "C" ModelHandle* GetClientStudioHdr_1405A7500(void* model);
extern "C" ModelHandle* GetServerStudioHdr_140B38A40(void* model);

// @decomp va=0x1409e9080 symbol=Filter_CheckEntityFlag_Client_1409E9080 status=cleaned name=Filter_CheckEntityFlag_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Filter_CheckEntityFlag_Client_1409E9080(
    FilterState* self,
    ClientEntity* ent,
    uint32_t contentsMask)
{
    if (self->m_bTriggered || (contentsMask & 0x40000000u))
        return;

    if (ent->m_flags & 0x40000000u)
    {
        self->m_bTriggered = 1;
        return;
    }

    void* model = reinterpret_cast<GetModelFn>(ent->vtable[0x110 / 8])(ent);
    if (!model)
        return;

    ModelHandle* handle = GetClientStudioHdr_1405A7500(model);
    if (!handle)
        return;

    StudioHdr* hdr = handle->hdr;
    StudioHdrBlock* block = reinterpret_cast<StudioHdrBlock*>(
        reinterpret_cast<uint8_t*>(hdr) + hdr->blockOffset);
    if (block && block->count > 0)
        self->m_bTriggered = 1;
}

// @decomp va=0x140faf0d0 symbol=Filter_CheckEntityFlag_Server_140FAF0D0 status=cleaned name=Filter_CheckEntityFlag_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Filter_CheckEntityFlag_Server_140FAF0D0(
    FilterState* self,
    ServerEntity* ent,
    uint32_t contentsMask)
{
    if (self->m_bTriggered || (contentsMask & 0x40000000u))
        return;

    if (ent->m_flags & 0x40000000u)
    {
        self->m_bTriggered = 1;
        return;
    }

    void* model = reinterpret_cast<GetModelFn>(ent->vtable[0x188 / 8])(ent);
    if (!model)
        return;

    ModelHandle* handle = GetServerStudioHdr_140B38A40(model);
    if (!handle)
        return;

    StudioHdr* hdr = handle->hdr;
    StudioHdrBlock* block = reinterpret_cast<StudioHdrBlock*>(
        reinterpret_cast<uint8_t*>(hdr) + hdr->blockOffset);
    if (block && block->count > 0)
        self->m_bTriggered = 1;
}
