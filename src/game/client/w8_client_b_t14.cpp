// Client entity turbo batch 14 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <stdlib.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T14_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T14_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T14_VM
{
    u8 pad[0x58];
    T14_SQObj* m_pArgs;
    T14_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackTop;
    u8 pad3[0xc];
    T14_SQObj* m_pStack;
};

struct T14_SettingsBlock
{
    u8 pad0[0x08];
    u8* data;
    void* tbl;
    void* netObj;
    u8 isLocal;
};

struct T14_KeyVal
{
    u8 pad0[0x03];
    u8 keyHigh;
    u8 pad1[0x04];
    const char* sVal;
    void* pVal;
    union { s32 iVal; float fVal; };
    u8 pad2[0x0c];
    s8 dataType;
    u8 pad3[0x01];
    u16 keyLow;
    u8 pad4[0x04];
    T14_KeyVal* next;
    T14_KeyVal* sub;
};

struct T14_StrTable { u8 pad[0x2438]; s16 id; u16 base; u16 count; u16 pad2; };
struct T14_GroupEntry
{
    u8 pad0[0x08];
    s32 type;
};
struct T14_GroupList
{
    s32 count;
    s32 pad;
    T14_GroupEntry* entries;
};

struct T14_SlotRec
{
    s32 flags;
    u32 pad0;
    void* obj;
    u32 pad1;
    u16 flags2;
    s16 type;
};
static_assert(sizeof(T14_SlotRec) == 0x18, "T14_SlotRec");

// Globals
extern const char g_szT14_Empty[];
extern const char* g_pszT14_TypeBool;
extern const char* g_pszT14_TypeStr67;
extern const char* g_pszT14_TypeStr5;
extern T14_GroupList* g_pT14_8F3_List;
extern void* g_pT14_SymTbl;
extern u16 g_T14_8EA_Tbl[];
extern s32 g_nT14_782_Count;
extern u8 g_T14_782_Arr[];
extern void* g_pT14_CtxA;
extern void* g_pT14_MenuType;
extern void* g_pT14_Engine;
extern const char** g_pT14_ModStrs;
extern void* g_pT14_EntMgr;
extern s32 g_nT14_8EF_Count;
extern u8** g_pT14_8EF_Arr;

// Extern functions
extern "C" T14_SettingsBlock* T14_C47410(T14_VM* v);
extern "C" u8* T14_FB3E00(void* tbl, const char* name);
extern "C" void T14_9EF160(void* netObj, u32 off, u32 size, void* buf);
extern "C" void T14_Warning(const char* fmt, ...);
extern "C" void T14_1061CD0(T14_VM* v, s32 val);
extern "C" void T14_1061B50(T14_VM* v, const char* s, s32 len);
extern "C" void T14_1061A50(T14_VM* v, const char* s, s32 len);
extern "C" void T14_1061C70(T14_VM* v, s32 val);
extern "C" void T14_SQThrow(void* err, T14_VM* v);
extern "C" void T14_109AED0(T14_VM* v, u32* type, T14_SQObj* out);
extern "C" void T14_10833A0(T14_VM* v, const char* fmt, ...);
extern "C" s32 T14_841F60(T14_GroupList* list, s32 a, const char* name);
extern "C" void T14_A4DE10(u8* self, const char* name);
extern "C" void T14_4AD440(u8* self, T14_KeyVal* kv);
extern "C" const char* T14_474AE0(T14_KeyVal* kv, const char* name, const char* def);
extern "C" T14_KeyVal* T14_4744E0(T14_KeyVal* kv, const char* name, bool create);
extern "C" void T14_B34440(void* gc, void* obj);
extern "C" void T14_117FCF0(void* p, u64 size);
extern "C" s32 T14_466D30(const char* a, const char* b);
extern "C" const char* T14_47C440(const char* s, const char* sub);
extern "C" void* T14_7861B0(T14_SQObj* obj);
extern "C" void T14_786680(void* menu);
extern "C" void* T14_C44B60(void);
extern "C" void* T14_8E3B70(const char* name);
extern "C" void T14_10570A0(void* vm, T14_SQObj* out, bool flag);
extern "C" void T14_1056C70(void* vm, void* tbl, const char* str);
extern "C" void T14_1062040(T14_VM* v, s32 n);
extern "C" T14_SQObj* T14_7D9330(u8* ent);
extern "C" void T14_1065150(T14_VM* v, T14_SQObj* obj);
extern "C" void T14_10621F0(T14_VM* v, s32 idx);

static __forceinline s32 T14_SQRet(T14_VM* v, s32 ok)
{
    T14_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    T14_SQThrow(sh->m_pErr, v);
    return -1;
}


static __forceinline const char* T14_ReadStr(T14_SettingsBlock* blk, const char* name, bool allow67)
{
    u8* desc = T14_FB3E00(blk->tbl, name);
    if (!desc)
    {
        T14_Warning("Setting \"%s\" does not exist in this settings block", name);
        return g_szT14_Empty;
    }
    u16 type = *(u16*)desc;
    u32 off = *(u32*)(desc + 4) & 0xffffffu;
    bool ok = allow67 ? ((u16)(type - 6) <= 1) : (type == 5);
    if (!ok)
    {
        T14_Warning("Setting \"%s\" is not of type %s", name, allow67 ? g_pszT14_TypeStr67 : g_pszT14_TypeStr5);
        return g_szT14_Empty;
    }
    const char** p = (const char**)(blk->data + off);
    if (blk->isLocal)
        return *p;
    const char* tmp = *p;
    T14_9EF160(blk->netObj, off, 8, &tmp);
    return tmp;
}






// @decomp va=0x140926060 symbol=T14_926060 status=cleaned name=URLButton_vfunc95 subsys=client_entities
extern "C" DECOMP_NOINLINE void T14_926060(u8* self, T14_KeyVal* kv)
{
    typedef void (__fastcall* CmdFn)(void*, const char*);
    typedef void (__fastcall* SelFn)(void*, bool);
    T14_4AD440(self, kv);
    const char* cmd = T14_474AE0(kv, "command", g_szT14_Empty);
    if (*cmd)
        (*(CmdFn*)(*(u8**)self + 0x958))(self, cmd);
    T14_KeyVal* entry = T14_4744E0(kv, "selected", false);
    if (entry)
    {
        s32 val;
        switch (entry->dataType)
        {
        case 1: val = atoi(entry->sVal); break;
        case 3: val = (s32)entry->fVal; break;
        case 5: val = (s32)_wtoi((const wchar_t*)entry->pVal); break;
        case 7: val = 0; goto set_sel;
        default: val = entry->iVal; break;
        }
        if (val == -1)
            return;
    set_sel:
        (*(SelFn*)(*(u8**)self + 0x8f0))(self, val != 0);
        self[0x33c] = 1;
    }
}





