// Source Engine: Engine core buffer, job ref-node, allocator, AST linking, and voice command utilities.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>
#include <string.h>

// Shared engine allocator interface (0x14d40b538 / 0x140462930).
struct IMemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t n); // +0x08
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* p);   // +0x28
    void* pad30[7];
    void  (__fastcall* Compact)(void* self);         // +0x68
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern "C" IMemAlloc* __fastcall GetMemAlloc(void); // 0x140462930

// =============================================================================
// 0x140215840 AstGroupA_LinkPrev
// =============================================================================
struct AstNodeA
{
    s32 kind;                // +0x00
    u8 pad04[0x1c];
    struct AstGroupA* child; // +0x20
    u8 pad28[0x08];
    u8 flag30;               // +0x30
    u8 pad31[0x07];
    AstNodeA* prev;          // +0x38
};

struct AstGroupA
{
    u8 pad00[0x08];
    AstNodeA** items;        // +0x08
    s32 count;               // +0x10
    u8 pad14[0x4bc];
    u8 visited;              // +0x4d0
};

// @decomp va=0x140215840 symbol=AstGroupA_LinkPrev status=cleaned name=AstGroupA_LinkPrev subsys=engine_core
extern "C" DECOMP_NOINLINE void AstGroupA_LinkPrev(AstGroupA* self)
{
    if (self->visited)
        return;
    self->visited = 1;
    for (s32 i = 0; i < self->count; ++i)
    {
        AstNodeA* node = self->items[i];
        if (node->kind == 5)
        {
            AstNodeA* prev = self->items[i - 1];
            prev->flag30 = 1;
            node->prev = prev;
        }
        else if (node->kind == 10)
        {
            AstGroupA_LinkPrev(node->child);
        }
    }
}

// =============================================================================
// 0x140222240 FmtBuf100_Format
// =============================================================================
struct FmtBuf100
{
    void** vtable;     // +0x00
    u8 pad08_flag;     // +0x08
    char buf[0x100];   // +0x09
    u8 pad109[0x07];
    size_t len;        // +0x110
};

extern "C" void __fastcall V_vsnprintf_Ex(char* buf, size_t maxLen, u8 flag, const char* fmt, va_list ap); // 0x1401fd7e0

// @decomp va=0x140222240 symbol=FmtBuf100_Format status=cleaned name=FmtBuf100_Format subsys=engine_core
extern "C" DECOMP_NOINLINE void FmtBuf100_Format(FmtBuf100* self, const char* fmt, va_list ap)
{
    typedef void (__fastcall* ResetFn)(FmtBuf100*);
    reinterpret_cast<ResetFn>(self->vtable[0])(self);
    V_vsnprintf_Ex(self->buf, 0x100, self->pad08_flag, fmt, ap);
    self->len = strlen(self->buf);
}

// =============================================================================
// 0x14045b310 RefNode_Release / 0x14022d110 RefNode_AdvanceSeq / 0x14022d1a0 RefNode_FlushCurrent
// =============================================================================
struct RefNode
{
    u8 pad00[0x11];
    u8 flags;      // +0x11
    u8 pad12[2];
    u32 refCount;  // +0x14
    u32 parent;    // +0x18
    u8 pad1C[0x24];
}; // size 0x40

extern RefNode g_RefNodes[]; // 0x167ee3e00
extern "C" void __fastcall Ref_Flush(s32 a, s32 b, u32 idx); // 0x14045b960
extern "C" void __fastcall Ref_Unlink(u32 idx, RefNode* node); // 0x14045ae30
extern "C" void __fastcall Ref_FreeSlot(u32 idx); // 0x14045b0d0

// @decomp va=0x14045b310 symbol=RefNode_Release status=cleaned name=RefNode_Release subsys=engine_core
extern "C" DECOMP_NOINLINE void RefNode_Release(u32 idx, RefNode* node)
{
    if (node->refCount <= 1 || _InterlockedExchangeAdd((volatile long*)&node->refCount, -1) - 1 == 0)
    {
        if (node->flags & 0x80)
        {
            node->flags &= 0x7Fu;
            node->refCount = 1;
            Ref_Flush(0, 0, idx & 0xFFFu);
            return;
        }
        u32 parent = node->parent;
        if (parent != 0)
            RefNode_Release(parent, &g_RefNodes[parent & 0xFFFu]);
        Ref_Unlink(idx, node);
        Ref_FreeSlot(idx);
    }
}

extern u32 g_RefNodeIdx;      // 0x1666ed42c
extern u32 g_RefNodeCur;      // 0x1666ed424
extern u32 g_RefNodeSeq;      // 0x1666ed420
extern u32 g_RefNodeGen;      // 0x1666ed41c
extern u32 g_RefNodeState;    // 0x1666ed434
extern "C" void __fastcall RefNode_Notify(u32 idx, s32 a, s64 b); // 0x14045bf20
extern "C" void (__fastcall* g_pfnRefDone)(void* fn); // 0x14c1df308

// @decomp va=0x14022d1a0 symbol=RefNode_FlushCurrent status=cleaned name=RefNode_FlushCurrent subsys=engine_core
extern "C" DECOMP_NOINLINE void RefNode_FlushCurrent(void)
{
    u32 idx = g_RefNodeIdx;
    RefNode_Release(idx, reinterpret_cast<RefNode*>(reinterpret_cast<u8*>(g_RefNodes) + ((u64)(idx & 0xfff) << 6)));
    RefNode_Notify(g_RefNodeIdx, 0, -1);
    g_RefNodeGen++;
    g_RefNodeState = 0;
    g_pfnRefDone(reinterpret_cast<void*>(&RefNode_FlushCurrent));
}

struct IEngineCtx
{
    void** vtable;
};

extern IEngineCtx* g_pEngineCtx; // 0x14d40b378
extern "C" bool __fastcall RefTask_TryLock(void* fn, s32 a, s64 b, s32 c); // 0x14045bac0
extern "C" void __fastcall RefTask_Submit(void* fn, s32 a, s64 b, s32 c, u64 d, u8 e); // 0x14045a1d0
extern "C" void __fastcall RefTask_Callback(void); // 0x14022d0a0

// @decomp va=0x14022d110 symbol=RefNode_AdvanceSeq status=cleaned name=RefNode_AdvanceSeq subsys=engine_core
extern "C" DECOMP_NOINLINE void RefNode_AdvanceSeq(u32 seq)
{
    if (g_RefNodeSeq == seq)
        return;

    if (!RefTask_TryLock(reinterpret_cast<void*>(&RefTask_Callback), 0, -1, 0))
        RefTask_Submit(reinterpret_cast<void*>(&RefTask_Callback), 0, -1, 0, 0, 1);

    typedef void (__fastcall* SyncFn)(IEngineCtx*);
    reinterpret_cast<SyncFn>(g_pEngineCtx->vtable[0x3c0 / 8])(g_pEngineCtx);
    u32 cur = g_RefNodeCur;
    g_RefNodeSeq++;
    RefNode_Release(cur, reinterpret_cast<RefNode*>(reinterpret_cast<u8*>(g_RefNodes) + ((u64)(cur & 0xfff) << 6)));
}

// =============================================================================
// 0x14022f810 Engine_ResetMapAlloc
// =============================================================================
struct ConVarInt_EC
{
    u8 pad00[0x6c];
    s32 intVal; // +0x6c
};

extern ConVarInt_EC* g_pCvarMapA; // 0x141736758
extern ConVarInt_EC* g_pCvarMapB; // 0x1417399f8
extern char g_CurMapName[];       // 0x16073ae15
extern char g_LastMapName[];      // 0x16992cdf0
extern "C" void __fastcall V_CopyMapName(const char* src, char* dst, s32 maxLen); // 0x14047cf50
extern "C" void __fastcall MapName_Commit(const char* name); // 0x14023d010

// @decomp va=0x14022f810 symbol=Engine_ResetMapAlloc status=cleaned name=Engine_ResetMapAlloc subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ResetMapAlloc(void)
{
    if (!g_pCvarMapA->intVal && !g_pCvarMapB->intVal)
    {
        const char* src = g_CurMapName[0] ? g_CurMapName : "nomap";
        V_CopyMapName(src, g_LastMapName, 0x100);
        MapName_Commit(g_LastMapName);
    }

    if (!g_pMemAlloc)
        g_pMemAlloc = GetMemAlloc();
    g_pMemAlloc->vtbl->Compact(g_pMemAlloc);
}

// =============================================================================
// 0x14023d210 ConCmd_VoiceStop
// =============================================================================
struct VoiceOwnerBase
{
    u8 pad00[0x40];
    u8 sub40[8];
    u8 pad48[0x24];
    s32 flag6c;
};

struct VoiceCtx
{
    void** vtable;
    u8 pad08[0x24];
    s32 flag2c;
};

struct IThreadCtxMgr
{
    void** vtable;
};

struct CCommand_Voice
{
    u32 pad00;
    s32 argc;            // +0x04
    u8 pad08[0x408];
    const char* argv[2]; // +0x410
};

extern IThreadCtxMgr* g_pThreadCtxMgr; // 0x14d40b348
extern u8 g_DefaultVoiceOwner[];       // 0x141f0a360
extern u8 g_DefaultVoiceCtx[];         // 0x141f0a3a0
extern u8 g_VoiceCtxCleared;           // 0x1427d7d3f
extern s32 g_VoiceState;               // 0x14180a128
extern u8 g_VoiceFlagA;                // 0x14b3836a4
extern u8 g_VoiceFlagB;                // 0x14b383396
extern "C" void __fastcall Voice_StopA(void); // 0x140230750
extern "C" void __fastcall Voice_StopB(void); // 0x1402a2940
extern "C" s32 __fastcall V_stricmp_EC(const char* a, const char* b); // 0x140466d30

static DECOMP_FORCEINLINE s32 Voice_GetCtxFlag(VoiceCtx* ctx)
{
    VoiceOwnerBase* owner = ctx ? reinterpret_cast<VoiceOwnerBase*>(reinterpret_cast<u8*>(ctx) - 0x40) : nullptr;
    return owner->flag6c;
}

static DECOMP_FORCEINLINE VoiceCtx* AcquireVoiceCtx(void)
{
    IThreadCtxMgr* mgr = g_pThreadCtxMgr;
    u8* owner;
    if (mgr)
    {
        typedef u8* (__fastcall* GetOwnerFn)(IThreadCtxMgr*, const char*);
        owner = reinterpret_cast<GetOwnerFn>(mgr->vtable[0x80 / 8])(mgr, "voice_vox");
        mgr = g_pThreadCtxMgr;
    }
    else
    {
        owner = g_DefaultVoiceOwner;
    }
    u8* ctx = owner ? (owner + 0x40) : nullptr;
    if (!ctx)
        ctx = g_DefaultVoiceCtx;
    if (ctx == g_DefaultVoiceCtx && (mgr || g_VoiceCtxCleared))
        g_VoiceCtxCleared = 0;
    return reinterpret_cast<VoiceCtx*>(ctx);
}

// @decomp va=0x14023d210 symbol=ConCmd_VoiceStop status=cleaned name=ConCmd_VoiceStop subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCmd_VoiceStop(const CCommand_Voice* args)
{
    VoiceCtx* ctx = AcquireVoiceCtx();
    if (Voice_GetCtxFlag(ctx) != 0 || g_VoiceState != 8)
        return;

    if (g_VoiceFlagA && !g_VoiceFlagB)
    {
        Voice_StopA();
        Voice_StopB();
    }
    if (args->argc == 2 && V_stricmp_EC(args->argv[1], "force") == 0)
        return;

    typedef void (__fastcall* ResetFn)(VoiceCtx*, s32);
    reinterpret_cast<ResetFn>(ctx->vtable[1])(ctx, 0);
}

// =============================================================================
// 0x140264710 NetAddr_ParseToSockAddr6
// =============================================================================
struct NetAddrIn
{
    s32 type;     // +0x00
    u8 ip[16];    // +0x04
    u16 port;     // +0x14
    u8 pad16;
    u8 pad17;     // +0x17
};

struct SockAddr6
{
    u16 family;   // +0x00
    u16 port;     // +0x02
    u32 flowinfo; // +0x04
    u8 addr[16];  // +0x08
    u32 scope;    // +0x18
};

extern u8 g_AddrV4Prefix[16]; // 0x1412d6e80
extern "C" bool __fastcall NetAddr_FromString(NetAddrIn* out, const char* str, u8 flag); // 0x140479bf0

// @decomp va=0x140264710 symbol=NetAddr_ParseToSockAddr6 status=cleaned name=NetAddr_ParseToSockAddr6 subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetAddr_ParseToSockAddr6(const char* str, SockAddr6* out)
{
    NetAddrIn addr;
    addr.type = 2;
    memset(addr.ip, 0, sizeof(addr.ip));
    addr.port = 0;
    addr.pad17 = 0;
    bool ok = NetAddr_FromString(&addr, str, 1);
    if (ok)
    {
        u16 port = addr.port;
        memset(out, 0, sizeof(*out));
        out->port = port;
        out->family = 0x17;
        switch (addr.type)
        {
        case 1:
            memcpy(out->addr, g_AddrV4Prefix, 16);
            break;
        case 2:
            memcpy(out->addr, addr.ip, 16);
            break;
        }
    }
    return ok;
}

// =============================================================================
// 0x140268e40 GrowBuf_EnsureAndAppend
// =============================================================================
struct GrowBuf
{
    void* data;      // +0x00
    s64 size;        // +0x08
    s64 cap;         // +0x10
    s64 initCap;     // +0x18
};

extern "C" void __fastcall GrowBuf_Append(GrowBuf* self, const void* src); // 0x1401c78e0

// @decomp va=0x140268e40 symbol=GrowBuf_EnsureAndAppend status=cleaned name=GrowBuf_EnsureAndAppend subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowBuf_EnsureAndAppend(GrowBuf* self, const void* src)
{
    if (self->cap < 0)
    {
        s64 sz = self->size;
        self->cap = self->initCap;
        if (sz)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = GetMemAlloc();
            void* mem = g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, (size_t)sz);
            memcpy(mem, self->data, (size_t)sz);
            self->data = mem;
        }
        else
        {
            self->data = nullptr;
        }
    }
    GrowBuf_Append(self, src);
}

// =============================================================================
// 0x14029f900 DestructMgr_DestroyArray
// =============================================================================
struct DestructMgr
{
    u8 pad00[0x08];
    void (__fastcall* Free)(DestructMgr* self, void* ptr); // +0x08
};

extern "C" void __fastcall Elem_Destroy(void* elem); // 0x140272fc0

// @decomp va=0x14029f900 symbol=DestructMgr_DestroyArray status=cleaned name=DestructMgr_DestroyArray subsys=engine_core
extern "C" DECOMP_NOINLINE void DestructMgr_DestroyArray(DestructMgr* self, u8* arr, size_t count)
{
    if (!arr)
        return;
    for (size_t i = 0; i < count; ++i)
        Elem_Destroy(arr + i * 0x10);
    self->Free(self, arr);
}

// =============================================================================
// 0x140456ac0 CStudioRenderContext_DestroyArray
// =============================================================================
struct ObjVtbl68
{
    u8 pad00[0x68];
    void (__fastcall* Destroy)(void* self); // +0x68
};

struct ObjPtrArray
{
    ObjVtbl68*** items; // +0x00
    s32 count;          // +0x08
};

// @decomp va=0x140456ac0 symbol=CStudioRenderContext_DestroyArray status=cleaned name=CStudioRenderContext__vfunc_11 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_DestroyArray(void* self, ObjPtrArray* arr)
{
    (void)self;
    ObjVtbl68*** items = arr->items;
    if (!items)
        return;
    for (s32 i = 0; i < arr->count; ++i)
    {
        ObjVtbl68** obj = arr->items[i];
        (*obj)->Destroy(obj);
        arr->items[i] = nullptr;
    }
    items = arr->items;
    if (!g_pMemAlloc)
        g_pMemAlloc = GetMemAlloc();
    g_pMemAlloc->vtbl->Free(g_pMemAlloc, items);
    arr->items = nullptr;
}
