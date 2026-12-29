// Client entity turbo batch 13 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <ctype.h>
#include <intrin.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T13_MemAlloc;
struct T13_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T13_EntInfo) == 0x20, "T13_EntInfo");

struct T13_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T13_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T13_VM
{
    u8 pad[0x54];
    s32 m_nStackBase;
    T13_SQObj* m_pArgs;
    T13_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackTop;
    u8 pad3[0xc];
    T13_SQObj* m_pStack;
};

struct T13_Globals { u8 pad[0x10]; s32 curtime; };
struct T13_EventRec
{
    s32 id;
    s32 flags;
    s16 sym;
    s16 ref;
};
static_assert(sizeof(T13_EventRec) == 0x0c, "T13_EventRec");

struct T13_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T13_KeyVal
{
    u8 pad0[0x03];
    u8 keyHigh;
    u8 pad1[0x04];
    s32 iVal;
    u8 pad2[0x04];
    union { const char* sVal; void* pVal; };
    s32 val;
    u8 pad3[0x0c];
    s8 dataType;
    u8 pad4[0x01];
    u16 keyLow;
    u8 pad5[0x04];
    T13_KeyVal* next;
    T13_KeyVal* sub;
};

struct T13_SlotEntry
{
    u8 pad[0x4a];
    u16 val;
};
static_assert(sizeof(T13_SlotEntry) == 0x4c, "T13_SlotEntry");

struct T13_Dict
{
    void* mem;
    T13_SlotEntry* entries;
    u16 cap;
    u8 pad[0x14];
    u16 maxIdx;
};

struct T13_BufStr
{
    u8* data;
    s64 cap;
    s64 grow;
    s64 get;
    s64 put;
    u8 flags;
    u8 flags2;
    u8 pad[6];
    s64 maxPut;
    s64 offset;
    bool (__fastcall* growFn)(T13_BufStr*, s64);
};

// Globals
extern void* g_pT13_78D_Key;
extern u8 g_T13_78D_Arr[];
extern u32 g_nT13_912_Cnt;
extern void* g_pT13_912_Buf;
extern u32 g_nT13_912_Handle;
extern u8 g_T13_912_Slots[];
extern s32 g_nT13_896_Depth;
extern T13_MemAlloc* g_pT13_MemAlloc;
extern void* g_pT13_788_A;
extern void* g_pT13_788_B;
extern u32 g_nT13_MainThread;
extern s32 g_nT13_TlsIdx[];
extern void* g_pT13_TlsArr[];
extern void* g_pT13_CtxA;
extern void* g_pT13_CtxB;
extern void* g_pT13_Slots[];
extern u8* g_pT13_AiSettings;
extern const char g_szT13_Empty[];
extern T13_Globals* g_pT13_Globals;
extern void* g_pT13_CbA;
extern void* g_pT13_CbB;
extern void* g_pT13_8AE_Vtbl;
extern T13_EntInfo g_T13_EntList[];
extern u8 g_T13_8AE_Global[];
extern void* g_pT13_FS;
extern T13_BufStr g_T13_Buf;
extern void* g_pT13_Trace;
extern T13_ConVar* g_pT13_TraceCvar;
extern s32 g_nT13_TraceType;
extern u8 g_T13_ZeroVec[];
extern u8 g_T13_ZeroAng[];
extern void* g_pT13_UiCb0;
extern void* g_pT13_UiCb1;
extern void* g_pT13_UiCb2;
extern void* g_pT13_UiVM;
extern u8 g_bT13_UiFlag;
extern void* g_pT13_MenuMgr;
extern void* g_pT13_8F4_CS;
extern T13_Dict g_T13_DictA;
extern T13_Dict g_T13_DictB;
extern u8 g_T13_93A_KeyA[];
extern u8 g_T13_93A_KeyB[];
extern void* g_pT13_EvtTbl;
extern T13_EventRec* g_pT13_EvtArr;
extern s32 g_nT13_EvtCnt;
extern s32 g_nT13_MaxEvtId;
extern void* g_pT13_SymTbl;

// Extern functions
extern "C" u64 T13_47C4B0(void* p);
extern "C" s32 T13_31C730(void* a, u64 b, void* key);
extern "C" void T13_912E80(void* buf);
extern "C" void T13_45B310(void);
extern "C" void T13_45BF20(u32 h, s32 a, s64 b);
extern "C" T13_MemAlloc* T13_462930();
extern "C" void* T13_88E6E0(void* obj);
extern "C" void T13_88E9C0(void* obj);
extern "C" void T13_7D57A0(void* obj, void* arg);
extern "C" void* T13_7861B0(void* obj);
extern "C" u8 T13_3684F0(s32 a, s32 b);
extern "C" void T13_948BB0(void* ctrl, const char* s);
extern "C" void T13_9AD2F0(void* obj);
extern "C" const char* T13_7DC230(void* self);
extern "C" void T13_Warning(const char* fmt, ...);
extern "C" void T13_7D91B0(void* self);
extern "C" __declspec(dllimport) u32 T13_GetCurrentThreadId();
extern "C" bool T13_7832D0(s32 id);
extern "C" void T13_7840A0(T13_VM* v, void* list, void* cb, bool flag, const char* fmt, s32 id);
extern "C" s32 T13_9C6CE0(const char* name);
extern "C" T13_KeyVal* T13_4744E0(void* kv, const char* name, bool create);
extern "C" const char* T13_474AE0(void* kv, const char* name, const char* def);
extern "C" void T13_4A70D0(void* self, const char* cmd);
extern "C" void T13_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" const char* T13_11C1878(const char* s);
extern "C" bool T13_5BDC20(const char* s);
extern "C" void T13_7C31C0(u8* self);
extern "C" void* T13_7D9330(u8* self);
extern "C" void T13_1055BF0(void* vm, void* cb, T13_SQObj* args, s32 n, void* ret, void* extra);
extern "C" void T13_8AE380(u8* self);
extern "C" void T13_8FE730(void* vec);
extern "C" s32 T13_7842F0(T13_VM* v, void* list, void* cb);
extern "C" void T13_4ACF90(u8* self, T13_KeyVal* kv);
extern "C" void T13_474FD0(T13_KeyVal* kv, const char* val);
extern "C" s32 T13_C95E10(void* tbl, const char* name);
extern "C" s32 T13_842EA0(T13_EventRec** arr);
extern "C" s16 T13_1B4CB0(void* tbl, const char* name, s32* slot);
extern "C" void T13_1D1EB0(void* ray, void* a, void* b);
extern "C" void T13_5A9CA0(void* tr, void* b);
extern "C" void T13_1063280(T13_VM* v, s32 id);
extern "C" void T13_8B47C0(T13_VM* v, void* tr);
extern "C" void T13_SQThrow(void* err, T13_VM* v);
extern "C" void T13_61AE90(u8* self, u8* other, s32 a, s32 b);
extern "C" void T13_61F270(u8* self, void* v);
extern "C" void T13_61F2E0(u8* self, void* v);
extern "C" void T13_9247F0(u8* self, const char* a, const char* b);
extern "C" void T13_92B8C0(void* mgr);
extern "C" void T13_92BF40(void* mgr, bool b, void* c, void* d);
extern "C" void T13_924D30(void);
extern "C" bool T13_8CACE0(T13_VM* v, s32 idx, u16* out);
extern "C" __declspec(dllimport) void T13_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T13_LeaveCS(void* cs);
extern "C" u16 T13_2A6480(T13_Dict* d, u16* key);
extern "C" u16* T13_2A6900(T13_Dict* d, u32 idx);
extern "C" void T13_1061C70(T13_VM* v, s32 val);
extern "C" void* T13_4C4E20(u8* self, const char* cmd);
extern "C" void* T13_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" const char* T13_93D530(void* menu, const char* name);
extern "C" void T13_93BA40(void* menu, void* owner, const char* text);
extern "C" void T13_93BD40(void* menu, void* owner);
extern "C" void T13_93AB20(u8* self, const char* cmd);
extern "C" s32 T13_1064850(T13_VM* v, s32 idx);
extern "C" void T13_1061B50(T13_VM* v, const char* s, s32 len);

static inline void* T13_GetCtx()
{
    u32 tid = T13_GetCurrentThreadId();
    s32 which = (tid != g_nT13_MainThread) ? 1 : 0;
    s32 slot = g_nT13_TlsIdx[which];
    void* ctx = slot ? g_pT13_TlsArr[(which << 9) + slot] : nullptr;
    if (!ctx)
        ctx = which ? g_pT13_CtxB : g_pT13_CtxA;
    return ctx;
}

static inline void T13_WarnMaybe(T13_VM* v, const char* msg)
{
    (void)v;
    T13_Warning(msg);
}

static inline s32 T13_SQRet(T13_VM* v, s32 ok)
{
    T13_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    T13_SQThrow(sh->m_pErr, v);
    return -1;
}





// @decomp va=0x1407d9330 symbol=T13_7D9330 status=cleaned name=C_BaseEntity__GetScriptInstance subsys=client_entities
extern "C" DECOMP_NOINLINE void* T13_7D9330(u8* self)
{
    typedef const char* (__fastcall* NameFn)(void*);
    if (!self[0x90])
    {
        s32 idx = *(s32*)(self + 0x38);
        const char* name = (*(NameFn*)(*(u8**)self + 0x450))(self);
        T13_Warning("Ent %i (%s - %s) on the client has no script handle (projectile entity), but something is trying to find it!", idx, T13_7DC230(self), name);
        return nullptr;
    }
    void* inst = *(void**)(self + 0x80);
    if (!inst)
    {
        T13_7D91B0(self);
        inst = *(void**)(self + 0x80);
        if (!inst)
        {
            const char* name = (*(NameFn*)(*(u8**)self + 0x450))(self);
            T13_Warning("Failed to CreateScriptInstance for %s:%s.  Check log for script errors in the class's constructor.\n", T13_7DC230(self), name);
            return *(void**)(self + 0x80);
        }
    }
    return inst;
}


// @decomp va=0x1408b3a50 symbol=T13_8B3A50 status=cleaned name=sub_1408b3a50 subsys=client_entities
extern "C" DECOMP_NOINLINE const char** T13_8B3A50(const char** out, const char* setting, const char* key)
{
    s32 idx = T13_9C6CE0(setting);
    if (idx < 0)
    {
        T13_Warning("Invalid setting '%s'", setting);
        *out = g_szT13_Empty;
        return out;
    }
    void* kv = *(void**)(g_pT13_AiSettings + (s64)idx * 0x1ac8 + 0x1ac0);
    if (!kv)
    {
        T13_Warning("AI setting not loaded for '%s'", setting);
        *out = g_szT13_Empty;
        return out;
    }
    T13_KeyVal* entry = T13_4744E0(kv, key, false);
    if (!entry)
    {
        *out = g_szT13_Empty;
        return out;
    }
    if (entry->dataType != 1)
    {
        T13_Warning("AI settings value not valid asset for key %s for '%s'", key, setting);
        *out = g_szT13_Empty;
        return out;
    }
    *out = T13_474AE0(entry, nullptr, g_szT13_Empty);
    return out;
}







// @decomp va=0x1407bea50 symbol=T13_7BEA50 status=cleaned name=sub_1407bea50 subsys=client_entities
extern "C" DECOMP_NOINLINE const char** T13_7BEA50(u8* self, const char** out, const char* key)
{
    void* kv = *(void**)(g_pT13_AiSettings + (s64)*(s32*)(self + 0x1a34) * 0x1ac8 + 0x1ac0);
    if (!kv)
    {
        s32 idx = *(s32*)(self + 0x38);
        T13_Warning("AI setting not set for '%s' %d", T13_7DC230(self), idx);
        *out = g_szT13_Empty;
        return out;
    }
    T13_KeyVal* entry = T13_4744E0(kv, key, false);
    if (!entry)
    {
        *out = g_szT13_Empty;
        return out;
    }
    if (entry->dataType != 1)
    {
        s32 idx = *(s32*)(self + 0x38);
        T13_Warning("AI settings value not valid asset for key %s for '%s' %d", key, T13_7DC230(self), idx);
        *out = g_szT13_Empty;
        return out;
    }
    *out = T13_474AE0(entry, nullptr, g_szT13_Empty);
    return out;
}




// @decomp va=0x1408710d0 symbol=T13_8710D0 status=cleaned name=sub_1408710d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T13_8710D0(u8* self, u8* target)
{
    typedef bool (__fastcall* Fn)(void*);
    if (!*(s32*)(self + 0x4098))
    {
        T13_Warning("Player (%s) not currently skydiving", T13_7DC230(self));
        return;
    }
    if (!target)
    {
        T13_Warning("No entity given to follow");
        return;
    }
    if (!(*(Fn*)(*(u8**)target + 0x4b8))(target))
    {
        T13_Warning("Given entity to follow is not a player (%s)", T13_7DC230(target));
        return;
    }
    T13_61AE90(self, target, 0, 0);
    T13_61F270(self, g_T13_ZeroVec);
    T13_61F2E0(self, g_T13_ZeroAng);
    self[0x40d8] = 1;
}

// @decomp va=0x1409245a0 symbol=T13_9245A0 status=cleaned name=CGameUI_OnLevelLoadingFinished subsys=client_entities
extern "C" DECOMP_NOINLINE void T13_9245A0(u8* self, bool bError, void* pA, void* pB)
{
    T13_9247F0(self, g_szT13_Empty, g_szT13_Empty);
    if (g_pT13_UiCb0)
    {
        struct T13_SqVal { union { u8 b; u64 u; }; u32 pad; u32 type; };
        T13_SqVal arg;
        arg.u = 0;
        arg.b = bError;
        arg.type = 0x60000u;
        T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb0, (T13_SQObj*)&arg, 1, nullptr, nullptr);
    }
    if (bError)
    {
        void* mgr = g_pT13_MenuMgr;
        if (!g_bT13_UiFlag)
        {
            if (g_pT13_UiCb1)
                T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb1, nullptr, 0, nullptr, nullptr);
            if (!g_bT13_UiFlag && g_pT13_UiCb2)
                T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb2, nullptr, 0, nullptr, nullptr);
        }
        T13_92B8C0(mgr);
    }
    T13_92BF40(g_pT13_MenuMgr, bError, pA, pB);
    T13_924D30();
    self[0x19c] = 0;
}

static __forceinline s32 T13_DictLookup(T13_VM* v, T13_Dict* dict)
{
    u16 key = 0;
    if (!T13_8CACE0(v, 2, &key))
        return T13_SQRet(v, -1);
    T13_EnterCS(g_pT13_8F4_CS);
    u16 val = 0;
    u16 idx = T13_2A6480(dict, &key);
    if (idx < dict->cap && idx <= dict->maxIdx && *T13_2A6900(dict, idx) != idx)
        val = dict->entries[idx].val;
    T13_1061C70(v, val);
    T13_LeaveCS(g_pT13_8F4_CS);
    return T13_SQRet(v, 1);
}




