// Source Engine: Engine core destructor, ConVar clamping, allocator pool, audio init, and utility helpers.
#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>

struct EngineClearObj
{
    u8 pad00[0x64];
    s32 field64;  // +0x64
    u32 pad68;
    u32 flags6c;  // +0x6c
    u8 pad70[0x30];
    u8 buf[0x70]; // +0xa0
};

struct EngPoolDrain
{
    u8 pad00[0x28];
    s32 count;      // +0x28
    u32 pad2c;
    void* items[1]; // +0x30
};

struct IMemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t n); // +0x08
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* p);   // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct EngineCvar
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

struct EngineCvarIfVtbl
{
    void* pad00;
    void (__fastcall* SetValue)(void* self, s32 val); // +0x08
};

struct EngineCvarIf
{
    EngineCvarIfVtbl* vtbl;
};

struct AudioIfVtbl
{
    void* pad00;
    u8 (__fastcall* Query)(void* self, s32 one, void* out); // +0x08
};

struct AudioIf
{
    AudioIfVtbl* vtbl;
};

extern u8 g_VoiceVtblBase[];             // 0x14133c2b8
extern u8 g_VoiceVtblDerived[];          // 0x14133c258

extern u8 g_FlagGuard_245130;            // 0x1696a9c70
extern u8* g_FlagCvarA_245130;           // 0x1418450e8
extern u8 g_FlagLock_245130;             // 0x14b37b885
extern u8* g_FlagCvarB_245130;           // 0x14173ef88
extern u8 g_FlagCvarObj_245130[];        // 0x14173ef80
extern EngineCvar* g_pClampTarget;       // 0x14173ba38
extern EngineCvarIf g_ClampTargetIf;     // 0x14173ba30

extern CRITICAL_SECTION g_EngPoolLock;   // 0x1641e4400
extern IMemAlloc* g_pMemAlloc;           // 0x14d40b538

extern u8 g_SListUseLock;                // 0x14d40bad4
extern CRITICAL_SECTION g_SListLock;     // 0x1641e4938
extern SLIST_HEADER g_SListHead;         // 0x1641e48d0
extern volatile LONG g_SListCount;       // 0x1641e4934

extern void* g_pLookupSystem;            // 0x166eedfb8
extern AudioIf* g_pAudioIf;              // 0x14b3836b8
extern EngineCvar* g_pAudioCvar;         // 0x141746298

extern "C" {
    void Engine_ResetObj(void* self);                                     // 0x1402a4930
    void* Mem_FreeSized(void* ptr, u64 size);                             // 0x14117fcf0
    void* Engine_Memset_119ffd0(void* dst, s32 v, u64 size);              // 0x14119ffd0
    IMemAlloc* MemAlloc_Init();                                           // 0x140462930
    void* Engine_FindByName(void* sys, const char* name, s32 zero);       // 0x1404744e0
    void* Engine_ApplyNameAction(void* obj, u8 a, u8 b);                  // 0x140279730
    void Audio_InitSystem();                                              // 0x1402a1ff0
}

// @decomp va=0x1402a4610 symbol=VoiceRecord_DSound_ScalarDtor status=cleaned name=VoiceRecord_DSound::scalar_dtor subsys=engine_core
extern "C" DECOMP_NOINLINE void* VoiceRecord_DSound_ScalarDtor(void* self, u32 flags)
{
    *(void**)self = g_VoiceVtblBase;
    Engine_ResetObj(self);
    *(void**)self = g_VoiceVtblDerived;
    if (flags & 1)
        Mem_FreeSized(self, 0x50);
    return self;
}

// @decomp va=0x140258de0 symbol=Engine_ResetAndSetBias status=cleaned name=sub_140258de0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ResetAndSetBias(EngineClearObj* self, float bias)
{
    Engine_Memset_119ffd0(self->buf, 0, 0x70);
    *(s32*)(self->buf + 0x3c) = self->field64;
    u32 flags = self->flags6c & 0x110;
    *(float*)(self->buf + 0x04) = bias;
    self->buf[0x58] = 1;
    if (flags == 0x110)
        *(float*)(self->buf + 0x04) = bias + 1.0f;
}

// @decomp va=0x140245130 symbol=Engine_ClampCvarIfNeeded status=cleaned name=sub_140245130 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ClampCvarIfNeeded()
{
    if (g_FlagGuard_245130)
        return;
    g_FlagGuard_245130 = 1;
    if (*(s32*)(g_FlagCvarA_245130 + 0x6c) == 0 && !g_FlagLock_245130)
    {
        s32 cur = *(s32*)(g_FlagCvarB_245130 + 0x6c);
        s32 clamped = (cur < 0) ? 0 : (cur > 0 ? 0 : cur);
        if (clamped != cur)
        {
            typedef void (*RevertFn)(void*);
            ((RevertFn)(*(void***)g_FlagCvarObj_245130)[0x08 / 8])(g_FlagCvarObj_245130);
        }
    }
    g_FlagGuard_245130 = 0;
}

// @decomp va=0x1402450c0 symbol=Engine_ClampCvarReentry status=cleaned name=sub_1402450c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ClampCvarReentry()
{
    if (g_FlagGuard_245130)
        return;
    g_FlagGuard_245130 = 1;
    if (*(s32*)(g_FlagCvarA_245130 + 0x6c) == 0 && !g_FlagLock_245130)
    {
        s32 cur = g_pClampTarget->intVal;
        s32 clamped = (cur < -1) ? -1 : ((cur > 2) ? 2 : cur);
        if (clamped != cur)
            g_ClampTargetIf.vtbl->SetValue(&g_ClampTargetIf, clamped);
    }
    g_FlagGuard_245130 = 0;
}

// @decomp va=0x1402916f0 symbol=Engine_AppendBucketsAtomic status=cleaned name=sub_1402916f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_AppendBucketsAtomic(u32 bucket, const u32* src, u32 count, s32* counts, u32* table)
{
    u32 written = 0;
    while (written < count && bucket < 0x100u)
    {
        s32 slot = _InterlockedExchangeAdd((volatile long*)&counts[bucket], (long)(count - written));
        while (written < count && (u32)slot < 0x12cu)
        {
            table[(u64)bucket * 0x12cu + (u32)slot] = src[written];
            ++written;
            ++slot;
        }
        ++bucket;
    }
}

// @decomp va=0x14045e030 symbol=Engine_DrainPoolList status=cleaned name=sub_14045e030 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_DrainPoolList(EngPoolDrain* self)
{
    EnterCriticalSection(&g_EngPoolLock);
    for (s32 i = 0; i < self->count; ++i)
    {
        void* p = self->items[i];
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = MemAlloc_Init();
            g_pMemAlloc = alloc;
        }
        alloc->vtbl->Free(alloc, p);
        self->items[i] = nullptr;
    }
    self->count = 0;
    LeaveCriticalSection(&g_EngPoolLock);
}

// @decomp va=0x140467070 symbol=Engine_AllocAndPushSList status=cleaned name=sub_140467070 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_AllocAndPushSList(void* unused, s32 tag)
{
    (void)unused;
    if (g_SListUseLock)
        EnterCriticalSection(&g_SListLock);
    IMemAlloc* mem = g_pMemAlloc;
    if (!mem)
    {
        mem = MemAlloc_Init();
        g_pMemAlloc = mem;
    }
    void* raw = mem->vtbl->Alloc(mem, 0x37);
    u8* aligned;
    if (raw)
    {
        aligned = (u8*)(((uintptr_t)raw + 0x17) & ~(uintptr_t)0xf);
        ((void**)aligned)[-1] = raw;
        *(s32*)(aligned + 0x10) = tag;
    }
    else
    {
        aligned = 0;
    }
    InterlockedPushEntrySList(&g_SListHead, (PSLIST_ENTRY)aligned);
    _InterlockedIncrement(&g_SListCount);
}

// @decomp va=0x1402797a0 symbol=Engine_FindAndApplyByName status=cleaned name=sub_1402797a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Engine_FindAndApplyByName(const char* name, u8 a, u8 b)
{
    if (name && name[0])
    {
        void* obj = Engine_FindByName(g_pLookupSystem, name, 0);
        if (obj)
            return Engine_ApplyNameAction(obj, a, b);
    }
    return 0;
}

// @decomp va=0x1402a3560 symbol=Audio_EnsureInitAndQuery status=cleaned name=sub_1402a3560 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 Audio_EnsureInitAndQuery(s32 checkOnly)
{
    if (!g_pAudioIf)
    {
        if (g_pAudioCvar->intVal)
        {
            Audio_InitSystem();
            if (g_pAudioIf)
                goto ready;
        }
        return 0;
    }
ready:
    if (!checkOnly)
    {
        u64 out;
        return g_pAudioIf->vtbl->Query(g_pAudioIf, 1, &out);
    }
    return 1;
}
