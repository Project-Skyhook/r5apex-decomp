// Client entity turbo batch 4 (Wave 8) — zero-XMM integer/pointer helpers
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T4_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8* m_pPrev;
    u8* m_pNext;
};
static_assert(sizeof(T4_EntInfo) == 0x20, "T4_EntInfo");

struct T4_HandlePair
{
    u32 handle;
    s32 idx;
};

struct T4_LinkNode
{
    u8 pad0[0x30];
    s32 slot;
    u32 pad1;
};
static_assert(sizeof(T4_LinkNode) == 0x38, "T4_LinkNode");

struct T4_ChildList
{
    u32 pad0;
    T4_HandlePair items[16];
    s32 count;
};

struct T4_HashBucket
{
    void** data;
    u8 pad[0x10];
    s32 count;
    s32 pad2;
};
static_assert(sizeof(T4_HashBucket) == 0x20, "T4_HashBucket");

struct T4_PoolBucket
{
    u32 pad0[3];
    u32 head;
    u32 tail;
    u32 commit;
};

struct T4_MemSlot
{
    u8 pad[0x240];
};
static_assert(sizeof(T4_MemSlot) == 0x240, "T4_MemSlot");

struct T4_CmdArgs
{
    u32 pad;
    s32 argc;
    u8 pad2[0x408];
    const char* argv[1];
};

struct T4_ConVarPair
{
    u8* pRef;
    u8* pBase;
};

struct T4_EntityLink
{
    u8** ppObj;
    u8 pad[0x10];
    T4_EntityLink* next;
};

struct T4_TblEntry
{
    u8 pad[0x10];
    u8 type;
    u8 flags;
    u8 pad2[0x0e];
};
static_assert(sizeof(T4_TblEntry) == 0x20, "T4_TblEntry");

struct T4_SettingSlot
{
    u64 key;
    u64 pad;
    void** val;
    u64 pad2;
};
static_assert(sizeof(T4_SettingSlot) == 0x20, "T4_SettingSlot");

struct T4_GlobalState
{
    u8* pHead;
    u8* pTail;
    void* pExtra;
    u8 bActive;
    u8 pad[3];
    u32 evt1;
    u32 evt2;
    u8 pad2[0x10020];
    u8 slots[1];
};

extern T4_EntInfo g_T4_EntList[];
extern T4_LinkNode g_T4_Links[];
extern s32 g_nT4_87F_Count;
extern u32* g_pT4_87F_Arr;
extern void* g_pT4_87F_Ctx;
extern void* g_pT4_87F_VM;

extern u32 (*g_pT4_HashFn)(void*);
extern bool (*g_pT4_EqFn)(void*, void*);
extern u8 g_bT4_HashPow2;
extern s32 g_nT4_HashBuckets;
extern u32 g_nT4_HashMask;
extern T4_HashBucket* g_pT4_HashTbl;
extern const char g_szT4_Empty[];

extern u8 g_T4_PoolNodes[];
extern u8 g_T4_PoolBase[];
extern s32 g_nT4_PoolFreeHead;
extern u8 g_T4_PoolCS[];
extern "C" __declspec(dllimport) void T4_Lock(void*);
extern "C" __declspec(dllimport) void T4_Unlock(void*);

extern u8 g_T4_8E4_Src[];
extern s32 g_nT4_83B_CountA;
extern void** g_pT4_83B_ArrA;
extern s32 g_nT4_83B_CountB;
extern void** g_pT4_83B_ArrB;
extern u8 g_T4_83B_KeyA[];
extern u8 g_T4_83B_KeyB[];

extern u8 g_T4_911_Bits[];
extern void* g_pT4_911_Owner;

extern u8 g_T4_925_DefaultBase[];
extern u8 g_T4_925_DefaultRef[];
extern void* g_pT4_925_CVar;
extern u8 g_bT4_925_Flag;

extern u8 g_T4_8B2_Head[];
extern T4_TblEntry g_T4_8EA_Tbl[];
extern void* g_pT4_8EA_Mat;
extern void* g_pT4_8EA_Other;
extern void* g_pT4_87F_Loc;
extern void* g_pT4_787_Engine;
extern void* g_pT4_787_HUD;
extern void* g_pT4_787_Entity;
extern void* g_pT4_922_Svc;
extern void* g_pT4_786_AppA;
extern void* g_pT4_786_AppB;
extern void* g_pT4_786_Mgr;
extern void* g_pT4_924_State;
extern void* g_pT4_924_AppA;
extern void* g_pT4_924_AppB;
extern u8 g_T4_924_Name[];
extern char g_szT4_789_Buf[];
extern void* g_pT4_8CE_Mgr;
extern T4_SettingSlot g_T4_8B3_Table[];
extern const char* g_pT4_8B3_TypeStr;
extern T4_GlobalState g_T4_8AD_State;
extern "C" __declspec(dllimport) void T4_EnterCS(void*);
extern "C" __declspec(dllimport) void T4_LeaveCS(void*);

extern "C" void T4_88A9C0(u8* ent);
extern "C" void T4_88A1B0(u8* ent, T4_LinkNode* node, u32* pOutA, u32* pOutB, bool flag);
extern "C" void* T4_7D9330(u8* ent);
extern "C" void T4_1055BF0(void* vm, void* ctx, void* arg, s32 n);
extern "C" void* T4_8FF8F0(void* tbl, u32* pHash, u64 key);
extern "C" u32 T4_46CB70(u64 key);
extern "C" u32 T4_46CC50(u64 key);
extern "C" void* T4_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" s32 T4_11ADD80(const char* s);
extern "C" void T4_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" void T4_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" u64 T4_47BD30(void* ctx, const char* s);
extern "C" void T4_5B9410(const char* s);
extern "C" const char* T4_68DB80(void* ctx, s32 id);
extern "C" bool T4_7F77A0(void* ent, void* b, void* c, void* d);
extern "C" void T4_7A67D0(void* hud, void* ent, void* u0, void* u1, s32 pad, s32 a, s32 b, s32 c);
extern "C" void T4_7D91B0(u8* ent);
extern "C" void T4_220BF0(void* out, void* buf);
extern "C" void* T4_98E380(void* mgr, void* p);
extern "C" void T4_949A90(void);
extern "C" void T4_94AF70(void* p);
extern "C" void T4_Warning(const char* fmt, ...);
extern "C" u64 T4_FB3590(const char* s);
extern "C" u8* T4_FB3E00(void* schema, const char* name);
extern "C" const char* T4_8FEF80(void* val, u64 h);
extern "C" void T4_45BF20(u32 h, s32 a, s32 b);

static inline u8* T4_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T4_EntInfo* e = &g_T4_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}














// @decomp va=0x1408b2940 symbol=T4_8B2940 status=cleaned name=sub_1408b2940 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T4_8B2940(void)
{
    typedef s32 (__fastcall* IdxFn)(void*, s32);
    typedef u8* (__fastcall* GetFn)(void*);
    s32 idx = (*(IdxFn*)(*(u8**)g_pT4_787_Engine + 0x130))(g_pT4_787_Engine, 0);
    if (idx <= 0)
        return nullptr;
    u8* slot = g_T4_EntList[idx].m_pEntity;
    if (slot)
    {
        u8* ent = (*(GetFn*)(*(u8**)slot + 0x30))(slot);
        if (ent)
        {
            if (!*(u64*)(ent + 0x80))
            {
                T4_7D91B0(ent);
                if (!*(u64*)(ent + 0x80))
                    return nullptr;
            }
            return ent;
        }
    }
    return nullptr;
}

// @decomp va=0x1409224b0 symbol=T4_9224B0 status=cleaned name=sub_1409224b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T4_9224B0(void* self, void* a, void* b, s32 c, void* d, void* out)
{
    typedef void* (__fastcall* GetFn)(void*);
    typedef void (__fastcall* FmtFn)(void*, void*, void*, void*, s32, void*, void*);
    char buf[0x180];
    void* p = (*(GetFn*)(*(u8**)self + 0x10))(self);
    (*(FmtFn*)(*(u8**)g_pT4_922_Svc + 0x40))(g_pT4_922_Svc, p, a, b, c, d, buf);
    T4_220BF0(out, buf);
}



// @decomp va=0x140924cc0 symbol=T4_924CC0 status=cleaned name=CGameUI::TransitionToMainMenuFromLoadingProgress subsys=client_entities
extern "C" DECOMP_NOINLINE void T4_924CC0(void)
{
    typedef void* (__fastcall* GetFn)(void*, s64);
    typedef void* (__fastcall* FindFn)(void*, void*, void*);
    T4_949A90();
    s64 id = *(s64*)((u8*)g_pT4_924_State + 0x318);
    if (id == -1)
        return;
    void* root = (*(GetFn*)(*(u8**)g_pT4_924_AppA + 0x98))(g_pT4_924_AppA, id);
    if (!root)
        return;
    void* panel = (*(FindFn*)(*(u8**)g_pT4_924_AppB + 0x270))(g_pT4_924_AppB, root, g_T4_924_Name);
    if (panel)
        T4_94AF70(panel);
}

// @decomp va=0x140789660 symbol=T4_789660 status=cleaned name=sub_140789660 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* T4_789660(void)
{
    typedef const char* (__fastcall* StrFn)(void*);
    typedef s32 (__fastcall* IntFn)(void*);
    const char* name = (*(StrFn*)(*(u8**)g_pT4_787_Engine + 0xa48))(g_pT4_787_Engine);
    if ((*(IntFn*)(*(u8**)g_pT4_787_Engine + 0x5f0))(g_pT4_787_Engine))
    {
        T4_47CBE0(g_szT4_789_Buf, 0x40, "*mm* %s", name);
        return g_szT4_789_Buf;
    }
    return name;
}



