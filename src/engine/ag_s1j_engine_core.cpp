// Source Engine: Engine core string append, collision map reset, buffer entry writers, and log channel dispatch.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

struct EngineString
{
    union
    {
        char buf[16];
        char* ptr;
    };
    size_t size;   // +0x10
    size_t res;    // +0x18
};

struct CollisionVtbl
{
    void* pad00[26];
    void (__fastcall* Destroy)(void* self, void* model); // +0xd0
};

struct Collision
{
    CollisionVtbl* vtbl;
};

struct EngineBufSub
{
    u8 pad00[0x18];
    u8* cur;       // +0x18
    u8* end;       // +0x20
};

struct EngineLogMsg
{
    u64 pad00;
    s64 offset;    // +0x08
};

struct ScopedCSLock
{
    CRITICAL_SECTION* cs;
    DECOMP_FORCEINLINE ScopedCSLock(CRITICAL_SECTION* lock) : cs(lock) { EnterCriticalSection(cs); }
    DECOMP_FORCEINLINE ~ScopedCSLock() { LeaveCriticalSection(cs); }
};

extern s32 g_MapReferences_16073AE08;         // 0x16073ae08
extern s32 g_ModelCount_1634F14E8;            // 0x1634f14e8
extern void** g_Models_1634F14F0;             // 0x1634f14f0
extern Collision* g_Collision_14D40B328;      // 0x14d40b328
extern __m128i g_Bounds_1634F14B0[3];         // 0x1634f14b0
extern s32 g_NodeCount_1634F1500;             // 0x1634f1500
extern s32 g_SurfaceCount_1634F1490;          // 0x1634f1490
extern char g_MapName_1634F1430[];            // 0x1634f1430
extern void* g_ModelData_1634F14E0;           // 0x1634f14e0
extern void* g_MapData_1634F1638;             // 0x1634f1638

extern s32 g_LogLevel;                        // 0x141740d64
extern const char g_LogEmptyStr[];            // 0x141324120
extern CRITICAL_SECTION g_LogLock;            // 0x15fa75eb8
extern u8 g_LogRing1[];                       // 0x15fa851a8
extern u8 g_LogRing2[];                       // 0x15fa87840
extern u8 g_LogRing3[];                       // 0x15fa89ed8

extern "C" {
    void* EngineString_Alloc(size_t bytes);                                  // 0x1401e1650
    void  EngineString_Free(void* ptr, size_t bytes);                        // 0x14117fcf0
    __declspec(noreturn) void EngineString_ThrowLengthError();               // 0x1401e1700
    __declspec(noreturn) void EngineString_InvalidParameter();               // 0x1411babf4

    void CM_ClearCollision();                                                // 0x140270210
    void EngineBuf_Grow(EngineBufSub* sub);                                  // 0x1401f33a0
    void Engine_LogAppend(void* ring, const char* msg, s32 zero, s32 neg1);  // 0x14046edf0
}

// @decomp va=0x1401e1410 symbol=EngineString_Append status=cleaned name=sub_1401e1410 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineString* EngineString_Append(EngineString* self, const char* ptr, size_t count)
{
    size_t oldSize = self->size;
    size_t oldRes = self->res;
    if (count <= oldRes - oldSize)
    {
        self->size = oldSize + count;
        char* dst = self->buf;
        if (oldRes >= 16)
            dst = self->ptr;
        memmove(dst + oldSize, ptr, count);
        dst[oldSize + count] = '\0';
        return self;
    }

    static const size_t maxSize = 0x7fffffffffffffffULL;
    if (maxSize - oldSize < count)
        EngineString_ThrowLengthError();

    size_t newSize = oldSize + count;
    size_t masked = newSize | 15;
    size_t newCap;
    if (masked > maxSize)
    {
        newCap = maxSize;
    }
    else
    {
        size_t half = oldRes >> 1;
        if (oldRes > maxSize - half)
            newCap = maxSize;
        else
        {
            size_t grown = oldRes + half;
            newCap = (masked < grown) ? grown : masked;
        }
    }

    char* newPtr = (char*)EngineString_Alloc(newCap + 1);
    self->size = newSize;
    self->res = newCap;
    if (oldRes >= 16)
    {
        char* oldPtr = self->ptr;
        memmove(newPtr, oldPtr, oldSize);
        memmove(newPtr + oldSize, ptr, count);
        newPtr[oldSize + count] = '\0';
        size_t bytes = oldRes + 1;
        if (bytes >= 0x1000)
        {
            const uintptr_t userPtr = (uintptr_t)oldPtr;
            const uintptr_t containerPtr = ((uintptr_t*)userPtr)[-1];
            bytes += 0x27;
            const uintptr_t backShift = userPtr - containerPtr;
            if (backShift < sizeof(void*) || backShift > 0x27)
                EngineString_InvalidParameter();
            oldPtr = (char*)containerPtr;
        }
        EngineString_Free(oldPtr, bytes);
        self->ptr = newPtr;
    }
    else
    {
        memmove(newPtr, self->buf, oldSize);
        memmove(newPtr + oldSize, ptr, count);
        newPtr[oldSize + count] = '\0';
        self->ptr = newPtr;
    }
    return self;
}

// @decomp va=0x140239540 symbol=CM_FreeMap status=cleaned name=CM_FreeMap subsys=engine_core
extern "C" DECOMP_NOINLINE void CM_FreeMap(bool force)
{
    if (!force && g_MapReferences_16073AE08 > 0)
        return;
    for (s32 i = 0; i < g_ModelCount_1634F14E8; ++i)
    {
        void*& model = g_Models_1634F14F0[i];
        if (model)
        {
            g_Collision_14D40B328->vtbl->Destroy(g_Collision_14D40B328, model);
            model = nullptr;
        }
    }
    g_ModelCount_1634F14E8 = 0;
    __m128 zeroPs = _mm_setzero_ps();
    _mm_store_si128(g_Bounds_1634F14B0 + 0, _mm_setzero_si128());
    _mm_store_si128(g_Bounds_1634F14B0 + 1, _mm_castps_si128(zeroPs));
    _mm_store_si128(g_Bounds_1634F14B0 + 2, _mm_setzero_si128());
    g_NodeCount_1634F1500 = 0;
    g_SurfaceCount_1634F1490 = 0;
    g_MapName_1634F1430[0] = '\0';
    g_ModelData_1634F14E0 = nullptr;
    g_MapData_1634F1638 = nullptr;
    CM_ClearCollision();
}

// @decomp va=0x1401f30c0 symbol=EngineBuf_WriteStringRef status=cleaned name=sub_1401f30c0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineBuf_WriteStringRef(u8* self, u64 ptr, u32 len)
{
    EngineBufSub* sub = (EngineBufSub*)(self + 0x20);
    if (sub->cur + 0x10 > sub->end)
        EngineBuf_Grow(sub);
    u8* p = sub->cur;
    sub->cur = p + 0x10;
    memset(p, 0, 0x10);
    *(u16*)(p + 0x0e) = 0x405;
    *(u64*)(p + 8) = (*(u64*)(p + 8) & 0xffff000000000000ULL) | ptr;
    *(u32*)(p + 0) = len;
    return true;
}

// @decomp va=0x1401f31a0 symbol=EngineBuf_WriteTag status=cleaned name=sub_1401f31a0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineBuf_WriteTag(u8* self, u8 tag)
{
    EngineBufSub* sub = (EngineBufSub*)(self + 0x20);
    if (sub->cur + 0x10 > sub->end)
        EngineBuf_Grow(sub);
    u8* p = sub->cur;
    sub->cur = p + 0x10;
    memset(p, 0, 0x10);
    *(u16*)(p + 0x0e) = (u16)(tag + 9);
    return true;
}

static DECOMP_FORCEINLINE void Engine_LogChannelImpl(u8* ring, s32 minLevel, EngineLogMsg* msg)
{
    if (g_LogLevel > minLevel)
    {
        const char* s = msg->offset ? ((const char*)msg + msg->offset + 0x10) : g_LogEmptyStr;
        ScopedCSLock lock(&g_LogLock);
        Engine_LogAppend(ring, s, 0, -1);
    }
}

// @decomp va=0x140212a90 symbol=Engine_LogChannel1 status=cleaned name=sub_140212a90 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel1(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing1, 1, msg);
}

// @decomp va=0x140212b00 symbol=Engine_LogChannel2 status=cleaned name=sub_140212b00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel2(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing2, 2, msg);
}

// @decomp va=0x140212b70 symbol=Engine_LogChannel3 status=cleaned name=sub_140212b70 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_LogChannel3(EngineLogMsg* msg)
{
    Engine_LogChannelImpl(g_LogRing3, 3, msg);
}
