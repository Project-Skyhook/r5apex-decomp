#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte reserved[0x9e8];
    u64 visibility;
};
struct Entry { Entity* entity; u32 serial; byte reserved[20]; };
union Handle { u32 value; struct { u16 index, serial; }; };
struct Request
{
    byte reserved[0x50];
    u32 id;
    byte pad[0x7c - 0x54];
    int type;
    byte tail[0xa8 - 0x80];
};
struct ConVar { byte pad[0x6c]; int enabled; };
struct Reference
{
    struct Methods
    {
        void* pad[6];
        Entity* (*Get)(Reference*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* pad[3];
        Reference* (*Find)(Registry*, u32*);
    }* methods;
};

extern "C" Entry g_Entities_141F33F58[];
extern "C" volatile Handle g_LocalPlayer_14172E9CC;
extern "C" Registry g_Registry_1421B3FA8;
extern "C" ConVar* g_QueueEnabled_1422E44C8;
extern "C" int g_RequestCount_16432AAC0;
extern "C" bool g_IsDeferred_16432AAC4;
extern "C" Request g_Requests_16432AAC8[];
extern "C" byte g_clientBuffer_16432BFC8[];
extern "C" byte* CopyRecord_1406449B0(byte*, const byte*);
extern "C" void* Create_140646800(Request*, int);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

static FORCEINLINE Entity* LocalPlayer()
{
    u32 h = g_LocalPlayer_14172E9CC.value;
    if (h == ~0u)
        return nullptr;
    Entry& entry = g_Entities_141F33F58[u16(h)];
    return entry.serial == g_LocalPlayer_14172E9CC.serial ? entry.entity : nullptr;
}
}

// @decomp va=0x1406450b0 symbol=SubmitClientRequest_1406450B0 status=cleaned name=SubmitClientRequest subsys=client_entities
extern "C" DECOMP_NOINLINE bool SubmitClientRequest_1406450B0(Request* request, u32 id, void** result)
{
    if (result)
        *result = nullptr;
    if (!request->type)
        return false;

    Entity* local = LocalPlayer();
    id = request->id;
    auto* reference = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &id);
    auto* entity = reference ? reference->methods->Get(reference) : nullptr;
    if (local && entity)
    {
        const u64 mask = local->visibility;
        _ReadBarrier();
        if (!(entity->visibility & mask))
            return false;
    }

    if (g_QueueEnabled_1422E44C8->enabled && g_IsDeferred_16432AAC4 && g_RequestCount_16432AAC0 < 32)
    {
        Request& pending = g_Requests_16432AAC8[g_RequestCount_16432AAC0];
        CopyRecord_1406449B0(reinterpret_cast<byte*>(&pending), reinterpret_cast<const byte*>(request));
        ++g_RequestCount_16432AAC0;
    }
    else
    {
        EnterCriticalSection(g_clientBuffer_16432BFC8);
        void* created = Create_140646800(request, -1);
        if (result)
            *result = created;
        LeaveCriticalSection(g_clientBuffer_16432BFC8);
    }
    return true;
}
