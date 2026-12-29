// Source Engine: Network helpers (string table delta processing, HTTP response buffer write callback,
// store authentication JSON parser, recursive net group value setter, and snapshot pool teardown).
#include "tier0/platform.h"
#include <cstdlib>
#include <cstring>

// =============================================================================
// 0x14028e300: CClientState__ProcessUpdateStringTable (247 B)
// =============================================================================
struct BfRead_28e300
{
    u64 pad0[2];
    s64 nDataBits;  // +0x10
    u32 bitsAvail;  // +0x18
    u32 pad1c;
    u32 pad20;
    s32 nBitsInBuf; // +0x24
    u32* pDataIn;   // +0x28
    u64 pad30;
    u32* pData;     // +0x38
};

struct SVCUpdateStringTable_28e300
{
    u8 pad0[0x20];
    s32 tableId;           // 0x20
    s32 numChangedEntries; // 0x24
    s32 lengthBits;        // 0x28
    u32 pad2c;
    BfRead_28e300 dataIn;  // 0x30
};

struct INetworkStringTable_28e300
{
    struct Vtbl
    {
        void* pad[18];
        void (*ParseUpdate)(INetworkStringTable_28e300*, BfRead_28e300*, s32); // +0x90
    }* vtbl;
};

struct INetworkStringTableContainer_28e300
{
    struct Vtbl
    {
        void* pad[4];
        INetworkStringTable_28e300* (*GetTable)(INetworkStringTableContainer_28e300*, s32); // +0x20
    }* vtbl;
};

struct CClientState_28e300
{
    u8 pad0[0x88];
    s32 signonState; // 0x88
    u8 pad1[0x2a4];
    INetworkStringTableContainer_28e300* stringTableContainer; // 0x330
};

static FORCEINLINE s64 BfGetNumBitsRead_28e300(const BfRead_28e300* br)
{
    if (!br->pData)
        return 0;
    s64 pos = ((s64)(br->bitsAvail & 3) + (br->pDataIn - br->pData) * 4 - 4) * 8 + (32 - br->nBitsInBuf);
    if (pos >= br->nDataBits)
        return br->nDataBits;
    return pos;
}

// Applies a delta update message to a client string table and verifies the exact bit count consumed.
// @decomp va=0x14028e300 symbol=CClientState_ProcessUpdateStringTable status=cleaned name=CClientState__ProcessUpdateStringTable subsys=network
extern "C" DECOMP_NOINLINE bool CClientState_ProcessUpdateStringTable(
    CClientState_28e300* self, SVCUpdateStringTable_28e300* msg)
{
    if (self->signonState < 2)
        return false;

    s64 startBit = BfGetNumBitsRead_28e300(&msg->dataIn);
    if (self->stringTableContainer)
    {
        INetworkStringTable_28e300* table = self->stringTableContainer->vtbl->GetTable(
            self->stringTableContainer, msg->tableId);
        table->vtbl->ParseUpdate(table, &msg->dataIn, msg->numChangedEntries);
    }
    s64 endBit = BfGetNumBitsRead_28e300(&msg->dataIn);
    return ((s32)endBit - (s32)startBit) == msg->lengthBits;
}

// =============================================================================
// 0x14032a9c0: CurlWriteCallback (205 B)
// =============================================================================
struct CurlBuf_32a9c0
{
    u8 pad0[0x20];
    char* data;   // 0x20
    s32 capacity; // 0x28
    s32 length;   // 0x2c
};

struct CurlState_32a9c0
{
    u8 pad0[0x08];
    CurlBuf_32a9c0* buf;
};

struct CurlGlobals_32a9c0
{
    u8 pad0[0x6c];
    s32 err;
};

extern CurlGlobals_32a9c0* g_pCurlGlobals_32a9c0; // 0x141871248
extern "C" {
    char* Curl_Realloc_461330(char* ptr, size_t size); // 0x140461330
    void Error_464c60(const char* fmt, ...);           // 0x140464c60
}

// Appends received HTTP payload bytes into a dynamically grown null-terminated response buffer.
// @decomp va=0x14032a9c0 symbol=CurlWriteCallback status=cleaned name=sub_14032a9c0 subsys=network
extern "C" DECOMP_NOINLINE size_t CurlWriteCallback(
    const void* ptr, size_t size, size_t nmemb, CurlState_32a9c0* state)
{
    size_t realsize = size * nmemb;
    CurlBuf_32a9c0* buf = state->buf;
    s32 err = g_pCurlGlobals_32a9c0->err;
    size_t add = err ? 0 : realsize;
    size_t newCap = (size_t)(s64)buf->capacity + add;
    char* newPtr = Curl_Realloc_461330(buf->data, newCap);
    if (!newPtr || err)
    {
        Error_464c60("CURL: not enough memory (realloc returned NULL) - tried to allocate %zu bytes\n", newCap);
        return 0;
    }
    state->buf->data = newPtr;
    state->buf->capacity = (s32)newCap;
    CurlBuf_32a9c0* b = state->buf;
    std::memcpy(b->data + b->length, ptr, realsize);
    state->buf->length += (s32)realsize;
    state->buf->data[state->buf->length] = (char)err;
    return realsize;
}

// =============================================================================
// 0x14032f300: Store_ParseAuthResponse (244 B)
// =============================================================================
extern char g_storeUri_32f300[0x800]; // 0x1634f379c
extern u8 g_hasOnlineAccess_32f300;   // 0x1634f1696
extern "C" bool Json_GetString_32f220(void* obj, const char* key, char* outBuf, s32 maxLen); // 0x14032f220

// Extracts store URI, auth token, online access flag, and positive expiry from a JSON auth payload.
// @decomp va=0x14032f300 symbol=Store_ParseAuthResponse status=cleaned name=sub_14032f300 subsys=network
extern "C" DECOMP_NOINLINE bool Store_ParseAuthResponse(void* obj, char* outToken, s32* outExpiry)
{
    if (!Json_GetString_32f220(obj, "storeUri", g_storeUri_32f300, 0x800))
        return false;
    if (!Json_GetString_32f220(obj, "token", outToken, 0x400))
        return false;
    char onlineBuf[8];
    if (!Json_GetString_32f220(obj, "hasOnlineAccess", onlineBuf, 8))
        return false;
    g_hasOnlineAccess_32f300 = (std::strcmp(onlineBuf, "0") != 0);
    char expiryBuf[0x40];
    if (!Json_GetString_32f220(obj, "expiry", expiryBuf, 0x40))
        return false;
    s32 expiry = std::atoi(expiryBuf);
    *outExpiry = expiry;
    return expiry > 0;
}

// =============================================================================
// 0x14033e070: NetGroup_SetValue (261 B)
// =============================================================================
struct NetEntryDesc_33e070
{
    u8 pad0[0xc8];
    s32 val;      // 0xc8
    u8 padcc[0x8c];
    s32 hasExtra; // 0x158
    u32 pad15c;
    u16 extraId;  // 0x160
};

struct NetSubList_33e070
{
    s32 startIdx; // 0x00
    u8 pad04[0x64];
    u8* entries;  // 0x68
    u8 pad70[0x10];
    s32 count;    // 0x80
};

struct NetGroup_33e070
{
    u8 pad0[0x08];
    NetEntryDesc_33e070* primary; // 0x08
    NetSubList_33e070* list;      // 0x10
};

struct INetDict_33e070
{
    struct Vtbl
    {
        void* pad0[13];
        void* (*GetItem)(INetDict_33e070*, u16, s32); // +0x68
        void* pad1[24];
        NetSubList_33e070* (*FindSub)(INetDict_33e070*, NetEntryDesc_33e070*, u16); // +0x130
    }* vtbl;
};

extern INetDict_33e070* g_pNetDict_33e070; // 0x14d40b328
extern "C" {
    NetEntryDesc_33e070* NetGroup_GetDesc_33dac0(NetGroup_33e070* g, s32 idx); // 0x14033dac0
    void NetItem_SetVal_33d790(void* item, s32 val);                           // 0x14033d790
}

// Updates a network group's primary value and propagates it to all child descriptors and sub-items.
// @decomp va=0x14033e070 symbol=NetGroup_SetValue status=cleaned name=sub_14033e070 subsys=network
extern "C" DECOMP_NOINLINE void NetGroup_SetValue(NetGroup_33e070* self, s32 val)
{
    self->primary->val = val;
    if (!self->list)
        return;

    for (s32 i = 1; i < self->list->count; ++i)
    {
        NetEntryDesc_33e070* d = NetGroup_GetDesc_33dac0(self, i);
        d->val = val;
        if (d->hasExtra)
        {
            NetSubList_33e070* sub = g_pNetDict_33e070->vtbl->FindSub(g_pNetDict_33e070, d, d->extraId);
            for (s32 j = sub->startIdx; j < sub->count; ++j)
            {
                u16 id = *(u16*)(sub->entries + (s64)j * 0xf0);
                void* item = g_pNetDict_33e070->vtbl->GetItem(g_pNetDict_33e070, id, 0);
                NetItem_SetVal_33d790(item, val);
            }
        }
    }
}

// =============================================================================
// 0x14030aa40: SnapshotPool_Free (385 B)
// =============================================================================
struct NetPoolAlloc_30aa40
{
    void* f00;
    void (*Free)(NetPoolAlloc_30aa40*, void*); // +0x08
};

extern NetPoolAlloc_30aa40 g_poolAlloc_30aa40; // 0x14171c180

struct SnapEntry40_30aa40
{
    u64 f00;
    u64 f08;
    u64 f10;
    u64 f18;
};
static_assert(sizeof(SnapEntry40_30aa40) == 0x20, "SnapEntry40_30aa40");

struct SnapEntryC0_30aa40
{
    u8 data[0x20000];
    void* ptr;
    u8 pad20008[0x38];
    s32 size;
    u8 pad20044[0x3c];
};
static_assert(sizeof(SnapEntryC0_30aa40) == 0x20080, "SnapEntryC0_30aa40");

struct SnapEntry100_30aa40
{
    u8 data[0x10000];
    void* ptr;
    u8 pad10008[0x38];
};
static_assert(sizeof(SnapEntry100_30aa40) == 0x10040, "SnapEntry100_30aa40");

struct SnapshotPool_30aa40
{
    s32 count;                   // 0x00
    s32 pad04;                   // 0x04
    u64 f08;                     // 0x08
    u8 pad10[0x30];
    SnapEntry40_30aa40* arr40;   // 0x40
    u8 pad48[0x38];
    void* ptr80;                 // 0x80
    u8 pad88[0x38];
    SnapEntryC0_30aa40* arrc0;   // 0xc0
    u8 padc8[0x38];
    SnapEntry100_30aa40* arr100; // 0x100
};

// Releases all per-slot snapshot allocations and resets the pool structure to empty.
// @decomp va=0x14030aa40 symbol=SnapshotPool_Free status=cleaned name=SnapshotPool_Free subsys=network
extern "C" DECOMP_NOINLINE void SnapshotPool_Free(SnapshotPool_30aa40* pool)
{
    if (pool->count > 0)
    {
        for (s32 i = 0; i < pool->count; ++i)
        {
            if (pool->arrc0[i].ptr)
                g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arrc0[i].ptr);
            pool->arrc0[i].size = 0;
        }
        for (s32 i = 0; i < pool->count; ++i)
        {
            if (pool->arr100[i].ptr)
                g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr100[i].ptr);
        }
        for (s32 i = 0; i < pool->count; ++i)
        {
            u64 off = (u64)i * sizeof(SnapEntry40_30aa40);
            *(u64*)(off + (u8*)pool->arr40 + 8) = 0;
            *(u64*)(off + (u8*)pool->arr40 + 16) = 0;
            *(u64*)(off + (u8*)pool->arr40 + 24) = 0;
        }
        if (pool->arr40)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr40);
        if (pool->ptr80)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->ptr80);
        if (pool->arrc0)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arrc0);
        if (pool->arr100)
            g_poolAlloc_30aa40.Free(&g_poolAlloc_30aa40, pool->arr100);
    }
    pool->count = 0;
    pool->pad04 = 0;
    pool->f08 = 0;
    pool->arr40 = nullptr;
    pool->ptr80 = nullptr;
    pool->arrc0 = nullptr;
    pool->arr100 = nullptr;
}
