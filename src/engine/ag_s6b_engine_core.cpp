// Source Engine: Engine core utilities (frame stack push helpers, bounded printf
// wrappers, single-character table scans, AVI init, dispatch chain, resource
// registration, and Bink queue submission).
#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>

struct SRWLOCK_EC
{
    void* Ptr;
};

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs); // 0x141296960
    __declspec(dllimport) void LeaveCriticalSection(void* cs); // 0x141296968
    __declspec(dllimport) void InitHelper_12960d8();           // 0x1412960d8
}

// =============================================================================
// 0x1401f2fa0, 0x1401f3030: Stack frame push helpers (2 x 131 B)
// =============================================================================
struct StackFrameFooter
{
    u32 count;             // -0x10
    u32 capacity;          // -0x0c
    union
    {
        u64 dataPtrAndHi;  // -0x08
        struct
        {
            u16 pad[3];
            u16 typeTag;   // -0x02
        };
    };
};
static_assert(sizeof(StackFrameFooter) == 0x10, "StackFrameFooter");

struct FrameAllocState
{
    u8 pad0[0x10];
    void* allocator; // +0x10
    u8 pad18[0x20];
    u8* top;         // +0x38
};

extern "C" void* FrameAlloc_Alloc(void* allocator, u64 bytes); // 0x1401f3200

// Pushes a type-4 array of 16-byte elements onto the frame stack and copies its payload.
// @decomp va=0x1401f2fa0 symbol=FrameStack_Push16 status=cleaned name=sub_1401f2fa0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool FrameStack_Push16(FrameAllocState* state, u32 count)
{
    u64 byteSize = (u64)count << 4;
    u8* top = state->top - byteSize;
    state->top = top;
    StackFrameFooter* ftr = (StackFrameFooter*)(top - 0x10);
    void* allocator = state->allocator;
    ftr->typeTag = 4;
    if (count != 0)
    {
        void* dst = FrameAlloc_Alloc(allocator, byteSize);
        ftr->dataPtrAndHi = (ftr->dataPtrAndHi & 0xffff000000000000ull) | (u64)dst;
        std::memcpy(dst, top, byteSize);
    }
    else
    {
        ftr->dataPtrAndHi &= 0xffff000000000000ull;
    }
    ftr->capacity = count;
    ftr->count = count;
    return true;
}

// Pushes a type-3 array of 32-byte elements onto the frame stack and copies its payload.
// @decomp va=0x1401f3030 symbol=FrameStack_Push32 status=cleaned name=sub_1401f3030 subsys=engine_core
extern "C" DECOMP_NOINLINE bool FrameStack_Push32(FrameAllocState* state, u32 count)
{
    u64 byteSize = (u64)count << 5;
    u8* top = state->top - byteSize;
    state->top = top;
    StackFrameFooter* ftr = (StackFrameFooter*)(top - 0x10);
    void* allocator = state->allocator;
    ftr->typeTag = 3;
    if (count != 0)
    {
        void* dst = FrameAlloc_Alloc(allocator, byteSize);
        ftr->dataPtrAndHi = (ftr->dataPtrAndHi & 0xffff000000000000ull) | (u64)dst;
        std::memcpy(dst, top, byteSize);
    }
    else
    {
        ftr->dataPtrAndHi &= 0xffff000000000000ull;
    }
    ftr->capacity = count;
    ftr->count = count;
    return true;
}

// =============================================================================
// 0x1402700d0, 0x14046d020, 0x140463760: Safe snprintf wrappers
// =============================================================================
extern "C" {
    u64* COM_GetPrintMessageBuffer();                                                                          // 0x1401b5a00
    s32 stdio_vsprintf_A(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);         // 0x1411ac17c
    s32 stdio_vsprintf_B(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);         // 0x1411ac1e0
    s32 stdio_vsnprintf_11abdec(
        u64 opts, char* dst, size_t dstSize, size_t maxCount, const char* fmt, void* locale, va_list ap);      // 0x1411abdec
}

// Formats a string using option table A and clamps negative results to -1.
// @decomp va=0x1402700d0 symbol=V_snprintf_A status=cleaned name=sub_1402700d0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_A(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_A(opts, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// Formats a string using option table B and clamps negative results to -1.
// @decomp va=0x14046d020 symbol=V_snprintf_B status=cleaned name=sub_14046d020 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_B(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_B(opts, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// Formats into a bounded buffer using maxCount and returns -1 on error.
// @decomp va=0x140463760 symbol=V_snprintf_Count status=cleaned name=sub_140463760 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_snprintf_Count(
    char* dst, size_t dstSize, size_t maxCount, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsnprintf_11abdec(opts, dst, dstSize, maxCount, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// =============================================================================
// 0x140200df0, 0x1402010e0: EngineClient table scan helpers (2 x 67 B)
// =============================================================================
struct NamedSlotEntry
{
    char name[2]; // +0x00
    u8 pad2[2];
    s32 value;    // +0x04
};

struct SlotTable
{
    s64 n;
    u64 pad;
    NamedSlotEntry* arr[1];
};

extern SlotTable g_tblA; // 0x167105ba0
extern SlotTable g_tblB; // 0x167105c18

// Finds the next single-character entry in table A starting at index idx.
// @decomp va=0x140200df0 symbol=CEngineClient_vfunc_438 status=cleaned name=CEngineClient::vfunc_438 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_438(void* self, s32 idx)
{
    for (; idx < (s32)g_tblA.n; ++idx)
    {
        NamedSlotEntry* e = g_tblA.arr[idx];
        if (e->name[0] != 0 && e->name[1] == 0)
            return e->value;
    }
    return -1;
}

// Finds the next single-character entry in table B starting at index idx.
// @decomp va=0x1402010e0 symbol=CEngineClient_vfunc_447 status=cleaned name=CEngineClient::vfunc_447 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_447(void* self, s32 idx)
{
    for (; idx < (s32)g_tblB.n; ++idx)
    {
        NamedSlotEntry* e = g_tblB.arr[idx];
        if (e->name[0] != 0 && e->name[1] == 0)
            return e->value;
    }
    return -1;
}

// =============================================================================
// 0x1402abd10: CAvi::Init (49 B)
// =============================================================================
extern void* g_pCVar_2abd10; // 0x14d40b348
extern "C" void ConnectTier_46f2a0(s32 flags, s32 unused); // 0x14046f2a0

// Initializes tier connections and platform AVI subsystem state.
// @decomp va=0x1402abd10 symbol=CAvi_Init status=cleaned name=CAvi::Init subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CAvi_Init(void* self)
{
    ConnectTier_46f2a0(8, 0);
    if (g_pCVar_2abd10)
        ConnectTier_46f2a0(0, 0);
    InitHelper_12960d8();
    return 1;
}

// =============================================================================
// 0x140242870: Dispatch helper chain (117 B)
// =============================================================================
extern "C" {
    bool DispatchSlot_2426d0(void* obj, s32 slot, void (*fn)()); // 0x1402426d0
    void Handler_1f9930(); // 0x1401f9930
    void Handler_242540(); // 0x140242540
    void Handler_2423d0(); // 0x1402423d0
    void Handler_2424f0(); // 0x1402424f0
}

// Attempts four ordered handler dispatches and returns true on the first match.
// @decomp va=0x140242870 symbol=DispatchAnyHandler status=cleaned name=sub_140242870 subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchAnyHandler(void* obj)
{
    if (DispatchSlot_2426d0(obj, 6, Handler_1f9930))
        return true;
    if (DispatchSlot_2426d0(obj, 5, Handler_242540))
        return true;
    if (DispatchSlot_2426d0(obj, 2, Handler_2423d0))
        return true;
    if (DispatchSlot_2426d0(obj, 4, Handler_2424f0))
        return true;
    return false;
}

// =============================================================================
// 0x1404566f0: Acquire mutex, register resource, invoke callback if needed (141 B)
// =============================================================================
struct IResItem_4566f0
{
    struct Vtbl
    {
        void* pad[0x298 / 8];
        void (*OnRegistered)(IResItem_4566f0*); // +0x298
    }* vtbl;
};

struct IResMgr_4566f0
{
    struct Vtbl
    {
        void* pad0[0xa0 / 8];
        bool (*IsDeferred)(IResMgr_4566f0*); // +0xa0
        void* pad1[(0x338 - 0xa8) / 8];
        IResItem_4566f0* (*Register)(IResMgr_4566f0*, void* desc, u8 flag, s32 mode, bool b, void* extra); // +0x338
    }* vtbl;
};

struct ResDesc_4566f0
{
    u8 pad0[0x108];
    void* extra108;         // +0x108
    u8 flag110;             // +0x110
    u8 pad111[7];
    IResItem_4566f0** out;  // +0x118
};

extern u8 g_resCS_4566f0[];              // 0x1641e43c0
extern IResMgr_4566f0* g_pResMgr_4566f0; // 0x14d40b320

// Registers a resource descriptor under lock and notifies the resulting item when non-deferred.
// @decomp va=0x1404566f0 symbol=ResMgr_RegisterItem status=cleaned name=sub_1404566f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ResMgr_RegisterItem(ResDesc_4566f0* desc)
{
    EnterCriticalSection(g_resCS_4566f0);
    IResItem_4566f0* item = g_pResMgr_4566f0->vtbl->Register(
        g_pResMgr_4566f0, desc, desc->flag110, 3, true, desc->extra108);
    *desc->out = item;
    if (!g_pResMgr_4566f0->vtbl->IsDeferred(g_pResMgr_4566f0))
        (*desc->out)->vtbl->OnRegistered(*desc->out);
    LeaveCriticalSection(g_resCS_4566f0);
}

// =============================================================================
// 0x1402b1af0: CBik::vfunc_31 (124 B)
// =============================================================================
struct BikQueueBuf_2b1af0
{
    u8 pad0[0x08];
    u8* base;   // +0x08
    u32 offset; // +0x10
};

struct BikQueueApi_2b1af0
{
    u8 pad0[0x18];
    BikQueueBuf_2b1af0* (*Alloc)(void* execFn, s32 sz, s32 align); // +0x18
    u64 pad20;
    void (*Commit)(s32 sz);                                        // +0x28
};

struct BikQueueCmd_2b1af0
{
    void* handler; // +0x00
    void* slot;    // +0x08
};

extern BikQueueApi_2b1af0 g_bikQueue_2b1af0; // 0x14c1df300
extern "C" {
    void BikCmd_Exec_2a0370();    // 0x1402a0370
    void BikCmd_Handler_2af090(); // 0x1402af090
}

// Enqueues update commands for all ten Bink texture slots.
// @decomp va=0x1402b1af0 symbol=CBik_vfunc_31 status=cleaned name=CBik::vfunc_31 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_vfunc_31(u8* self)
{
    u8* slot = self + 0x88;
    for (s32 i = 0; i < 10; ++i)
    {
        BikQueueBuf_2b1af0* buf = g_bikQueue_2b1af0.Alloc((void*)BikCmd_Exec_2a0370, 0x10, 7);
        BikQueueCmd_2b1af0* cmd = (BikQueueCmd_2b1af0*)(buf->base + buf->offset);
        cmd->handler = (void*)BikCmd_Handler_2af090;
        cmd->slot = slot;
        g_bikQueue_2b1af0.Commit(0x10);
        slot += 0x7b0;
    }
}
