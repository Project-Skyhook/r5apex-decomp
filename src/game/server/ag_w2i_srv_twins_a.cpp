// Server and world exact utility, entity factory, hash lookup, and script binding twins.
#include "vscript/script_numeric.h"
#include <intrin.h>
#include <stdarg.h>
#include <string.h>

namespace AgW2iSrvTwinsA
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

struct SqRefVtbl
{
    void* pad00;
    void (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32 m_nRefCount;
};

struct SqStr
{
    u8 pad00[0x40];
    char m_szText[1];
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32 nVal;
        float fVal;
        void* pVal;
        SqStr* pStr;
        SqRefObj* pRef;
    };
};

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x58];
    SqObj* m_pStackBase;     // +0x58
    SqSharedState* m_pShared;// +0x60
    u8 pad68[0x10];
    u32 m_nTop;              // +0x78
    u8 pad7C[0x0C];
    SqObj* m_pStack;         // +0x88
};

struct ScriptHolder
{
    void* methods;
    ScriptNumeric::VM* vm;
};

struct ScriptArg
{
    union
    {
        void* object;
        s32 value;
    };
    s32 length;
    union
    {
        s32 type;
        struct
        {
            s16 flags;
            s16 kind;
        };
    };
};

struct HashSlot
{
    u64 key;
    u64 pad08;
    void* val;
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot size");

template<typename T>
struct UtlMem
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* a = g_pMemAlloc_14d40b538;
                if (!a)
                {
                    a = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = a;
                }
                a->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct StorageContainer
{
    const char* vtbl;
    u8 pad08[0x10];
    UtlMem<u8> m_mem;
};

struct PlayerVtbl
{
    u8 pad00[0x230];
    bool (*CheckActive)(void* self);
};

struct PlayerEnt
{
    PlayerVtbl* vtbl;
    u8 pad08[0x5b38];
    s32 m_nSlot; // +0x5b40
};

struct SlotInfo
{
    u8 pad00[0x10dc];
    s32 m_nMode;     // +0x10dc
    u8 pad10e0[0xd30];
};
static_assert(sizeof(SlotInfo) == 0x1e10, "SlotInfo size");

struct UtlListNode8
{
    u8 pad00[0x04];
    u16 prev; // +0x04
    u16 next; // +0x06
};
static_assert(sizeof(UtlListNode8) == 0x08, "UtlListNode8 size");

struct UtlList8
{
    UtlListNode8* m_pMem;  // +0x00
    u8 pad08[0x10];
    u16 m_nHead;           // +0x18
    u16 m_nTail;           // +0x1a
    u16 m_nFirstFree;      // +0x1c
    u16 m_nCount;          // +0x1e
    u16 pad20;
    u16 m_nMaxAlloc;       // +0x22
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc_14d40b538;                  // 0x14d40b538
    IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930();   // 0x140462930
    void* __fastcall FactoryMemset_14119ffd0(void*, s32, size_t); // 0x14119ffd0

    extern ScriptHolder* g_pScript_14d4ea680;                 // 0x14d4ea680
    extern const ScriptNumeric::Value* g_pTarget_141729a48;   // 0x141729a48
    extern const ScriptNumeric::Value g_Key_142348b20;        // 0x142348b20
    void PushString_141061b50(ScriptNumeric::VM*, const char*, s32); // 0x141061b50
    void Call_141055f90(ScriptHolder*, s32, bool);            // 0x141055f90

    extern void* g_KeyMgr_1695075e8;                          // 0x1695075e8
    bool CheckKey_140c197b0(const char* name, u32* outId);    // 0x140c197b0
    void QueryKey_140c18ea0(void* mgr, const char* name, u32 id, s32* outVal); // 0x140c18ea0
    void Sq_RaiseError_141055b50(void* cb, SQVM* vm);         // 0x141055b50

    u8* __fastcall SrvEntCtor_140db6410(u8* p);               // 0x140db6410
    bool __fastcall SrvEntInit_140ce4cd0(u8* p, void* name);  // 0x140ce4cd0
    void __fastcall SrvEntDtor_140db7dc0(u8* p);              // 0x140db7dc0

    void* __fastcall GetScriptInst_140b5eb70(void* ent);      // 0x140b5eb70
    void Script_CallEvent_141055bf0(void* vm, void* cb, ScriptArg* args, s32 argc, void* ctx, void* out); // 0x141055bf0

    extern u8 g_HashBase_16723fb30[];                         // 0x16723fb30
    void sub_140fb39c0(void* obj, u32 key, u32 size, u64* out); // 0x140fb39c0

    void* sub_1401b5a00();                                    // 0x1401b5a00
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap); // 0x1411abf48
    extern char g_buf_16a3370f0[0x400];                       // 0x16a3370f0

    void Fn_140223880(void* p);                               // 0x140223880
    extern const char g_vtbl_1414d92f8[];                     // 0x1414d92f8
    void Fn_140bbf470(void* p);                               // 0x140bbf470

    bool SQ_Helper_140c7d0a0(const char* a, const char* b);   // 0x140c7d0a0
    void sq_pushbool_141061cd0(SQVM* vm, s32 val);            // 0x141061cd0

    extern SlotInfo* g_pSlotTable_165e4b850;                  // 0x165e4b850
    extern char g_spaces_16a315c50[0x80];                     // 0x16a315c50
}

static FORCEINLINE void PopScriptVal(ScriptNumeric::VM* vm)
{
    using namespace ScriptNumeric;
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushScriptVal(ScriptNumeric::VM* vm, const ScriptNumeric::Value* src)
{
    using namespace ScriptNumeric;
    Value source = *src;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
}

static FORCEINLINE void PushScriptGlobal(ScriptNumeric::VM* vm, const ScriptNumeric::Value& src)
{
    using namespace ScriptNumeric;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (src.type & 0x08000000)
        ++src.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}

static FORCEINLINE void SqPushObj(SQVM* vm, const SqObj& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    SqObj* dst = &vm->m_pStack[top];
    if (dst->type & 0x08000000u)
    {
        SqRefObj* ref = dst->pRef;
        *dst = obj;
        if (--ref->m_nRefCount == 0)
            ref->vtbl->Release(ref);
    }
    else
    {
        *dst = obj;
    }
}

static FORCEINLINE s32 SqEpilogue(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (ss->m_nError == 0)
        return ret;
    Sq_RaiseError_141055b50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void* FindHashEntry(u64 key)
{
    HashSlot* table = reinterpret_cast<HashSlot*>(g_HashBase_16723fb30 + 0x1000);
    u32 idx = static_cast<u32>(key) & 0x3FFFFu;
    for (;;)
    {
        u64 k = table[idx].key;
        if (k == key)
            return table[idx].val;
        if (k == 0)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}

static FORCEINLINE int VsnPrintf(char* buf, size_t maxLen, const char* fmt, va_list ap)
{
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    int n = sub_1411abf48(*opts | 1, buf, maxLen, fmt, nullptr, ap);
    return (n < 0) ? -1 : n;
}

} // namespace AgW2iSrvTwinsA

using namespace AgW2iSrvTwinsA;

extern "C" {

// @decomp va=0x140e51c10 size=355 status=cleaned symbol=Script_CallWithStr_140E51C10
DECOMP_NOINLINE void Script_CallWithStr_140E51C10(const char* str)
{
    ScriptNumeric::VM* vm = g_pScript_14d4ea680->vm;
    PushScriptVal(vm, g_pTarget_141729a48);
    PushScriptGlobal(vm, g_Key_142348b20);
    PushString_141061b50(vm, str, -1);
    Call_141055f90(g_pScript_14d4ea680, 2, false);
    PopScriptVal(vm);
}

// @decomp va=0x140c89d40 size=222 status=cleaned symbol=SqQueryKeyInt_140C89D40
DECOMP_NOINLINE s32 SqQueryKeyInt_140C89D40(SQVM* vm)
{
    const char* name = static_cast<const char*>(vm->m_pStackBase[1].pVal) + 0x40;
    u32 id;
    s32 val;
    if (!CheckKey_140c197b0(name, &id))
    {
        val = 0;
    }
    else
    {
        s32 out = 0;
        QueryKey_140c18ea0(g_KeyMgr_1695075e8, name, id, &out);
        val = out;
    }
    SqObj obj;
    obj.type = 0x5000002u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.nVal = val;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x140e5aea0 size=198 status=cleaned symbol=CEntityFactory_140E5AEA0
DECOMP_NOINLINE void* CEntityFactory_140E5AEA0(void*, void* name)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    u8* raw = static_cast<u8*>(g_pMemAlloc_14d40b538->Alloc(0x7ef0));
    FactoryMemset_14119ffd0(raw, 0, 0x7ef0);
    u8* ent = raw ? SrvEntCtor_140db6410(raw) : nullptr;
    if (!SrvEntInit_140ce4cd0(ent, name))
    {
        if (ent)
        {
            SrvEntDtor_140db7dc0(ent);
            if (!g_pMemAlloc_14d40b538)
                g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538->Free(ent);
            return nullptr;
        }
    }
    if (!ent)
    {
        _ReadWriteBarrier();
        return nullptr;
    }
    return ent + 0x40;
}

// @decomp va=0x140c3bd00 size=131 status=cleaned symbol=Script_DispatchPair_140C3BD00
DECOMP_NOINLINE void Script_DispatchPair_140C3BD00(u8* self, u8* other)
{
    if (*reinterpret_cast<s32*>(self + 0xcb8) != 0x1000001)
    {
        void* otherInst = GetScriptInst_140b5eb70(other);
        void* selfInst = GetScriptInst_140b5eb70(self);
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[0].object = selfInst;
        args[1].object = otherInst;
        Script_CallEvent_141055bf0(g_pScript_14d4ea680, self + 0xcb8, args, 2, nullptr, nullptr);
    }
}

// @decomp va=0x140c8df20 size=126 status=cleaned symbol=HashLookup_140C8DF20
DECOMP_NOINLINE u64 HashLookup_140C8DF20(u64 self, u64 key, u32 subKey)
{
    sub_140fb39c0(FindHashEntry(key), subKey, 8u, &self);
    return self;
}

// @decomp va=0x140e38e30 size=124 status=cleaned symbol=FormatMsg_140E38E30
DECOMP_NOINLINE const char* FormatMsg_140E38E30(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = VsnPrintf(g_buf_16a3370f0, sizeof(g_buf_16a3370f0), fmt, args);
    va_end(args);
    if (static_cast<u32>(n) > 0x3FFu)
        g_buf_16a3370f0[0x3FF] = '\0';
    return g_buf_16a3370f0;
}

// @decomp va=0x140c680d0 size=79 status=cleaned symbol=Player_CheckSlotMode_140C680D0
DECOMP_NOINLINE bool Player_CheckSlotMode_140C680D0(PlayerEnt* self)
{
    if (self && self->vtbl->CheckActive(self))
    {
        s32 mode = g_pSlotTable_165e4b850[self->m_nSlot].m_nMode;
        if (static_cast<u32>(mode - 9) <= 1)
            return true;
    }
    return false;
}

// @decomp va=0x140c68590 size=50 status=cleaned symbol=FillSpaces_140C68590
DECOMP_NOINLINE char* FillSpaces_140C68590(s32 count)
{
    s32 n = count * 2;
    s32 i = 0;
    for (; i < n && i < 127; ++i)
        g_spaces_16a315c50[i] = ' ';
    g_spaces_16a315c50[i] = '\0';
    return g_spaces_16a315c50;
}

// @decomp va=0x140c8db80 size=113 status=cleaned symbol=UtlList_RemoveAll_140C8DB80
DECOMP_NOINLINE void UtlList_RemoveAll_140C8DB80(UtlList8* self)
{
    if (self->m_nMaxAlloc == 0xffff)
        return;
    u16 i = self->m_nHead;
    while (i != 0xffff)
    {
        u16 next = self->m_pMem[i].next;
        UtlListNode8& elem = self->m_pMem[i];
        elem.prev = i;
        elem.next = (next == 0xffff) ? self->m_nFirstFree : next;
        i = next;
    }
    if (self->m_nHead != 0xffff)
        self->m_nFirstFree = self->m_nHead;
    self->m_nHead = 0xffff;
    self->m_nTail = 0xffff;
    self->m_nCount = 0;
}

} // extern "C"
