// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <windows.h>
#include <stdarg.h>
#include <stddef.h>

// --- Merged from engine_ops.cpp ---
namespace ag_u0 {
// Engine Core: Parse server/session info payload from bitstream (6,512 B)

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader_SI
{
    u8 pad[8];
    bool overflow;
    u8 reserved[7];
    s64 bitCount;
    s32 byteCount;
    s32 reserved2;
    u32 word;
    s32 available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate)
                overflow = true;
        }
        else if (next > end)
        {
            if (!overflow)
                overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
        }
    }

    FORCEINLINE u32 Read(s32 bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }

    FORCEINLINE u8 ReadByte() { return (u8)Read(8); }
    FORCEINLINE u16 ReadWord() { return (u16)Read(16); }
    FORCEINLINE s16 ReadShort() { return (s16)Read(16); }
    FORCEINLINE u32 ReadLong() { return Read(32); }
    FORCEINLINE float ReadFloat()
    {
        u32 v = Read(32);
        return *(float*)&v;
    }
};

struct ServerInfoPayload_SI
{
    char addr[0x80];        // +0x000
    s32 field80;            // +0x080
    bool version;           // +0x084
    u8 pad85[3];
    u32 field88;            // +0x088
    s32 field8c;            // +0x08c
    u64 field90;            // +0x090
    char str98[0x80];       // +0x098
    char str118[0x40];      // +0x118
    char str158[0x20];      // +0x158
    char str178[0x20];      // +0x178
    char str198[0x20];      // +0x198
    char str1b8[0x20];      // +0x1b8
    u16 field1d8;           // +0x1d8
    u8 pad1da[2];
    u32 field1dc;           // +0x1dc
    s32 field1e0;           // +0x1e0
    s32 field1e4;           // +0x1e4
    s32 field1e8;           // +0x1e8
    s32 field1ec;           // +0x1ec
    s32 field1f0;           // +0x1f0
    s32 field1f4;           // +0x1f4
    s32 field1f8;           // +0x1f8
    s32 field1fc;           // +0x1fc
    s32 field200;           // +0x200
    s32 field204;           // +0x204
    float f208;             // +0x208
    float f20c;             // +0x20c
    float f210;             // +0x210
    float f214;             // +0x214
    u8 pad218[0xb400];
    s32 table[0x80];        // +0xb618 (0x200 bytes -> total 0xb818)
};

struct IClientVtbl_SI
{
    u8 pad00[0x4b8];
    void (__fastcall *OnInfoComplete)(void* self); // +0x4b8
};

struct IClient_SI { IClientVtbl_SI* vtbl; };

extern "C"
{
    extern IClient_SI* g_pClient_14b37c3c0; // 0x14b37c3c0
    extern const char* __fastcall NetAdr_ToString_140479A80(const void* adr, bool onlyBase, bool bThird); // 0x140479a80
    extern void __fastcall BitRead_ReadString_140479FE0(MessageReader_SI* r, char* buf, s32 bufSize, bool bLine, s32* outLen); // 0x140479fe0
    extern u64 __fastcall BitRead_ReadLongLong_14047A230(MessageReader_SI* r); // 0x14047a230
}

// @decomp va=0x140289480 symbol=ParseServerInfo_SI status=cleaned name=sub_140289480 subsys=engine_core
extern "C" DECOMP_NOINLINE void ParseServerInfo_SI(u8* self, const void* netAdr, MessageReader_SI* reader)
{
    ServerInfoPayload_SI* info = (ServerInfoPayload_SI*)(self + 0x18d68);
    memset(info, 0, sizeof(ServerInfoPayload_SI));
    const char* addrStr = NetAdr_ToString_140479A80(netAdr, false, false);
    strncpy(info->addr, addrStr, sizeof(info->addr));
    info->addr[sizeof(info->addr) - 1] = 0;

    u8 ver = reader->ReadByte();
    if (ver > 1)
    {
        info->version = reader->ReadByte() != 0;
        info->field80 = reader->ReadByte();
        info->field88 = reader->ReadLong();
        info->field8c = reader->ReadShort();
        info->field90 = BitRead_ReadLongLong_14047A230(reader);
        BitRead_ReadString_140479FE0(reader, info->str98, sizeof(info->str98), false, nullptr);
        BitRead_ReadString_140479FE0(reader, info->str118, sizeof(info->str118), false, nullptr);
        BitRead_ReadString_140479FE0(reader, info->str158, sizeof(info->str158), false, nullptr);
    }

    info->field1d8 = reader->ReadWord();
    BitRead_ReadString_140479FE0(reader, info->str178, sizeof(info->str178), false, nullptr);

    char tmp[0x10];
    BitRead_ReadString_140479FE0(reader, tmp, sizeof(tmp), false, nullptr);

    info->field1dc = reader->ReadLong();
    BitRead_ReadString_140479FE0(reader, info->str198, sizeof(info->str198), false, nullptr);
    info->field1e4 = reader->ReadByte();
    info->field1e0 = reader->ReadByte();
    BitRead_ReadString_140479FE0(reader, info->str1b8, sizeof(info->str1b8), false, nullptr);

    if (ver > 4)
    {
        info->f208 = reader->ReadFloat();
        info->f20c = reader->ReadFloat();
        info->f210 = reader->ReadFloat();
        info->f214 = reader->ReadFloat();
    }

    if (ver > 2)
    {
        info->field1e8 = reader->ReadByte();
        info->field1ec = reader->ReadByte();
        info->field1f0 = reader->ReadByte();
        info->field1f4 = reader->ReadByte();
        info->field1f8 = reader->ReadShort();
        info->field1fc = reader->ReadShort();
        info->field200 = reader->ReadShort();
        if (ver > 5)
            info->field204 = reader->ReadShort();

        u8 idx = reader->ReadByte();
        while (idx != 0xff && !reader->overflow)
        {
            s32 val = reader->ReadShort();
            if (idx < 0x80)
                info->table[idx] = val;
            idx = reader->ReadByte();
        }
    }

    if (!BitRead_ReadLongLong_14047A230(reader) && info->field80 == 2)
        g_pClient_14b37c3c0->vtbl->OnInfoComplete(g_pClient_14b37c3c0);
}
} // namespace ag_u0

// --- Merged from engine_ops_10.cpp ---
namespace ag_u1 {
// Source Engine: Engine core command line checks, precache clear, studio bone
// lookup, processor affinity query, proxy factory, AVI connect, and handle batch.

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(void* lock);                       // 0x1412969c0
    __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock);                       // 0x1412969b0
    __declspec(dllimport) void* GetCurrentProcess();                                      // 0x1412968e0
    __declspec(dllimport) s32 GetProcessAffinityMask(void* h, u64* procMask, u64* sysMask); // 0x1412964c8
}

struct ArrayFunctor
{
    void (*fn)(void* ctx, void* elem); // +0x00
    void* ctx;                         // +0x08
    u64 stride;                        // +0x10
};

// @decomp va=0x14045ba40 symbol=ArrayFunctor_ForEach status=cleaned name=sub_14045ba40 subsys=engine_core
extern "C" DECOMP_NOINLINE void ArrayFunctor_ForEach(const ArrayFunctor* f, u8* base, u64 count)
{
    for (u64 i = 0; i < count; ++i)
        f->fn(f->ctx, base + i * f->stride);
}

struct PrecacheNode
{
    void** vtbl;
    u64 pad08;
    PrecacheNode* next; // +0x10
};

struct PrecacheSystemObj
{
    u64 pad00;
    PrecacheNode* buckets[4]; // +0x08
};

// @decomp va=0x1402a18c0 symbol=CPrecacheSystem_UncacheAll status=cleaned name=CPrecacheSystem::PrecacheSystem_UncacheAll subsys=engine_core
extern "C" DECOMP_NOINLINE void CPrecacheSystem_UncacheAll(PrecacheSystemObj* self, void* arg)
{
    for (s32 i = 0; i < 4; ++i)
    {
        for (PrecacheNode* n = self->buckets[i]; n; n = n->next)
            ((void (*)(PrecacheNode*, void*, s32))n->vtbl[0])(n, arg, 0);
    }
}

struct ConVarInt_231a60
{
    void** vtbl;
    u8 pad08[0x64];
    s32 val; // +0x6c
};

extern u8 g_Flag_231a60;                 // 0x14180a1f0
extern float g_SrcFloat_231a60;          // 0x14180a140
extern float g_DstFloat_231a60;          // 0x141809db0
extern u8 g_ResetByte_231a60;            // 0x141822d48
extern u8 g_CheckByte_231a60;            // 0x14b37d970
extern ConVarInt_231a60 g_ConVar_231a60; // 0x141741310
extern float g_AltFloat_231a60;          // 0x141822d58
extern float g_OutFloat_231a60;          // 0x141809dd0

// @decomp va=0x140231a60 symbol=Engine_UpdateBlendFloat status=cleaned name=sub_140231a60 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_UpdateBlendFloat()
{
    g_DstFloat_231a60 = g_SrcFloat_231a60;
    g_ResetByte_231a60 = 0;
    if (!g_Flag_231a60 && g_CheckByte_231a60 && !((bool (*)(void*))g_ConVar_231a60.vtbl[0x128 / 8])(&g_ConVar_231a60))
        g_OutFloat_231a60 = g_AltFloat_231a60;
    else
        g_OutFloat_231a60 = 0.0f;
}

extern u8 g_ListFlag_25e1e0;   // 0x14173eae0
extern s32 g_ListCount_25e1e0; // 0x14173eb00
extern void* g_ListMgr_25e1e0; // 0x14173ead0

// @decomp va=0x14025e1e0 symbol=MgrList_SetFlag status=cleaned name=sub_14025e1e0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 MgrList_SetFlag(void* self, u8 val)
{
    (void)self;
    u8 prev = g_ListFlag_25e1e0;
    g_ListFlag_25e1e0 = val;
    for (s32 i = 0; i < g_ListCount_25e1e0; ++i)
    {
        void* item = ((void* (*)(void*, s32))(*(void***)&g_ListMgr_25e1e0)[0x20 / 8])(&g_ListMgr_25e1e0, i);
        ((void (*)(void*, u8))(*(void***)item)[0xb8 / 8])(item, val);
    }
    return prev;
}

struct IdLookupObj
{
    u8 pad00[0x178];
    void** items; // +0x178
    u8 pad180[0x10];
    s32 count;    // +0x190
};

// @decomp va=0x1402633b0 symbol=IdLookup_FindById status=cleaned name=sub_1402633b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* IdLookup_FindById(IdLookupObj* self, s32 targetId)
{
    s32 n = self->count;
    for (s32 i = 0; i < n; ++i)
    {
        void* item = self->items[i];
        if (((s32 (*)(void*))(*(void***)item)[0x40 / 8])(item) == targetId)
            return self->items[i];
    }
    return nullptr;
}

struct FallbackLookupMgr
{
    void** vtbl;
};

extern void* (*g_PrimaryLookup_295850)(void*, void*);   // 0x14b383530
extern void* (*g_SecondaryLookup_295850)(void*, void*); // 0x14b37bd10
extern FallbackLookupMgr g_FallbackMgr_295850;          // 0x141741310

// @decomp va=0x140295850 symbol=SymbolLookup_Chain status=cleaned name=sub_140295850 subsys=engine_core
extern "C" DECOMP_NOINLINE void* SymbolLookup_Chain(void* a, void* b)
{
    void* res = g_PrimaryLookup_295850(a, b);
    if (res)
        return res;
    if (g_SecondaryLookup_295850)
    {
        res = g_SecondaryLookup_295850(a, b);
        if (res)
            return res;
    }
    void* (*fn)(void*, void*) = ((void* (*(*)(void*))(void*, void*))g_FallbackMgr_295850.vtbl[0x98 / 8])(&g_FallbackMgr_295850);
    if (fn)
    {
        void* (*fn2)(void*, void*) = ((void* (*(*)(void*))(void*, void*))g_FallbackMgr_295850.vtbl[0x98 / 8])(&g_FallbackMgr_295850);
        res = fn2(a, b);
        if (res)
            return res;
    }
    return nullptr;
}

struct GlpiEntry
{
    u64 processorMask; // +0x00
    s32 relationship;  // +0x08
    u8 pad0c[0x14];
};
static_assert(sizeof(GlpiEntry) == 0x20, "GlpiEntry");

struct GlpiImplObj
{
    void** vtbl;
    GlpiEntry* entries; // +0x08
    u32 count;          // +0x10
};

// @decomp va=0x140463f20 symbol=GlpiImpl_vfunc4 status=cleaned name=GlpiImpl::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 GlpiImpl_vfunc4(GlpiImplObj* self, s32 targetIdx)
{
    u64 procMask, sysMask;
    GetProcessAffinityMask(GetCurrentProcess(), &procMask, &sysMask);
    u32 n = self->count;
    for (u32 i = 0; i < n; ++i)
    {
        if (self->entries[i].relationship == 0)
        {
            if (targetIdx-- == 0)
                return self->entries[i].processorMask & procMask;
        }
    }
    return 0;
}

struct CmdLineObj
{
    u8 pad00[0x28];
    s32 argc;            // +0x28
    u32 pad2c;
    const char* argv[1]; // +0x30
};
extern u8 g_CmdLineLock; // 0x1481e4400

// @decomp va=0x14045dde0 symbol=CCommandLine_CheckParm status=cleaned name=CCommandLine::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CCommandLine_CheckParm(CmdLineObj* self, const char* psz, const char** ppszValue)
{
    AcquireSRWLockExclusive(&g_CmdLineLock);
    const char* res = nullptr;
    if (ppszValue)
        *ppszValue = nullptr;
    s32 i = ((s32 (*)(CmdLineObj*, const char*))(*(void***)self)[0x58 / 8])(self, psz);
    if (i != 0)
    {
        if (ppszValue)
        {
            if (i + 1 >= self->argc)
                *ppszValue = nullptr;
            else
                *ppszValue = self->argv[i + 1];
        }
        res = self->argv[i];
    }
    ReleaseSRWLockExclusive(&g_CmdLineLock);
    return res;
}

struct StudioSubA
{
    u16 mdlIdx;
    u8 pad02[0xee];
};
static_assert(sizeof(StudioSubA) == 0xf0, "StudioSubA");

struct StudioSubPair { s32 mdlSlot; s32 boneIdx; };

struct StudioExtra
{
    u8 pad00[0x68];
    StudioSubA* arr;      // +0x68
    u8 pad70[0x38];
    StudioSubPair* pairs; // +0xa8
};

struct StudioLookupObj
{
    u64 pad00;
    u8* baseHdr;        // +0x08
    StudioExtra* extra; // +0x10
};

extern void* g_StudioModelMgr; // 0x14f40b328

// @decomp va=0x1401cb1a0 symbol=Studio_GetBoneDesc status=cleaned name=sub_1401cb1a0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8* Studio_GetBoneDesc(StudioLookupObj* self, s32 idx)
{
    StudioExtra* ex = self->extra;
    if (!ex)
        return self->baseHdr + *(s32*)(self->baseHdr + 0x128) + (s64)idx * 20;
    u16 mdlIdx = ex->arr[ex->pairs[idx].mdlSlot].mdlIdx;
    void* mgr = g_StudioModelMgr;
    u8* hdr = ((u8* (*)(void*, u32, s32))(*(void***)mgr)[0x68 / 8])(mgr, mdlIdx, 0);
    s32 bone = self->extra->pairs[idx].boneIdx;
    return hdr + *(s32*)(hdr + 0x128) + (s64)bone * 20;
}

extern void* g_ProxyFactoryCtx; // 0x14b37c3c0
extern u8 g_ProxyFactoryFlag;   // 0x162c61208

// @decomp va=0x14024a070 symbol=CMaterialProxyFactory_vfunc0 status=cleaned name=CMaterialProxyFactory::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMaterialProxyFactory_vfunc0(void* self)
{
    (void)self;
    void* ctx = g_ProxyFactoryCtx;
    void* res = ((void* (*)(void*))(*(void***)ctx)[0x278 / 8])(ctx);
    if (!res && !g_ProxyFactoryFlag)
        return nullptr;
    return res;
}

extern u8 g_ClientBitsLock; // 0x160697b30
extern u32 g_ClientBits[];  // 0x14182e610

// @decomp va=0x140202700 symbol=CEngineClient_vfunc30 status=cleaned name=CEngineClient::vfunc_30 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc30(void* self, s32 idx)
{
    (void)self;
    AcquireSRWLockExclusive(&g_ClientBitsLock);
    bool res = (g_ClientBits[(s64)idx >> 5] & (1u << (idx & 31))) != 0;
    ReleaseSRWLockExclusive(&g_ClientBitsLock);
    return res;
}

extern void* g_AviCtxA;     // 0x14d40b300
extern u8 g_AviDefault;     // 0x141f0ec60
extern s32 g_AviRefCount;   // 0x14d40b2d4
extern void* g_AviSysCheck; // 0x14d40b390
extern void* g_AviRegMgr;   // 0x14d40b378
extern u64 g_AviRegKey;     // 0x14c1df2f0

// @decomp va=0x1402abc60 symbol=CAvi_Connect status=cleaned name=CAvi::Connect subsys=engine_core
extern "C" DECOMP_NOINLINE bool CAvi_Connect(void* self)
{
    (void)self;
    if (!g_AviCtxA)
        g_AviCtxA = &g_AviDefault;
    ++g_AviRefCount;
    if (g_AviSysCheck && g_AviRegMgr)
    {
        g_AviRegKey = 4;
        ((void (*)(void*, void*))(*(void***)g_AviRegMgr)[0xa8 / 8])(g_AviRegMgr, &g_AviRegKey);
        return true;
    }
    return false;
}

extern void* g_ModelCache_2207c0; // 0x14173b210
extern u8 g_DefModelTag_2207c0;   // 0x141324208

struct ModelBind2207c0
{
    u8 flags;     // +0x00
    u8 pad01[0x13];
    u32 val14;    // +0x14
    void* target; // +0x18
    u8 pad20;
    u8 flag21;    // +0x21
    u16 word22;   // +0x22
    u32 val24;    // +0x24
    void* tag28;  // +0x28
};

struct ModelDesc2207c0
{
    u8 pad00[0x110];
    s32 type; // +0x110
};

struct StudioHdr2207c0
{
    u8 pad00[0x154];
    u32 val154; // +0x154
    u8 pad158[0x28];
    u8 flag180; // +0x180
};

// @decomp va=0x1402207c0 symbol=ModelBind_Refresh status=cleaned name=sub_1402207c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelBind_Refresh(ModelBind2207c0* self)
{
    ModelDesc2207c0* mod = ((ModelDesc2207c0* (*)(void*))(*(void***)self->target)[0x70 / 8])(self->target);
    if (!mod || mod->type != 3)
        return;
    StudioHdr2207c0* hdr = ((StudioHdr2207c0* (*)(void*, ModelDesc2207c0*))(*(void***)&g_ModelCache_2207c0)[0x30 / 8])(&g_ModelCache_2207c0, mod);
    if (!hdr)
        return;
    self->flags = (self->flags & 4u) | 8u;
    self->val24 = hdr->val154;
    self->tag28 = &g_DefModelTag_2207c0;
    self->word22 = 0;
    self->flag21 = hdr->flag180;
    self->val14 = 0;
}

struct HandleEntry24
{
    u64 pad00;
    u64 pad08;
    void* ptr; // +0x10
};
static_assert(sizeof(HandleEntry24) == 0x18, "HandleEntry24");

extern u8 g_HandleArrLock_1e3c60;         // 0x14172e0c8
extern HandleEntry24* g_HandleArr_1e3c60; // 0x14172e0a0

// @decomp va=0x1401e3c60 symbol=HandleArr_ResolveBatch status=cleaned name=sub_1401e3c60 subsys=engine_core
extern "C" DECOMP_NOINLINE void HandleArr_ResolveBatch(void** out, const u16* indices, s32 count)
{
    AcquireSRWLockExclusive(&g_HandleArrLock_1e3c60);
    for (s32 i = 0; i < count; ++i)
        out[i] = g_HandleArr_1e3c60[indices[i]].ptr;
    ReleaseSRWLockExclusive(&g_HandleArrLock_1e3c60);
}
} // namespace ag_u1

// --- Merged from engine_ops_11.cpp ---
namespace ag_u2 {
// Source Engine: Engine core dispatch thunks, client/model accessors,
// key-binding lookups, static prop lookup, and job group initialization.

extern "C" {
    void OriginShowBrowserUI(s32 mode, void* param, s32 a, s32 b);                    // 0x1410a3d00
    void EngineThunk_Pre(void* self, void* d, void* e, void* f);                      // 0x140217800
    void* Model_PreLoad(void* self);                                                  // 0x140252f10
    void* EngineCmd_GetStr(void* arg);                                                // 0x140210750
    void* EngineCmd_Strncpy(char* dst, const char* src, s64 maxLen);                  // 0x1411bd6d0
    bool Key_CodeForBinding(const char* name, s32* outCode, void* a, s32 b, s32 c, s32 d); // 0x140241900
    u32 JT_AllocateJob();                                                             // 0x14045cdf0
}

extern u8 g_OriginUiParam;               // 0x1634f379c
extern void* g_EngineSoundObj;           // 0x141741310
extern float g_EngineAudioMinDist;       // 0x141730aa8
extern float g_EngineAudioMaxDist;       // 0x141730aac
extern void* g_EngineUiMgr;              // 0x14b3833a0
extern void* g_ModelSys_253350;          // 0x14d40b328
extern const char g_EngineClientStrBuf[];// 0x14b37b8a0
extern void* g_InputSys_2042d0;          // 0x14d40b380
extern u8 g_ClientMgr_204270[];          // 0x14180a080
extern void* g_StaticPropMdl_2913c0;     // 0x14d40b328
extern u8* g_StaticPropTbl_2913c0;       // 0x141744e80
extern u8 g_JobSlots_45b3b0[];           // 0x167ee3e00

struct ClientSlot620
{
    u8 data[0x620];
};

extern ClientSlot620 g_ClientSlots_1ffbf0[32]; // 0x163597680
extern u8 g_ClientDirty_1ffbf0[32];            // 0x163597660

struct EngineThunkTarget
{
    u8 pad00[0x20];
    u8 sub20[0x18]; // +0x20
    void** obj;     // +0x38
    u8 pad40[0x10];
    void* arg1;     // +0x50
    void* arg2;     // +0x58
    void* pre1;     // +0x60
    void* pre2;     // +0x68
};

struct ModelLoaderObj
{
    u8 pad00[0x68];
    u8* entries; // +0x68
};

struct EnginePairKey
{
    s64 a;
    u64 b;
};

// @decomp va=0x140217970 symbol=EngineThunk_Dispatch9 status=cleaned name=sub_140217970 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineThunk_Dispatch9(EngineThunkTarget* self)
{
    ((void (*)(EngineThunkTarget*, void*, void*))self->obj[0x48 / 8])(self, self->arg1, self->arg2);
}

// @decomp va=0x140217980 symbol=EngineThunk_PreAndDispatch9 status=cleaned name=sub_140217980 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineThunk_PreAndDispatch9(EngineThunkTarget* self)
{
    EngineThunk_Pre(self, self->pre1, self->pre2, self->sub20);
    ((void (*)(EngineThunkTarget*, void*, void*))self->obj[0x48 / 8])(self, self->arg1, self->arg2);
}

// @decomp va=0x1401f8fb0 symbol=Engine_FloatSignBit status=cleaned name=sub_1401f8fb0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_FloatSignBit(float v)
{
    __m128 vx = _mm_set_ss(v);
    __m128 zero = _mm_setzero_ps();
    return _mm_movemask_ps(_mm_cmplt_ss(vx, zero));
}

// @decomp va=0x1401ffec0 symbol=CEngineClient_ShowBrowser status=cleaned name=CEngineClient::vfunc_367 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ShowBrowser()
{
    OriginShowBrowserUI(8, &g_OriginUiParam, 0, 0);
}

// @decomp va=0x140255e10 symbol=CModelLoader_MarkEntry status=cleaned name=CModelLoader::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelLoader_MarkEntry(ModelLoaderObj* self, u16 idx)
{
    u8* entry = self->entries + (u64)idx * 0x160;
    *(u16*)(entry + 0x152) |= 1;
}

// @decomp va=0x1401f8f60 symbol=Engine_PackFloat4 status=cleaned name=sub_1401f8f60 subsys=engine_core
extern "C" DECOMP_NOINLINE float* Engine_PackFloat4(float* out, float x, float y, float z, float w)
{
    __m128 v = _mm_set_ps(w, z, y, x);
    _mm_storeu_ps(out, v);
    return out;
}

// @decomp va=0x140205920 symbol=CEngineClient_SoundStopAll status=cleaned name=CEngineClient::vfunc_310 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_SoundStopAll()
{
    ((void (*)(void*, s32, s32))(*(void***)&g_EngineSoundObj)[0x58 / 8])(&g_EngineSoundObj, -1, 0);
}

// @decomp va=0x1402047d0 symbol=CEngineClient_ResetAudioDist status=cleaned name=CEngineClient::vfunc_217 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ResetAudioDist()
{
    g_EngineAudioMinDist = 24000.0f;
    g_EngineAudioMaxDist = 0.0f;
}

// @decomp va=0x140288ed0 symbol=Engine_NotifyUiMgr status=cleaned name=sub_140288ed0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_NotifyUiMgr()
{
    u8* mgr = (u8*)g_EngineUiMgr;
    if (!mgr)
        return;
    void* panel = *(void**)(mgr + 0x3b8);
    if (!panel)
        return;
    ((void (*)(void*))(*(void***)panel)[0x7b0 / 8])(panel);
}

// @decomp va=0x14027b420 symbol=EnginePairKey_Less status=cleaned name=sub_14027b420 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EnginePairKey_Less(const EnginePairKey* lhs, const EnginePairKey* rhs)
{
    if (!lhs->b || !rhs->b)
        return lhs->a < rhs->a;
    if (lhs->a == rhs->a)
        return lhs->b < rhs->b;
    return lhs->a < rhs->a;
}

// @decomp va=0x140253350 symbol=Model_ReloadIfNeeded status=cleaned name=sub_140253350 subsys=engine_core
extern "C" DECOMP_NOINLINE void Model_ReloadIfNeeded(u8* self)
{
    if (self[0x108] & 2)
    {
        void* sys = g_ModelSys_253350;
        ((void (*)(void*, u16))(*(void***)sys)[0x140 / 8])(sys, *(u16*)(self + 0x140));
    }
    if (*(u16*)(self + 0x140) != 0xffff)
        Model_PreLoad(self);
}

// @decomp va=0x140201bc0 symbol=CEngineClient_GetCommandStr status=cleaned name=CEngineClient::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetCommandStr(void* self, void* arg, char* dst, s32 maxLen)
{
    (void)self;
    void* ret = EngineCmd_GetStr(arg);
    s64 len = maxLen;
    EngineCmd_Strncpy(dst, g_EngineClientStrBuf, len);
    if (len > 0)
        dst[len - 1] = 0;
    return ret;
}

// @decomp va=0x1402042d0 symbol=CEngineClient_GetKeyBindingName status=cleaned name=CEngineClient::vfunc_191 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetKeyBindingName(void* self, const char* bind, void** outName, void* a)
{
    (void)self;
    if (!bind)
        return false;
    s32 code;
    if (!Key_CodeForBinding(bind, &code, a, -1, 0, -1))
        return false;
    void* inputSys = g_InputSys_2042d0;
    *outName = ((void* (*)(void*, s32))(*(void***)inputSys)[0xc8 / 8])(inputSys, code);
    return true;
}

// @decomp va=0x140205480 symbol=CEngineClient_GetKeyBindingNameEx status=cleaned name=CEngineClient::vfunc_294 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetKeyBindingNameEx(void* self, const char* bind, void** outName, void* a, s32 b, s32 c, s32 d)
{
    (void)self;
    if (!bind)
        return false;
    s32 code;
    if (!Key_CodeForBinding(bind, &code, a, b, c, d))
        return false;
    void* inputSys = g_InputSys_2042d0;
    *outName = ((void* (*)(void*, s32))(*(void***)inputSys)[0xc8 / 8])(inputSys, code);
    return true;
}

// @decomp va=0x140204270 symbol=CEngineClient_vfunc61 status=cleaned name=CEngineClient::vfunc_61 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc61(void* self, bool flag)
{
    (void)self;
    void* mgr = g_ClientMgr_204270;
    s32 slot = ((s32 (*)(void*))(*(void***)mgr)[0x28 / 8])(mgr);
    g_ClientMgr_204270[(s64)slot * 0x34a28 + 0x18d70] = flag;
}

// @decomp va=0x1401ffbf0 symbol=CEngineClient_vfunc355 status=cleaned name=CEngineClient::vfunc_355 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc355(void* self, u8* slot)
{
    (void)self;
    if (!slot)
        return;
    *(u64*)(slot + 0x00) = 0;
    *(u64*)(slot + 0x08) = 0;
    *(u64*)(slot + 0x14) = 0;
    *(u32*)(slot + 0x1c) = 0;
    slot[0x120] = 0;
    slot[0x220] = 0;
    slot[0x20] = 0;
    slot[0x10] = 0;
    for (s32 i = 0; i < 32; ++i)
    {
        if ((u8*)&g_ClientSlots_1ffbf0[i] == slot)
        {
            g_ClientDirty_1ffbf0[i] = 0;
            return;
        }
    }
}

// @decomp va=0x1402913c0 symbol=CStaticPropMgr_vfunc0 status=cleaned name=CStaticPropMgr::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CStaticPropMgr_vfunc0(void* self, u32 idx)
{
    (void)self;
    void* mdl = g_StaticPropMdl_2913c0;
    u8* hdr = ((u8* (*)(void*, u16, s32))(*(void***)mdl)[0x68 / 8])(
        mdl, *(u16*)(g_StaticPropTbl_2913c0 + ((u64)idx << 5)), 0);
    s32 off = *(s32*)(hdr + 0x0c);
    return off ? (hdr + off) : nullptr;
}

// @decomp va=0x14045b3b0 symbol=JT_BeginJobGroup status=cleaned name=JT_BeginJobGroup subsys=engine_core
extern "C" DECOMP_NOINLINE u32 JT_BeginJobGroup(u32 parent)
{
    u32 id = JT_AllocateJob();
    u8* slot = g_JobSlots_45b3b0 + ((u64)id << 6);
    if (parent)
    {
        u8* p = g_JobSlots_45b3b0 + ((u64)(parent & 0xfff) << 6);
        _InterlockedExchangeAdd((volatile long*)(p + 0x14), 1);
    }
    *(u32*)(slot + 0x14) = 1;
    *(u64*)(slot + 0x00) = 0;
    *(u64*)(slot + 0x08) = 0;
    *(u32*)(slot + 0x10) = 0;
    *(u32*)(slot + 0x1c) = 0;
    *(u64*)(slot + 0x28) = 0;
    u32 hi = (u32)(*(u64*)(slot + 0x20) >> 32) & 0xfffff000u;
    *(u32*)(slot + 0x18) = parent;
    return hi | id | 0x3000u;
}
} // namespace ag_u2

// --- Merged from engine_ops_12.cpp ---
namespace ag_u3 {
// Source Engine: Engine core destructor, ConVar clamping, allocator pool, audio init, and utility helpers.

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
} // namespace ag_u3

// --- Merged from engine_ops_13.cpp ---
namespace ag_u4 {
// Source Engine: Engine core buffer, job ref-node, allocator, AST linking, and voice command utilities.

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
} // namespace ag_u4

// --- Merged from engine_ops_14.cpp ---
namespace ag_u5 {
// Source Engine: Engine core job context, client queries, bik playback control, string table updates, and interface registry.

// =============================================================================
// 0x14045d320 Job_GetOptionalCtx
// =============================================================================
extern u8 g_bJobCtxEnabled;
extern u8 g_JobCtxObj[];

// @decomp va=0x14045d320 symbol=Job_GetOptionalCtx status=cleaned name=sub_14045d320 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Job_GetOptionalCtx(void)
{
    if (g_bJobCtxEnabled)
        return g_JobCtxObj;
    return nullptr;
}

// =============================================================================
// 0x1402043a0 CEngineClient::vfunc_194
// =============================================================================
extern u8 g_bPendingBlocked;
extern u8 g_bHasPendingValue;
extern s32 g_PendingValue;

// @decomp va=0x1402043a0 symbol=CEngineClient_vfunc_194 status=cleaned name=CEngineClient::vfunc_194 subsys=engine_core
extern "C" DECOMP_NOINLINE bool __fastcall CEngineClient_vfunc_194(void* self, s32* outVal)
{
    (void)self;
    if (g_bPendingBlocked)
        return false;
    if (!g_bHasPendingValue)
        return false;
    *outVal = g_PendingValue;
    g_PendingValue = -1;
    g_bHasPendingValue = 0;
    return true;
}

// =============================================================================
// 0x1402b29b0 / 0x1402b2a30 CBik::vfunc_71 / vfunc_72
// =============================================================================
struct BikStreamState2
{
    u8 pad00[0x154];
    s32 active; // +0x154
};

struct BikItem2
{
    u8 pad00[0x30];
    BikStreamState2* state; // +0x30
};

struct BikSlotHdr
{
    u8 pad00[0x0a];
    u16 next; // +0x0a
};

struct BikMgr2
{
    u8 pad00[0x08];
    BikItem2** items; // +0x08 (stride 0x10)
    u8 pad10[0x10];
    u16 head;         // +0x20
};

extern "C" __declspec(dllimport) void __stdcall Bik_SetPaused(BikStreamState2* state, s32 paused);

// @decomp va=0x1402b29b0 symbol=CBik_vfunc_71 status=cleaned name=CBik::vfunc_71 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CBik_vfunc_71(BikMgr2* self)
{
    for (u16 idx = self->head; idx != 0xffff; idx = reinterpret_cast<BikSlotHdr*>(reinterpret_cast<u8*>(self->items) + (size_t)idx * 16)->next)
    {
        BikItem2* item = self->items[(size_t)idx * 2];
        if (item && item->state)
            Bik_SetPaused(item->state, 1);
    }
}

// @decomp va=0x1402b2a30 symbol=CBik_vfunc_72 status=cleaned name=CBik::vfunc_72 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CBik_vfunc_72(BikMgr2* self)
{
    for (u16 idx = self->head; idx != 0xffff; idx = reinterpret_cast<BikSlotHdr*>(reinterpret_cast<u8*>(self->items) + (size_t)idx * 16)->next)
    {
        BikItem2* item = self->items[(size_t)idx * 2];
        if (item && item->state)
            Bik_SetPaused(item->state, 0);
    }
}

// =============================================================================
// 0x14025d150 CNetworkStringTable::vfunc_14
// =============================================================================
struct StringTableInnerVtbl25d
{
    u8 pad00[0x48];
    void* (__fastcall* FindEntry)(void* self, s32 idx); // +0x48
};

struct StringTableInner25d
{
    StringTableInnerVtbl25d* vtbl;
};

struct NetworkStringTable25d
{
    u8 pad00[0x20];
    s32 entryBits;             // +0x20
    u8 pad24[0x24];
    StringTableInner25d* itemsA; // +0x48
    StringTableInner25d* itemsB; // +0x50
};

extern "C" bool __fastcall StringEntry_SetUserData25d(void* entry, s32 bits, s32 len, const void* data); // 0x14025ee70
extern "C" void __fastcall NetworkStringTable_OnChanged25d(NetworkStringTable25d* self, s32 idx, void* entry); // 0x14025d1e0

// @decomp va=0x14025d150 symbol=CNetworkStringTable_vfunc_14 status=cleaned name=CNetworkStringTable::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CNetworkStringTable_vfunc_14(
    NetworkStringTable25d* self, s32 idx, s32 len, const void* data)
{
    StringTableInner25d* items = self->itemsA;
    s32 origIdx = idx;
    if (self->itemsB && idx < -1)
    {
        items = self->itemsB;
        idx = -idx;
    }
    void* entry = items->vtbl->FindEntry(items, idx);
    if (StringEntry_SetUserData25d(entry, self->entryBits, len, data))
        NetworkStringTable_OnChanged25d(self, origIdx, entry);
}

// =============================================================================
// 0x140472710 CreateInterfaceInternal
// =============================================================================
struct InterfaceReg472
{
    void* (__fastcall* createFn)(void);
    const char* name;
    InterfaceReg472* next;
};

extern InterfaceReg472* g_pInterfaceRegs472;

// @decomp va=0x140472710 symbol=CreateInterfaceInternal status=cleaned name=CreateInterfaceInternal subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CreateInterfaceInternal(const char* name, s32* pReturnCode)
{
    for (InterfaceReg472* p = g_pInterfaceRegs472; p; p = p->next)
    {
        if (strcmp(p->name, name) == 0)
        {
            if (pReturnCode)
                *pReturnCode = 0;
            void* iface = p->createFn();
            if (iface)
                return iface;
        }
    }
    if (pReturnCode)
        *pReturnCode = 1;
    return nullptr;
}
} // namespace ag_u5

// --- Merged from engine_ops_15.cpp ---
namespace ag_u6 {
// Engine memory-allocated string duplication helper.

struct IMemAlloc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
    IMemAlloc* __cdecl CreateGlobalMemAlloc(); // 0x140462930
}

static __forceinline IMemAlloc* EnsureMemAlloc() {
    IMemAlloc* p = g_pMemAlloc;
    if (!p) {
        p = CreateGlobalMemAlloc();
        g_pMemAlloc = p;
    }
    return p;
}

extern "C" {

// @decomp va=0x1404614d0 size=123 status=cleaned symbol=sub_1404614d0
char* __fastcall sub_1404614d0(const char* src) {
    size_t len = strlen(src) + 1;
    char* dst = static_cast<char*>(EnsureMemAlloc()->Alloc(len));
    if (dst)
        memcpy(dst, src, len);
    return dst;
}

} // extern "C"
} // namespace ag_u6

// --- Merged from engine_ops_16.cpp ---
namespace ag_u7 {
// Engine slot pool free-list helper.
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef long long s64;

extern "C" {
    extern u8 __ImageBase[];
    extern u16 g_freeCount_14b37c970; // 0x14b37c970

// @decomp va=0x1402428f0 size=120 status=cleaned symbol=sub_1402428f0
void __fastcall sub_1402428f0(s32 idx) {
    u16 cur = *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f00);
    if (cur != 0x135) {
        u16 last = g_freeCount_14b37c970 - 1;
        g_freeCount_14b37c970 = last;
        s32 swapIdx = *reinterpret_cast<s32*>(__ImageBase + last * 4 + 0x0b37ca70);
        *reinterpret_cast<s32*>(__ImageBase + cur * 4 + 0x0b37ca70) = swapIdx;
        *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(swapIdx) * 0x28 + 0x20676f00) = cur;
        *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f00) = 0x135;
        *reinterpret_cast<u8*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f03) = 0;
    }
}

} // extern "C"
} // namespace ag_u7

// --- Merged from engine_ops_17.cpp ---
namespace ag_u8 {
// Engine network host classification helper.

#pragma pack(push, 4)
struct NetAddr16 {
    unsigned int m_type;
    unsigned char m_ip[16];
};
#pragma pack(pop)

extern "C" {
    extern unsigned char g_localA[16]; // 0x14171c1b0
    extern unsigned char g_localB[16]; // 0x14d40e7d8

// @decomp va=0x140479bb0 size=63 status=cleaned symbol=NET_IsLocalHost
bool __fastcall NET_IsLocalHost(const NetAddr16* addr) {
    return addr->m_type == 1 ||
           memcmp(g_localA, addr->m_ip, 16) == 0 ||
           memcmp(g_localB, addr->m_ip, 16) == 0;
}

} // extern "C"
} // namespace ag_u8

// --- Merged from engine_ops_18.cpp ---
namespace ag_u9 {
// Engine core dictionary lookup and synchronized pair update helpers.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

struct DictEntry {
    void* value;     // 0x00
    const char* key; // 0x08
};

struct DictBucket {
    DictEntry* entry; // 0x00
    u16 pad08;        // 0x08
    u16 next;         // 0x0a
    u8 pad0c[4];      // 0x0c
};
static_assert(sizeof(DictBucket) == 16, "DictBucket size");

struct DictTable {
    u8 pad00[0x38];
    DictBucket* m_buckets; // 0x38
    u8 pad40[0x10];
    u16 m_head;            // 0x50
};

struct Pair128 {
    u64 m_a;
    u64 m_b;
};

extern "C" {
    extern volatile Pair128 g_pair_1641e4970;                      // 0x1641e4970
    extern u8 g_cs_1641e49a0[];                                    // 0x1641e49a0
    extern void (__fastcall* EnterCriticalSection_imp)(void* cs);  // 0x1412969c0
    extern void (__fastcall* LeaveCriticalSection_imp)(void* cs);  // 0x1412969b0
}

extern "C" {

// @decomp va=0x140469670 size=109 status=cleaned symbol=sub_140469670
void __fastcall sub_140469670(void* unused, u64 newA, Pair128* expected) {
    u64 nextB = expected->m_b + 1;
    EnterCriticalSection_imp(g_cs_1641e49a0);
    if (g_pair_1641e4970.m_a == expected->m_a && g_pair_1641e4970.m_b == expected->m_b) {
        g_pair_1641e4970.m_a = newA;
        g_pair_1641e4970.m_b = nextB;
    }
    LeaveCriticalSection_imp(g_cs_1641e49a0);
}

// @decomp va=0x1402b1020 size=128 status=cleaned symbol=sub_1402b1020
u16 __fastcall sub_1402b1020(DictTable* self, const char* key) {
    for (u16 idx = self->m_head; idx != 0xffffu; idx = self->m_buckets[idx].next) {
        if (strcmp(self->m_buckets[idx].entry->key, key) == 0)
            return idx;
    }
    return 0xffffu;
}

} // extern "C"
} // namespace ag_u9
