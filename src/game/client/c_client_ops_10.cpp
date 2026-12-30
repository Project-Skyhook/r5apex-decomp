// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include "vscript/script_numeric.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// --- Merged from c_client_ops_82.cpp ---
namespace ag_u0 {
// Client entity scanf wrapper and RandomInt script binding.

namespace AgW6kScanfRand
{

struct CSQString
{
    u8 pad0[0x40];
    char m_szText[1];
};

struct CSQObject
{
    u32 m_nType;   // +0x00
    s32 m_nPad04;  // +0x04
    union
    {
        s64 m_nRaw64;
        s32 m_nInt;
        float m_flFloat;
        CSQString* m_pString;
    };             // +0x08
};

static_assert(sizeof(CSQObject) == 0x10, "CSQObject must be 0x10 bytes");

struct CSQSharedState
{
    u8 pad0[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorFlag;      // +0x4438
};

struct CSQVM
{
    u8 pad0[0x58];
    CSQObject* m_pArgs;       // +0x58
    CSQSharedState* m_pState; // +0x60
};

struct RandomStream
{
    struct Vtbl
    {
        void* reserved[3];
        s32 (*RandomInt)(RandomStream*, s32, s32);
    }* vtbl;
};

struct FormatMsg
{
    u8 header[9];
    char text[0x10f];
};

extern "C"
{
    extern RandomStream* g_pRandom_14d415020; // 0x14d415020
    FormatMsg* Format_140222110(FormatMsg* msg, const char* fmt, ...);
    void sq_throwerror_1410651e0(CSQVM* vm, const char* msg);
    void sq_pushinteger_141061c70(CSQVM* vm, s32 val);
    void sq_error_cb_141055b50(void* handler, CSQVM* vm);
}

static FORCEINLINE s32 SQ_GetInt(const CSQObject* arg)
{
    s32 val;
    if (arg->m_nType & 0x04000000u)
        val = (arg->m_nType == 0x05000004u) ? static_cast<s32>(arg->m_flFloat) : arg->m_nInt;
    return val;
}

static FORCEINLINE s32 SQ_Finish(CSQVM* vm, s32 ret)
{
    CSQSharedState* st = vm->m_pState;
    if (st->m_nErrorFlag != 0)
    {
        sq_error_cb_141055b50(st->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

} // namespace AgW6kScanfRand

using namespace AgW6kScanfRand;

extern "C" {

// @decomp va=0x1406bd950 symbol=sub_1406bd950 status=cleaned name=sub_1406bd950 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406bd950(const wchar_t* text, const wchar_t* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 ret = vswscanf(text, fmt, args);
    va_end(args);
    return ret;
}

// @decomp va=0x1408f1740 symbol=sub_1408f1740 status=cleaned name=sub_1408f1740 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f1740(CSQVM* vm)
{
    s32 low = 0;
    s32 high = SQ_GetInt(&vm->m_pArgs[1]);
    s32 ret;
    if (high < 1)
    {
        FormatMsg err;
        sq_throwerror_1410651e0(vm, Format_140222110(&err, "RandomInt: max value (%i) must be greater than 0", high)->text);
        ret = -1;
    }
    else
    {
        sq_pushinteger_141061c70(vm, g_pRandom_14d415020->vtbl->RandomInt(g_pRandom_14d415020, low, high - 1));
        ret = 1;
    }
    return SQ_Finish(vm, ret);
}

} // extern "C"
} // namespace ag_u0

// --- Merged from c_client_ops_83.cpp ---
namespace ag_u1 {
// Client entity script key-value setter.

namespace AgW6kSetKv
{

struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Variant
{
    u64 value;
    u32 type;
    u32 flags;
};

struct ScriptVariant
{
    Variant data;
    int* refs;
};

static IMemAlloc* g_pMemAlloc; // 0x14d40b538

extern "C"
{
    IMemAlloc* CreateGlobalMemAlloc_140462930();
    void ReadVariant_1410598c0(ScriptNumeric::Value*, ScriptVariant*);
    bool SetValue_1407d6230(void*, const char*, const Variant&);
    void PushBool_141061cd0(ScriptNumeric::VM*, int);
    void Release_1405a8e60(ScriptVariant*);
    void Delete_14117fcf0(void*, size_t);
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

} // namespace AgW6kSetKv

using namespace AgW6kSetKv;

// @decomp va=0x1406aae30 symbol=sub_1406aae30 status=cleaned name=sub_1406aae30 subsys=client_entities
extern "C" DECOMP_NOINLINE int sub_1406aae30(ScriptNumeric::VM* vm)
{
    void* receiver;
    if (!ScriptNumeric::SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ScriptVariant value;
    value.data.flags = 0;
    value.data.value = 0;
    value.refs = nullptr;
    __declspec(align(16)) union { __m128 vec; ScriptNumeric::Value arg; } tempA;
    tempA.vec = _mm_loadu_ps(reinterpret_cast<const float*>(&vm->args[2]));
    ReadVariant_1410598c0(&tempA.arg, &value);
    int status = 1;
    int* refs;
    if (value.data.flags & 1)
    {
        refs = static_cast<int*>(MemAlloc()->Alloc(sizeof(int)));
        _ReadWriteBarrier();
        value.refs = refs;
        *refs = 1;
    }
    else
    {
        refs = value.refs;
    }
    __declspec(align(16)) Variant copy;
    _mm_storeu_ps(reinterpret_cast<float*>(&copy), _mm_loadu_ps(reinterpret_cast<const float*>(&value.data)));
    const char* key = vm->args[1].stringObject + 0x40;
    PushBool_141061cd0(vm, SetValue_1407d6230(receiver, key, copy));
    if (refs && --*refs == 0)
    {
        Release_1405a8e60(&value);
        Delete_14117fcf0(value.refs, sizeof(int));
    }
    ScriptNumeric::SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
} // namespace ag_u1

// --- Merged from c_client_ops_84.cpp ---
namespace ag_u2 {
// Client entity script VM-context helpers and bindings.

namespace AgW6kVmCtxSq
{
struct SQVal
{
    u32 type;
    u32 pad04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad00[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad00[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

struct CtxEntry
{
    u8 pad00[0x08];
    void* callbacks[1];
};

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern u8 g_Flags_14d4d969c[];
    extern u8* g_PtrTbl_14d4152a0[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);
    s32 DispatchCB_1407842F0(void*, void*, void*);
    void Warning_1408DDB70(const char*, ...);
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM** base = reinterpret_cast<RootVM**>(g_VMThreadSlot_14d4ee8b8);
        RootVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kVmCtxSq

using namespace AgW6kVmCtxSq;

extern "C" {

// @decomp va=0x1408f7f50 symbol=sub_1408f7f50 status=cleaned name=sub_1408f7f50 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f7f50(SQVM* vm)
{
    PushBool_141061CD0(vm, g_Flags_14d4d969c[GetCurrentRoot()->idx38]);
    return Finish(vm, 1);
}

// @decomp va=0x1407a60d0 symbol=sub_1407a60d0 status=cleaned name=sub_1407a60d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a60d0(SQVM* vm)
{
    u8* dst = g_PtrTbl_14d4152a0[static_cast<u32>(GetCurrentRoot()->idx38)];
    SQVal* arg = &vm->stackBase[1];
    s32 val;
    if (arg->type == 0x01000008u)
        val = arg->i;
    *dst = (val != 0);
    return Finish(vm, 0);
}

// @decomp va=0x1407843d0 symbol=sub_1407843d0 status=cleaned name=sub_1407843d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407843d0(void* self, s32 buttonId, void* arg, s32 subIdx)
{
    RootVM* root = GetCurrentRoot();
    CtxEntry* entry = reinterpret_cast<CtxEntry*>(g_PtrTbl_14d4152a0[static_cast<u32>(root->idx38)]);
    void* cb = entry->callbacks[static_cast<s64>(buttonId) * 2 + subIdx];
    if (cb && DispatchCB_1407842F0(self, cb, arg) >= 0)
        return 0;
    Warning_1408DDB70("Specified callback was not registered for button ID %d\n", buttonId);
    return -1;
}

} // extern "C"
} // namespace ag_u2

// --- Merged from c_client_ops_85.cpp ---
namespace ag_u3 {
// Client entity NetVar accessors, resource helpers, and entity utility twins.

namespace AgW6lEntityTwins
{

struct NetVarDesc
{
    void* ptr00;
    s32 kind08;
    s32 type0C;
    s32 arg10;
    u8 pad14[0x38 - 0x14];
};
static_assert(sizeof(NetVarDesc) == 0x38, "NetVarDesc size");

struct NetEntVtbl
{
    u8 pad[0x748];
    bool (*GetBool)(void*, s32);
    u16 (*GetU16)(void*, s32);
    s32 (*GetI32)(void*, s32);
};
struct NetEnt { NetEntVtbl* vtbl; };

struct AISettingEntry
{
    u8 pad00[0x1ac0];
    void* kv;
};
static_assert(sizeof(AISettingEntry) == 0x1ac8, "AISettingEntry size");

struct EntAISet
{
    u8 pad00[0x38];
    s32 netIndex;
    u8 pad3c[0x1a34 - 0x3c];
    s32 index1A34;
};

struct AudioMgrVtbl
{
    void (*Restore)(void*, s32);
    s32 (*Save)(void*);
    void* pad10;
    void (*Flush)(void*, s32, s32);
};
struct AudioMgr { AudioMgrVtbl* vtbl; };

struct PoolVtbl
{
    u8 pad00[0x08];
    void (*FreeChunk)(void*, void*);
};

struct ChunkHdr
{
    ChunkHdr* next;
    u32 pad08;
    u32 used;
    u8 data[1];
};

struct ChunkQueue
{
    PoolVtbl* pool;
    u32 pad08;
    u32 head;
    ChunkHdr* cur;
};

struct NetworkCategory
{
    s32 limit[5];
    s32 used[5];
    u8 pad[524 - 40];
};
static_assert(sizeof(NetworkCategory) == 524, "NetworkCategory size");

struct Obj937Vtbl
{
    u8 pad00[0x140];
    bool (*Check140)(void*);
    u8 pad148[0xe8];
    void (*Fn230)(void*);
    u8 pad238[0x6a8];
    s32 (*Check8E0)(void*);
};

struct Sub937Vtbl
{
    u8 pad00[0x08];
    void (*Release)(void*, s32);
};
struct Sub937 { Sub937Vtbl* vtbl; };

struct Obj937
{
    Obj937Vtbl* vtbl;
    u8 pad08[0x150 - 0x08];
    Sub937* subs[2];
};

struct ClientObj6928
{
    void* vtbl00;
    u8 pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad30[0x1302 - 0x30];
    u16 val1302;
    u32 val1304;
    u8 pad1308[0x1320 - 0x1308];
    u32 val1320;
};

struct UI92C
{
    struct
    {
        u8 p[0x130];
        s32 (*Find)(void*, const char*);
        u8 p2[0x140 - 0x138];
        void (*Load)(void*, s32, const char*, s32, bool);
        u8 p3[0x1a0 - 0x148];
        s32 (*Alloc)(void*, s32);
    }* vtbl;
};

struct EntHandleEntry
{
    u8* ptr;
    u32 serial;
    u8 pad0C[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

extern "C"
{
    extern NetVarDesc g_NetVars_1685a01a0[];
    NetEnt* LookupNetEnt_14088B0F0(void*, NetVarDesc*);

    extern u8* g_pPlayerTable_16570c5c0;

    extern AISettingEntry* g_pAISettings_16570c5c0;
    const char* GetEntName_1407DC230(EntAISet*);
    void Error_1408DDB70(const char*, ...);
    void* FindKey_1404744E0(void*, const char*, bool);
    void ParseKV_140C47290(void*, u32*);

    extern AudioMgr* g_pAudioMgr_14d415020;
    extern u8 g_bPredicting_1423312e8;
    extern u8 g_bPredFlag_1423312f8;
    void SetSound_1409A7570(void*, const char*);

    extern NetworkCategory g_Categories_1685ae020[];
    extern const char* g_CatNames_14131a440[];

    void BaseInit_14062B7E0(void*);
    extern void* g_Vtbl0_1413cfa50;
    extern void* g_Vtbl10_1413d2948;
    extern void* g_Vtbl18_1413e7718;
    extern void* g_Vtbl20_1413d0488;
    extern void* g_Vtbl28_1413d1f20;

    extern UI92C* g_pUI92C_14d40b3b0;

    extern u32 g_GlobalHandles_14172e9cc[];
    extern EntHandleEntry g_EntList_141f33f58[];
}

} // namespace AgW6lEntityTwins

using namespace AgW6lEntityTwins;

extern "C" {

// @decomp va=0x14088b460 symbol=NetVar_GetInt_14088B460 status=cleaned name=sub_14088b460 subsys=client_entities
DECOMP_NOINLINE bool NetVar_GetInt_14088B460(void* ctx, s32 idx, s32* out)
{
    NetVarDesc* desc = &g_NetVars_1685a01a0[idx];
    if (!desc->ptr00 || static_cast<u32>(desc->kind08) >= 5u)
        return false;
    NetEnt* ent = LookupNetEnt_14088B0F0(ctx, desc);
    if (!ent)
        return false;
    switch (desc->type0C)
    {
    case 0:
        *out = ent->vtbl->GetBool(ent, desc->arg10) ? 1 : 0;
        return true;
    case 1:
    {
        u32 v = ent->vtbl->GetU16(ent, desc->arg10);
        *out = v;
        if (v < 0x200u)
            break;
        *out = static_cast<s32>(v - 0x400u);
        return true;
    }
    case 2:
        *out = ent->vtbl->GetU16(ent, desc->arg10);
        return true;
    case 3:
        *out = ent->vtbl->GetI32(ent, desc->arg10);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        return false;
    default:
        break;
    }
    return true;
}

// @decomp va=0x14088b590 symbol=NetVar_GetBool_14088B590 status=cleaned name=sub_14088b590 subsys=client_entities
DECOMP_NOINLINE bool NetVar_GetBool_14088B590(void* ctx, s32 idx, bool* out)
{
    NetVarDesc* desc = &g_NetVars_1685a01a0[idx];
    if (!desc->ptr00 || static_cast<u32>(desc->kind08) >= 5u)
        return false;
    NetEnt* ent = LookupNetEnt_14088B0F0(ctx, desc);
    if (!ent)
        return false;
    switch (desc->type0C)
    {
    case 0:
        *out = ent->vtbl->GetBool(ent, desc->arg10);
        return true;
    case 1:
    case 2:
        *out = ent->vtbl->GetU16(ent, desc->arg10) != 0;
        return true;
    case 3:
        *out = ent->vtbl->GetI32(ent, desc->arg10) != 0;
        return true;
    case 4:
    case 5:
    case 6:
    case 7:
        return false;
    default:
        return true;
    }
}

// @decomp va=0x1408cee50 symbol=IsEntityActiveState_1408CEE50 status=cleaned name=sub_1408cee50 subsys=client_entities
DECOMP_NOINLINE bool IsEntityActiveState_1408CEE50(u8* self)
{
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x4d8))(self))
        return true;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x598))(self))
        return false;
    s64 idx = *reinterpret_cast<s32*>(self + 0x1a34);
    s32 state = *reinterpret_cast<s32*>(g_pPlayerTable_16570c5c0 + idx * 0x1ac8 + 0xf90);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x1407be9c0 symbol=GetAISettingValue_1407BE9C0 status=cleaned name=sub_1407be9c0 subsys=client_entities
DECOMP_NOINLINE void* GetAISettingValue_1407BE9C0(EntAISet* self, u32* out, const char* name)
{
    AISettingEntry* entry = &g_pAISettings_16570c5c0[self->index1A34];
    out[3] = 0;
    *reinterpret_cast<u64*>(out) = 0;
    void* kv = entry->kv;
    if (!kv)
    {
        s32 idx = self->netIndex;
        Error_1408DDB70("AI setting not set for '%s' %d", GetEntName_1407DC230(self), idx);
        return out;
    }
    void* key = FindKey_1404744E0(kv, name, false);
    if (key)
        ParseKV_140C47290(key, out);
    return out;
}

// @decomp va=0x140804c10 symbol=PlayEntitySound_140804C10 status=cleaned name=sub_140804c10 subsys=client_entities
DECOMP_NOINLINE void PlayEntitySound_140804C10(void* self, const char* name, const char* alt)
{
    if (*name == '\0' && *alt == '\0')
        return;
    s32 saved = g_pAudioMgr_14d415020->vtbl->Save(g_pAudioMgr_14d415020);
    if (*name != '\0' && (!g_bPredicting_1423312e8 || g_bPredFlag_1423312f8))
        SetSound_1409A7570(self, name);
    g_pAudioMgr_14d415020->vtbl->Restore(g_pAudioMgr_14d415020, saved);
    g_pAudioMgr_14d415020->vtbl->Flush(g_pAudioMgr_14d415020, 0, 1);
}

// @decomp va=0x1407a1e20 symbol=ChunkQueue_Drain_1407A1E20 status=cleaned name=sub_1407a1e20 subsys=client_entities
DECOMP_NOINLINE void ChunkQueue_Drain_1407A1E20(ChunkQueue* self)
{
    ChunkHdr* cur = self->cur;
    u32 h = self->head;
    while (h != cur->used)
    {
        u8* item = cur->data + h;
        typedef void* (*ItemFn)(u8*);
        ItemFn fn = *reinterpret_cast<ItemFn*>(item);
        u8* next = static_cast<u8*>(fn(item + 8));
        u32 off = static_cast<u32>(next - reinterpret_cast<u8*>(self->cur) - 0x10);
        ChunkHdr* c = self->cur;
        if (off < c->used)
        {
            self->head = off;
        }
        else if (c->next)
        {
            self->cur = c->next;
            self->head = 0;
            self->pool->FreeChunk(self->pool, c);
        }
        else
        {
            c->used = 0;
            self->head = 0;
        }
        cur = self->cur;
        h = self->head;
    }
}

// @decomp va=0x140888dd0 symbol=AllocNetworkVarSlot_140888DD0 status=cleaned name=sub_140888dd0 subsys=client_entities
DECOMP_NOINLINE s32 AllocNetworkVarSlot_140888DD0(NetworkCategory* category, s32 slot, const char* name)
{
    s32 current = category->used[slot];
    s32 maximum = category->limit[slot];
    if (current >= maximum)
    {
        s64 index = category - g_Categories_1685ae020;
        Error_1408DDB70("Too many script networked %s in category \"%s\" (max %d, see console for list)", name, g_CatNames_14131a440[index], maximum);
        return -1;
    }
    category->used[slot] = current + 1;
    return current;
}

// @decomp va=0x140937b30 symbol=ReleasePanelPair_140937B30 status=cleaned name=sub_140937b30 subsys=client_entities
DECOMP_NOINLINE void ReleasePanelPair_140937B30(Obj937* self)
{
    if (!self->vtbl->Check8E0(self))
        return;
    if (self->vtbl->Check140(self))
        self->vtbl->Fn230(self);
    for (s32 i = 0; i < 2; ++i)
    {
        if (self->subs[i])
            self->subs[i]->vtbl->Release(self->subs[i], 2);
    }
}

// @decomp va=0x1406928a0 symbol=ClientObj6928_Ctor_1406928A0 status=cleaned name=sub_1406928a0 subsys=client_entities
DECOMP_NOINLINE ClientObj6928* ClientObj6928_Ctor_1406928A0(ClientObj6928* self)
{
    BaseInit_14062B7E0(self);
    self->vtbl00 = &g_Vtbl0_1413cfa50;
    *reinterpret_cast<u8*>(&self->val1302) = 0;
    *(reinterpret_cast<u8*>(&self->val1302) + 1) = 0;
    self->vtbl10 = &g_Vtbl10_1413d2948;
    self->vtbl18 = &g_Vtbl18_1413e7718;
    self->vtbl20 = &g_Vtbl20_1413d0488;
    self->vtbl28 = &g_Vtbl28_1413d1f20;
    self->val1304 = 0xffffffffu;
    self->val1320 = 0xffffffffu;
    return self;
}

// @decomp va=0x14092c820 symbol=FindOrLoadUIResource_14092C820 status=cleaned name=sub_14092c820 subsys=client_entities
DECOMP_NOINLINE s32 FindOrLoadUIResource_14092C820(void*, const char* name)
{
    s32 id = g_pUI92C_14d40b3b0->vtbl->Find(g_pUI92C_14d40b3b0, name);
    if (id == -1)
    {
        id = g_pUI92C_14d40b3b0->vtbl->Alloc(g_pUI92C_14d40b3b0, 0);
        g_pUI92C_14d40b3b0->vtbl->Load(g_pUI92C_14d40b3b0, id, name, 1, false);
    }
    return id;
}

// @decomp va=0x140674a10 symbol=HasAnyGlobalHandle_140674A10 status=cleaned name=sub_140674a10 subsys=client_entities
DECOMP_NOINLINE bool HasAnyGlobalHandle_140674A10()
{
    u32* p = g_GlobalHandles_14172e9cc;
    while (true)
    {
        u32 h = *p;
        if (h != 0xffffffffu)
        {
            EntHandleEntry* e = &g_EntList_141f33f58[static_cast<u16>(h)];
            if (e->serial == (h >> 16) && e->ptr)
                return true;
        }
        ++p;
        if (p != g_GlobalHandles_14172e9cc)
            return false;
    }
}

} // extern "C"
} // namespace ag_u3

// --- Merged from c_client_ops_86.cpp ---
namespace ag_u4 {
// Client entity physics creation, bone transforms, animation layers, and panel scroll think.

namespace AgW6lPhysicsAndAnim
{

struct Matrix3x4 { f32 m[3][4]; };
struct Vec3 { f32 x, y, z; };

struct ModelInfo
{
    struct
    {
        u8 p[0x08];
        void* (*GetModel)(void*, s32);
        u8 p2[0x28 - 0x10];
        u16* (*GetCollisionModel)(void*, s32);
        void* p30;
        void* (*GetShape)(void*, s32);
        u8 p3[0x60 - 0x40];
        s32 (*Classify)(void*, void*);
        u8 p4[0xf0 - 0x68];
        u32 (*GetPhysicsFlags)(void*, s32);
    }* vtbl;
};

struct SurfProps
{
    struct { u8 p[0x18]; s32 (*Lookup)(void*, const char*); }* vtbl;
};

struct PhysObj
{
    struct
    {
        u8 p[0x100];
        u32 (*GetFlags)(void*);
        void (*SetFlags)(void*, u32);
    }* vtbl;
};

struct PhysParams
{
    u8 pad[0x400];
    char surface[0x20c];
    s32 index;
    u8 pad2[8];
    u8 properties[0x40];
};

struct RenderableVtbl
{
    u8 p00[0x10];
    Vec3* (*GetOrigin)(void*);
    u8 p18[0x40];
    void* (*GetStudioHdr)(void*);
    u8 p60[0x20];
    void (*SetupBones)(void*, s32, s32, s32, f32);
};
struct Renderable { RenderableVtbl* vtbl; };

struct StudioHdr
{
    u8 p00[0x48];
    u32 boneFlags[1];
};

struct BoneEnt
{
    u8 p00[0x10];
    Renderable renderable;
    u8 p18[0xee0 - 0x18];
    Matrix3x4* boneCache;
    u8 pEE8[0x10e0 - 0xee8];
    StudioHdr* hdr;
};

struct ScopedCountGuard
{
    u8* state;
    u32 saved;
    ~ScopedCountGuard()
    {
        if (state)
            *reinterpret_cast<u32*>(state + 0x12c) = saved;
    }
};

struct ScrollBar
{
    struct { u8 p[0x778]; void (*SetVal)(void*, s32); s32 (*GetVal)(void*); }* vtbl;
};

struct ListPanel
{
    u8 p[0x300];
    ScrollBar* scrollBar;
    u8 p2[0x334 - 0x308];
    f32 scrollDir;
    f32 maxScrollVel;
    f32 scrollAccum;
    u8 p3[0x348 - 0x340];
    double lastTime;
};

struct InputSys
{
    struct { u8 p[0x50]; void (*GetCursorPos)(void*, s32&, s32&); }* vtbl;
};

struct TimeSys
{
    struct { u8 p[0x28]; double (*GetTime)(void*); }* vtbl;
};

struct UIObjC
{
    struct
    {
        void* (*Handle)(void*);
        u8 p[0x238];
        void (*Fn240)(void*, s32, bool);
        u8 p2[0x530];
        void (*Fn778)(void*, void*, s32, s32, void*);
    }* vtbl;
};

struct UIMgrC
{
    struct { u8 p[0x380]; void (*Fn380)(void*, void*, bool); }* vtbl;
};

extern "C"
{
    extern ModelInfo* g_pModelInfo_14d413e20;
    extern SurfProps* g_pSurfProps_14171f278;
    bool LoadPhysParams_140852B80(PhysParams*, void*, u16*);
    PhysObj* CreatePhysObj_140A89B30(void*, s32, s32, const void*, const void*, void*);

    void LockBone_1407CA870(BoneEnt*);

    u64 CollectMods_140A25FB0(u8*, s32*);
    void* MemMove_14119E100(void*, const void*, size_t);
    bool CheckLayer_14091E1F0(u8*, s32, s32);
    void ResetLayer_1408700B0(u8*, s32);
    void StartLayer_14086FF40(u8*, s32, s32, f32, f32, f32, u8);
    extern f32 g_DefDur_1415bc4b8;

    void PanelOnThink_1404C6A70(ListPanel*);
    extern InputSys* g_pInput_14d40b3b8;
    extern TimeSys* g_pTime_14d40b370;
    extern u8 g_bSkipThink_14d410873;
    bool IsWithin_1404C7F00(ListPanel*, s32, s32);

    void CallC9710_1404C9710(UIObjC*);
    extern UIMgrC* g_pUIMgrC_14d40b3b0;

    extern s32 g_CsomState_1655b9644;
    extern s32 g_CsomEnt_1655b9660;
    void CsomAdd_14095B480(char*);
    void CsomFlush_140956660(s32);
}

} // namespace AgW6lPhysicsAndAnim

using namespace AgW6lPhysicsAndAnim;

extern "C" {

// @decomp va=0x140852ec0 symbol=CreateModelPhysicsObject_140852EC0 status=cleaned name=sub_140852ec0 subsys=client_entities
DECOMP_NOINLINE PhysObj* CreateModelPhysicsObject_140852EC0(void* entity, s32 modelIndex, const void* origin, const void* angles, PhysParams* params)
{
    u16* model = g_pModelInfo_14d413e20->vtbl->GetCollisionModel(g_pModelInfo_14d413e20, modelIndex);
    if (!model || !(*model & 0x7fffu))
        return nullptr;
    void* shape = g_pModelInfo_14d413e20->vtbl->GetShape(g_pModelInfo_14d413e20, modelIndex);
    if (!shape)
        return nullptr;
    PhysParams fallback;
    if (!params)
    {
        params = &fallback;
        if (!LoadPhysParams_140852B80(params, entity, model))
            return nullptr;
    }
    s32 surface = -1;
    if (params->surface[0])
        surface = g_pSurfProps_14171f278->vtbl->Lookup(g_pSurfProps_14171f278, params->surface);
    PhysObj* obj = CreatePhysObj_140A89B30(shape, params->index, surface, origin, angles, params->properties);
    if (obj)
    {
        auto* vt = g_pModelInfo_14d413e20->vtbl;
        void* mainModel = vt->GetModel(g_pModelInfo_14d413e20, modelIndex);
        if (vt->Classify(g_pModelInfo_14d413e20, mainModel) == 1)
        {
            u32 flags = g_pModelInfo_14d413e20->vtbl->GetPhysicsFlags(g_pModelInfo_14d413e20, modelIndex);
            if (static_cast<u8>(flags) & 0x30u)
                flags |= 1u;
            if (flags != obj->vtbl->GetFlags(obj) && flags)
                obj->vtbl->SetFlags(obj, flags);
        }
    }
    return obj;
}

// @decomp va=0x1405ec3e0 symbol=GetBoneWorldTransform_1405EC3E0 status=cleaned name=sub_1405ec3e0 subsys=client_entities
DECOMP_NOINLINE void GetBoneWorldTransform_1405EC3E0(BoneEnt* self, s32 bone, Matrix3x4* out)
{
    if (!self->hdr && self->renderable.vtbl->GetStudioHdr(&self->renderable))
        LockBone_1407CA870(self);
    u32 flags = self->hdr->boneFlags[bone];
    s32 mask = (flags & 0x200u) ? 0x200 : ((flags & 0x100u) ? 0x100 : 0x80000);
    self->renderable.vtbl->SetupBones(&self->renderable, 0, -1, mask, 0.0f);
    *out = self->boneCache[bone];
    Vec3 o = *self->renderable.vtbl->GetOrigin(&self->renderable);
    reinterpret_cast<volatile Matrix3x4*>(out)->m[0][3] += o.x;
    reinterpret_cast<volatile Matrix3x4*>(out)->m[1][3] += o.y;
    reinterpret_cast<volatile Matrix3x4*>(out)->m[2][3] += o.z;
}

// @decomp va=0x14086fd30 symbol=StartWeaponAnimLayer_14086FD30 status=cleaned name=sub_14086fd30 subsys=client_entities
DECOMP_NOINLINE void StartWeaponAnimLayer_14086FD30(u8* self, u8* pWep, s32 nAct, f32 flA, f32 flB, u8 bFlag)
{
    u8* pState = *reinterpret_cast<u8**>(self + 0x3068);
    if (!pState)
        return;
    s32 arrMods[3];
    *reinterpret_cast<u64*>(&arrMods[0]) = 0xffffffffffffffffull;
    arrMods[2] = -1;
    u64 nNumMods = CollectMods_140A25FB0(pWep, arrMods);
    u32 nSavedCount = *reinterpret_cast<u32*>(pState + 0x12c);
    ScopedCountGuard guard{pState, nSavedCount};
    MemMove_14119E100(pState + 0xe2 + static_cast<u64>(nSavedCount) * 2, arrMods, nNumMods * 2);
    *reinterpret_cast<u32*>(pState + 0x12c) += static_cast<u32>(nNumMods);
    s32 nSlot = *reinterpret_cast<s32*>(pWep + 0x29c0);
    if (!(CheckLayer_14091E1F0(pState, nSlot + 1, nAct) && 0.0f >= *reinterpret_cast<f32*>(self + static_cast<s64>(nSlot) * 4 + 0x259c)))
    {
        ResetLayer_1408700B0(self, nSlot + 1);
        StartLayer_14086FF40(self, nSlot + 1, nAct, flA, flB, g_DefDur_1415bc4b8, bFlag);
    }
}

#pragma float_control(precise, on, push)
// @decomp va=0x1409308d0 symbol=ListPanel_OnThinkScroll_1409308D0 status=cleaned name=sub_1409308d0 subsys=client_entities
DECOMP_NOINLINE void ListPanel_OnThinkScroll_1409308D0(ListPanel* self)
{
    PanelOnThink_1404C6A70(self);
    s32 x, y;
    g_pInput_14d40b3b8->vtbl->GetCursorPos(g_pInput_14d40b3b8, x, y);
    if (!IsWithin_1404C7F00(self, x, y) || g_bSkipThink_14d410873)
    {
        self->scrollAccum = 0.0f;
        self->scrollDir = 0.0f;
        return;
    }
    double curTime = g_pTime_14d40b370->vtbl->GetTime(g_pTime_14d40b370);
    f32 vel = self->maxScrollVel * self->scrollDir;
    f32 dt = static_cast<f32>(static_cast<double>(static_cast<f32>(curTime)) - self->lastTime);
    self->scrollAccum += dt * vel;
    if (static_cast<f32>(fabs(static_cast<double>(self->scrollAccum))) > 1.0f)
    {
        s32 cur = self->scrollBar->vtbl->GetVal(self->scrollBar);
        self->scrollBar->vtbl->SetVal(self->scrollBar, static_cast<s32>(static_cast<f32>(cur) + self->scrollAccum));
        self->scrollAccum = 0.0f;
    }
    self->lastTime = curTime;
}
#pragma float_control(pop)

// @decomp va=0x140927b60 symbol=Panel_ResetAndNotify_140927B60 status=cleaned name=sub_140927b60 subsys=client_entities
DECOMP_NOINLINE void Panel_ResetAndNotify_140927B60(UIObjC* self)
{
    self->vtbl->Fn778(self, reinterpret_cast<u8*>(self) + 0x3ce, 0, 0, nullptr);
    self->vtbl->Fn240(self, 0, true);
    CallC9710_1404C9710(self);
    UIMgrC* mgr = g_pUIMgrC_14d40b3b0;
    mgr->vtbl->Fn380(mgr, self->vtbl->Handle(self), true);
}

// @decomp va=0x14063d500 symbol=RecvProxy_EntityString_14063D500 status=cleaned name=sub_14063d500 subsys=client_entities
DECOMP_NOINLINE void RecvProxy_EntityString_14063D500(const char* const* src, char* dst)
{
    const char* s = src[4];
    g_CsomState_1655b9644 = 3;
    g_CsomEnt_1655b9660 = *reinterpret_cast<s32*>(dst + 0x38);
    CsomAdd_14095B480(dst + 0xb03);
    CsomFlush_140956660(2);
    strcpy(dst + 0xb03, s);
}

} // extern "C"
} // namespace ag_u4

// --- Merged from c_client_ops_87.cpp ---
namespace ag_u5 {
// Client entity RB-tree inserts, job dispatch, and Squirrel query bindings.

namespace AgW6lScriptQueries
{

struct SQVal
{
    u32 type;
    u32 flags;
    union
    {
        s32 i;
        f32 f;
        u64 u;
        void* p;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQShared
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad2[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad[0x58];
    SQVal* stackBase;
    SQShared* shared;
};

struct RBLinks { s32 left; s32 right; };

struct RBNode32
{
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;
    u64 key;
    u64 val;
};

struct RBNode24
{
    s32 left;
    s32 right;
    s32 parent;
    s32 tag;
    u64 key;
    u32 val;
    u32 pad;
};

struct RBTree32
{
    bool (*less)(const void*, const void*);
    RBNode32* mem;
    u8 pad[0x20 - 0x10];
    s32 root;
    s32 numElements;
};

struct RBTree24
{
    bool (*less)(const void*, const void*);
    RBNode24* mem;
    u8 pad[0x20 - 0x10];
    s32 root;
    s32 numElements;
};

struct JobEntry
{
    void* context;
    void (*callback)(void*);
    u8 queue;
    u8 flags;
    u16 reserved;
    u32 count;
    u32 start;
    u32 end;
    u64 state;
    void* next;
    u8 pad[0x10];
};

struct PanelEntry { u8 p[0x30]; void* data; };
struct PanelObj { u8 p[0x238]; void* key; };

struct EntVtbl
{
    u8 p[0x4b8];
    bool (*IsPlayer)(void*);
    u8 p2[0x90];
    u8* (*AsPlayer)(void*);
};
struct EntObj { EntVtbl* vtbl; };

struct PlayerFlagEnt
{
    EntVtbl* vtbl;
    u8 pad08[0x3a92 - 0x08];
    bool flag3A92;
    bool flag3A93;
};

struct EngCl
{
    struct { u8 p[0xd58]; u8* (*GetGameState)(void*); }* vtbl;
};

extern "C"
{
    u64 HashKey_1401B3310(const void*);
    RBLinks* TreeLinks32_140711BF0(RBTree32*, s32);
    s32 TreeNewNode_1402262F0(void*);
    void TreeBalance32_140712CC0(RBTree32*, s32);
    RBLinks* TreeLinks24_1407122B0(RBTree24*, s32);
    void TreeBalance24_140713700(RBTree24*, s32);

    extern s32 g_JobCnt_16705b9ec;
    extern u8 g_JobQueue_14d40b3fd;
    extern JobEntry g_Jobs_167ee3e00[];
    u32 JT_AllocJob_14045CDF0();
    void JobCb_140914A80(void*);
    void JT_QueueJob_14045A9D0(u8, u32);
    void JT_SignalQueue_14045A700(u8, s32);

    void sq_warn_1408DDB70(const char*, ...);
    void sq_pushbool_141061CD0(SQVM*, u32);
    void sq_handleerr_141055B50(void*, SQVM*);

    PanelObj* GetPanel_1407861B0(SQVal*);
    extern void* g_pPanelMap_14d423b18;
    PanelEntry* FindPanel_14098E380(void*, void*);
    void PushPanel_1405A8FB0(SQVM*, void*);

    extern EngCl* g_pEngCl_14d415040;

    extern u8 g_EntClass_141f30cf0;
    PlayerFlagEnt* ResolveEntity_141056980(SQVM*, SQVal*, void*);
}

static FORCEINLINE s32 SQFinish(SQVM* vm, s32 ret)
{
    if (!vm->shared->errFlag)
        return ret;
    sq_handleerr_141055B50(vm->shared->errCtx, vm);
    return -1;
}

} // namespace AgW6lScriptQueries

using namespace AgW6lScriptQueries;

extern "C" {

// @decomp va=0x140709e80 symbol=RBTree32_Insert_140709E80 status=cleaned name=sub_140709e80 subsys=client_entities
DECOMP_NOINLINE s32 RBTree32_Insert_140709E80(RBTree32* tree, const void* keySrc, const u64* val)
{
    struct { u64 key; u64 val; } item;
    item.key = HashKey_1401B3310(keySrc);
    item.val = *val;
    s32 cur = tree->root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (tree->less(&item, &tree->mem[cur].key))
        {
            leftChild = true;
            cur = TreeLinks32_140711BF0(tree, cur)->left;
        }
        else
        {
            leftChild = false;
            cur = TreeLinks32_140711BF0(tree, cur)->right;
        }
    }
    s32 idx = TreeNewNode_1402262F0(tree);
    RBNode32* node = &tree->mem[idx];
    node->parent = parent;
    node->left = -1;
    node->right = -1;
    node->tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            tree->mem[parent].left = idx;
        else
            tree->mem[parent].right = idx;
    }
    else
    {
        tree->root = idx;
    }
    TreeBalance32_140712CC0(tree, idx);
    ++tree->numElements;
    RBNode32* mem = tree->mem;
    mem[idx].key = item.key;
    mem[idx].val = item.val;
    return idx;
}

// @decomp va=0x14070ab10 symbol=RBTree24_Insert_14070AB10 status=cleaned name=sub_14070ab10 subsys=client_entities
DECOMP_NOINLINE s32 RBTree24_Insert_14070AB10(RBTree24* tree, const void* keySrc, const u32* val)
{
    struct { u64 key; u32 val; } item;
    item.key = HashKey_1401B3310(keySrc);
    item.val = *val;
    s32 cur = tree->root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (tree->less(&item, &tree->mem[cur].key))
        {
            leftChild = true;
            cur = TreeLinks24_1407122B0(tree, cur)->left;
        }
        else
        {
            leftChild = false;
            cur = TreeLinks24_1407122B0(tree, cur)->right;
        }
    }
    s32 idx = TreeNewNode_1402262F0(tree);
    RBNode24* node = &tree->mem[idx];
    node->parent = parent;
    node->left = -1;
    node->right = -1;
    node->tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            tree->mem[parent].left = idx;
        else
            tree->mem[parent].right = idx;
    }
    else
    {
        tree->root = idx;
    }
    TreeBalance24_140713700(tree, idx);
    ++tree->numElements;
    RBNode24* mem = tree->mem;
    mem[idx].key = item.key;
    mem[idx].val = item.val;
    return idx;
}

// @decomp va=0x140914ab0 symbol=ScheduleAsyncJob_140914AB0 status=cleaned name=sub_140914ab0 subsys=client_entities
DECOMP_NOINLINE void ScheduleAsyncJob_140914AB0(u8* self)
{
    if (g_JobCnt_16705b9ec > 0)
        return;
    u8 queue = g_JobQueue_14d40b3fd;
    u32 index = JT_AllocJob_14045CDF0();
    JobEntry& job = g_Jobs_167ee3e00[index];
    job.context = self;
    job.callback = JobCb_140914A80;
    job.queue = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = 0;
    job.end = 0;
    job.next = nullptr;
    u32 gen = static_cast<u32>(job.state >> 32);
    _ReadWriteBarrier();
    JT_QueueJob_14045A9D0(queue, index);
    JT_SignalQueue_14045A700(queue, 1);
    *reinterpret_cast<u32*>(self + 0x10054) = (gen & 0xfffff000u) | index | 0x3000u;
}

// @decomp va=0x1407aa8c0 symbol=SQ_GetPanelData_1407AA8C0 status=cleaned name=sub_1407aa8c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPanelData_1407AA8C0(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PanelObj* panel = GetPanel_1407861B0((arg.type == 0x1000001u) ? nullptr : &arg);
    if (!panel)
    {
        sq_warn_1408DDB70("Argument is not a panel");
        PushPanel_1405A8FB0(vm, nullptr);
    }
    else
    {
        void* res = nullptr;
        if (panel->key)
        {
            PanelEntry* entry = FindPanel_14098E380(g_pPanelMap_14d423b18, panel->key);
            if (entry)
                res = entry->data;
        }
        PushPanel_1405A8FB0(vm, res);
    }
    return SQFinish(vm, 1);
}

// @decomp va=0x14082d500 symbol=IsPlayerInGameList_14082D500 status=cleaned name=sub_14082d500 subsys=client_entities
DECOMP_NOINLINE bool IsPlayerInGameList_14082D500(EntObj* ent)
{
    u8* player = ent ? ent->vtbl->AsPlayer(ent) : nullptr;
    if (!player)
    {
        sq_warn_1408DDB70("First argument is not a player");
        return false;
    }
    u8* gs = g_pEngCl_14d415040->vtbl->GetGameState(g_pEngCl_14d415040);
    if (!gs || !gs[0x1ff] || *reinterpret_cast<s32*>(gs + 0x178) <= 1)
        return false;
    u64 id = *reinterpret_cast<u64*>(player + 0x2220);
    for (u64 i = 0; i < 0x80; ++i)
    {
        if (*reinterpret_cast<u64*>(gs + 0x318 + i * 0x1d8) == id)
            return true;
    }
    return false;
}

// @decomp va=0x1408f88e0 symbol=SQ_GetPlayerFlag3A93_1408F88E0 status=cleaned name=sub_1408f88e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPlayerFlag3A93_1408F88E0(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PlayerFlagEnt* ent = ResolveEntity_141056980(vm, &arg, &g_EntClass_141f30cf0);
    bool value = [ent]() -> bool
    {
        if (!ent || !ent->vtbl->IsPlayer(ent))
            return false;
        return ent->flag3A93;
    }();
    sq_pushbool_141061CD0(vm, value);
    return SQFinish(vm, 1);
}

// @decomp va=0x1408f8980 symbol=SQ_GetPlayerFlag3A92_1408F8980 status=cleaned name=sub_1408f8980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_GetPlayerFlag3A92_1408F8980(SQVM* vm)
{
    SQVal arg = vm->stackBase[1];
    PlayerFlagEnt* ent = ResolveEntity_141056980(vm, &arg, &g_EntClass_141f30cf0);
    bool value = [ent]() -> bool
    {
        if (!ent || !ent->vtbl->IsPlayer(ent))
            return false;
        return ent->flag3A92;
    }();
    sq_pushbool_141061CD0(vm, value);
    return SQFinish(vm, 1);
}

} // extern "C"
} // namespace ag_u5

// --- Merged from c_client_ops_88.cpp ---
namespace ag_u6 {
// Client entity linked-handle bounds forwarder, kbutton KeyUp helper, and input key timestamp recorder.

namespace AgW6mClientHelpers
{

struct EntHandleEntry
{
    u8* ptr;
    u32 serial;
    u8 pad0C[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

struct LinkedEnt
{
    u8 pad00[0x1380];
    u32 hLinked;
};

struct kbutton_t
{
    s32 down[2];
    s32 state;
};

struct CCommand
{
    s32 keyCode;
    s32 argc;
    u8 pad08[0x410 - 0x08];
    const char* argv0;
};

struct NetOverride
{
    struct Vtbl
    {
        u8 p00[0x108];
        bool (*IsOverride)(void*);
    }* vtbl;
};

extern "C"
{
    extern EntHandleEntry g_EntList_141F33F58[];
    void WorldSpaceSurroundingBounds_1407F1400(void*, void*, void*);

    extern kbutton_t g_kbutton_1681A0FF0;
    void KeyUpCb_1407A1770(const char*);

    extern NetOverride* g_pNet_167F508D8;
    extern s32 g_KeyMap_168590E90[];
    extern u8* g_SlotPtrs_14D4152A0[3];
    u32 Plat_MSTime_140466C70();
}

} // namespace AgW6mClientHelpers

using namespace AgW6mClientHelpers;

extern "C"
{

// @decomp va=0x140648c60 symbol=ClientEnt_QueryLinkedBounds_140648C60 status=cleaned name=sub_140648c60 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_QueryLinkedBounds_140648C60(LinkedEnt* self, void* outMins, void* outMaxs)
{
    u32 h = self->hLinked;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntList_141F33F58[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            WorldSpaceSurroundingBounds_1407F1400(e->ptr + 0x458, outMins, outMaxs);
    }
}

// @decomp va=0x1407001d0 symbol=IN_KeyUp_1407001D0 status=cleaned name=sub_1407001d0 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_1407001D0(const CCommand* args)
{
    const char* cmd = "";
    if (args->argc > 0)
        cmd = args->argv0;
    s32 k = args->keyCode;
    if (k == -1)
    {
        g_kbutton_1681A0FF0.state = 4;
        g_kbutton_1681A0FF0.down[0] = 0;
        g_kbutton_1681A0FF0.down[1] = 0;
        return;
    }
    s32 d0 = g_kbutton_1681A0FF0.down[0];
    if (d0 == k)
    {
        g_kbutton_1681A0FF0.down[0] = 0;
    }
    else if (g_kbutton_1681A0FF0.down[1] == k)
    {
        g_kbutton_1681A0FF0.down[1] = 0;
    }
    else
    {
        KeyUpCb_1407A1770(cmd);
        return;
    }
    if (g_kbutton_1681A0FF0.down[0] || g_kbutton_1681A0FF0.down[1])
        return;
    if (g_kbutton_1681A0FF0.state & 1)
    {
        g_kbutton_1681A0FF0.state &= ~1;
        g_kbutton_1681A0FF0.state |= 4;
    }
}

// @decomp va=0x140701ec0 symbol=Cmd701_RecordTime_140701EC0 status=cleaned name=sub_140701ec0 subsys=client_entities
DECOMP_NOINLINE void Cmd701_RecordTime_140701EC0(void*, bool active, s32 key)
{
    if (!active)
        return;
    if (!g_pNet_167F508D8)
        return;
    if (!g_pNet_167F508D8->vtbl->IsOverride(g_pNet_167F508D8) && static_cast<u32>(key - 0x73) <= 0xc1u)
        return;
    s32 idx = g_KeyMap_168590E90[key];
    if (idx < 0)
        return;
    for (s32 i = 0; i < 3; ++i)
    {
        if (g_SlotPtrs_14D4152A0[i])
            *reinterpret_cast<u32*>(g_SlotPtrs_14D4152A0[i] + static_cast<s64>(idx) * 4 + 0xddc) = Plat_MSTime_140466C70();
    }
}

} // extern "C"
} // namespace ag_u6

// --- Merged from c_client_ops_89.cpp ---
namespace ag_u7 {
// Client script VM-context identity checks (GetCurrentRoot vs global VM pointers).

namespace AgW6mTlsVm
{

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x60];
    SqSharedState* m_pShared;
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern RootVM* g_pMainVM_14d4151f0;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern RootVM* g_VMThreadPtrs_14d4ee8b8[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM* vm = g_VMThreadPtrs_14d4ee8b8[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (!ss->m_nError)
        return ret;
    HandleErr_141055B50(ss->m_pErrorCb, vm);
    return -1;
}

} // namespace AgW6mTlsVm

using namespace AgW6mTlsVm;

extern "C"
{

// @decomp va=0x1408f7c70 symbol=SQ_IsMainVM_1408F7C70 status=cleaned name=sub_1408f7c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_IsMainVM_1408F7C70(SQVM* vm)
{
    PushBool_141061CD0(vm, GetCurrentRoot() == g_pMainVM_14d4151f0);
    return Finish(vm, 1);
}

// @decomp va=0x1408f7d10 symbol=SQ_IsClientVM_1408F7D10 status=cleaned name=sub_1408f7d10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_IsClientVM_1408F7D10(SQVM* vm)
{
    PushBool_141061CD0(vm, GetCurrentRoot() == g_pClientVM_14d4d9700);
    return Finish(vm, 1);
}

} // extern "C"
} // namespace ag_u7

// --- Merged from c_client_ops_9.cpp ---
namespace ag_u8 {
// Allocates and initializes a 0xA80-byte entity object inside a scoped counter.

namespace Alloc6CC0B0Impl
{
struct IMemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct ISubObjVtbl
{
    u8 m_pad00[0x10];
    void (*Release)(void* self);
};

struct ISubObj
{
    ISubObjVtbl* vtbl;
};

struct EntityObj
{
    u8 m_pad00[0x18];
    ISubObj* m_pSub; // +0x18
};

struct OwnerObj
{
    u8 m_pad00[0x10];
    void* m_pResult; // +0x10
};

extern "C" s32 g_nAllocScope_14D4138EC;
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* MemAlloc_Get_140462930();
extern "C" void* memset(void* dst, s32 val, size_t n);
extern "C" EntityObj* EntityObj_Ctor_14089ACE0(void* mem);
extern "C" void EntityObj_Bind_1407D57A0(EntityObj* obj, OwnerObj* owner);
extern "C" bool EntityObj_Init_1406CBE30(EntityObj* obj);
} // namespace Alloc6CC0B0Impl

using namespace Alloc6CC0B0Impl;

// @decomp va=0x1406cc0b0 symbol=Owner_CreateEntity_1406CC0B0 status=cleaned name=sub_1406cc0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Owner_CreateEntity_1406CC0B0(OwnerObj* owner)
{
    ++g_nAllocScope_14D4138EC;
    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }

    void* mem = alloc->vtbl->Alloc(alloc, 0xA80);
    memset(mem, 0, 0xA80);
    EntityObj* obj = mem ? EntityObj_Ctor_14089ACE0(mem) : nullptr;
    --g_nAllocScope_14D4138EC;

    if (obj)
    {
        EntityObj_Bind_1407D57A0(obj, owner);
        if (!EntityObj_Init_1406CBE30(obj))
        {
            ISubObj* sub = reinterpret_cast<ISubObj*>(&obj->m_pSub);
            sub->vtbl->Release(sub);
        }
    }

    return owner->m_pResult;
}
} // namespace ag_u8
