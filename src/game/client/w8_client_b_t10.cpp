// Client entity turbo batch 10 (Wave 8) — zero-XMM helpers
#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T10_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T10_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T10_VM
{
    u8 pad[0x58];
    T10_SQObj* m_pArgs;
    T10_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T10_SQObj* m_pStack;
};

struct T10_BufSlot
{
    char text[0x100];
    s32 flags;
};
static_assert(sizeof(T10_BufSlot) == 0x104, "T10_BufSlot");

struct T10_Chunk
{
    T10_Chunk* next;
    u32 cap;
    u32 cur;
    u8 data[1];
};

struct T10_FieldDef
{
    T10_FieldDef* next;
    const char* name;
    const char* typeName;
    u8 pad[0x10];
};

struct T10_StructDef
{
    T10_StructDef* next;
    u8 pad[0x10];
    const char* name;
    T10_FieldDef* fields;
    s32 id;
    u32 pad2;
};

struct T10_UtlVec
{
    u8* m_pData;
    s64 m_nAllocated;
    s64 m_nGrowSize;
    s32 m_nCount;
    u32 pad;
};

struct T10_Item32 { u8 data[0x20]; };
struct T10_Item16 { u64 a; s32 b; u32 pad; };

struct T10_AllocVtbl { void* (*Alloc)(void*, s64); void* (*Alloc2)(void*, s64); void* (*Pad)(void*); void* (*Realloc)(void*, void*, s64); };
struct T10_Alloc { T10_AllocVtbl* vtbl; };

extern u8 g_T10_Lock_8F4[];
extern u32 g_T10_Bits_8F4[];
extern u8 g_T10_Lock_7AB[];
extern s32 g_nT10_7AE_Mode;
extern void* g_pT10_7AE_Svc;
extern u8 g_T10_7AE_Cls[];
extern u8 g_T10_7AE_Iid[];
extern s32 g_nT10_7AE_Head;
extern s32 g_nT10_7AE_Tail;
extern s32 g_nT10_7AE_Extra;
extern T10_BufSlot g_T10_7AE_Ring[];
extern void* g_T10_Topos[];
extern T10_Chunk* g_pT10_TopChunk;
extern T10_Alloc* g_pT10_TopoAlloc;
extern s32 g_nT10_TopoChunkSz;
extern T10_StructDef* g_T10_Structs[];
extern u32 g_nT10_MainThreadId;
extern void* g_T10_ThreadCtxA[];
extern void* g_T10_ThreadCtxB[];
extern void* g_pT10_VMMain;
extern void* g_pT10_VMOther;
extern T10_Alloc* g_pT10_Alloc;
extern void* g_pT10_TraceVtbl;
extern void* g_pT10_TraceHelper;
extern void* g_pT10_88A_Vtbl0;
extern void* g_pT10_88A_Vtbl1;
extern void* g_pT10_88A_Vtbl2;
extern void* g_pT10_88A_Vtbl3;
extern void* g_pT10_88A_Vtbl4;
extern void* g_pT10_88A_Owner;
extern void* g_pT10_Random;
extern void* g_pT10_853_Vtbl0;
extern void* g_pT10_853_Vtbl1;
extern void* g_pT10_853_Vtbl2;
extern void* g_pT10_853_Vtbl3;
extern void* g_pT10_853_Vtbl4;
extern T10_UtlVec g_T10_853_Vec;
extern T10_UtlVec g_T10_902_Vec;
extern T10_UtlVec g_T10_8FF_Vec;
extern void* g_pT10_7A0_Ctx;
extern u8 g_bT10_7A0_Active;
extern void* g_pT10_7A0_App;
extern void* g_pT10_7A0_Mgr;
extern void* g_pT10_7A0_VM;
extern void* g_pT10_8A0_Vtbl0;
extern void* g_pT10_8A0_Vtbl1;
extern void* g_pT10_8A0_Vtbl2;
extern void* g_pT10_8A0_Vtbl3;
extern void* g_pT10_8A0_Vtbl4;
extern void* g_pT10_8A0_Vtbl5;
extern void* g_pT10_8A0_Vtbl6;
extern void* g_pT10_Engine;
extern const char g_szT10_Empty[];

extern "C" __declspec(dllimport) void T10_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T10_LeaveCS(void* cs);
extern "C" __declspec(dllimport) void T10_Lock(void* l);
extern "C" __declspec(dllimport) void T10_Unlock(void* l);
extern "C" __declspec(dllimport) s32 T10_CoCreate(void* c, void* u, u32 ctx, void* iid, void** out);
extern "C" __declspec(dllimport) u32 T10_GetCurrentThreadId(void);
extern "C" bool T10_8CACE0(T10_VM* v, s32 idx, u16* out);
extern "C" void T10_1061CD0(T10_VM* v, s32 b);
extern "C" void T10_SQThrow(void* err, T10_VM* v);
extern "C" u64 T10_FB3590(const char* s);
extern "C" bool T10_FB35F0(u64 h, const char* mod, void* out);
extern "C" void T10_Warning(const char* fmt, ...);
extern "C" const char* T10_465100(void);
extern "C" void T10_1061A50(T10_VM* v, const char* s, s32 len);
extern "C" void T10_91D210(const char* s);
extern "C" void T10_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" u8* T10_720DC0(T10_VM* v, s32 idx);
extern "C" void T10_71C660(u8* p);
extern "C" void T10_7B4E80(void);
extern "C" s32 T10_1062F70(T10_VM* v, const char* name);
extern "C" void T10_464C60(const char* fmt, ...);
extern "C" s32 T10_10630C0(T10_VM* v, const char* name, const char* type, void* out);
extern "C" void T10_109AED0(T10_VM* v, void* obj, T10_SQObj* out);
extern "C" void T10_10833A0(T10_VM* v, const char* fmt, const char* exp, const char* got);
extern "C" s32 T10_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" void T10_1E9C50(T10_UtlVec* v, s64 delta);
extern "C" T10_Alloc* T10_462930(void);
extern "C" u8* T10_7D8850(u8* ent);
extern "C" u8* T10_7DCA10(u8* ent);
extern "C" void T10_8FE730(void* vec);
extern "C" void T10_886A00(u8* self);
extern "C" const char* T10_222110(char* buf, const char* fmt, ...);
extern "C" void T10_10651E0(T10_VM* v, const char* msg);
extern "C" void T10_1061C70(T10_VM* v, s32 val);
extern "C" void T10_5EB5A0(u8* self);
extern "C" void* T10_98E380(void* mgr, void* panel);
extern "C" void T10_1055BF0(void* vm, void* ctx, T10_SQObj* args, s32 n);
extern "C" void T10_6161B0(u8* self);


// @decomp va=0x1408590b0 symbol=T10_8590B0 status=cleaned name=sub_1408590b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T10_8590B0(void* unused, const char* cls, const char* mod)
{
    (void)unused;
    if (!cls || !cls[0])
    {
        T10_Warning("Null string for className");
        return false;
    }
    if (!mod || !mod[0])
    {
        T10_Warning("Null string for modName");
        return false;
    }
    u64 h = T10_FB3590(cls);
    if (!h)
    {
        T10_Warning("Given classname '%s' is invalid", cls);
        return false;
    }
    u32 dummy;
    return T10_FB35F0(h, mod, &dummy);
}

// @decomp va=0x1407ab0b0 symbol=T10_7AB0B0 status=cleaned name=sub_1407ab0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T10_7AB0B0(T10_VM* v)
{
    T10_Lock(g_T10_Lock_7AB);
    const char* s = T10_465100();
    T10_Unlock(g_T10_Lock_7AB);
    T10_1061A50(v, s, -1);
    T10_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 1;
    T10_SQThrow(sh->m_pErr, v);
    return -1;
}














static inline void* T10_GetCurVM(void)
{
    u32 tid = T10_GetCurrentThreadId();
    s32 idx = (tid != g_nT10_MainThreadId) ? 1 : 0;
    s32 slot = *(s32*)((u8*)g_T10_ThreadCtxA + idx * 4);
    void* ctx = nullptr;
    if (slot)
        ctx = g_T10_ThreadCtxB[(s64)idx * 0x200 + slot];
    if (!ctx)
        ctx = idx ? g_pT10_VMOther : g_pT10_VMMain;
    return ctx;
}


