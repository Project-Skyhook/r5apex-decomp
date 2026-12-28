// Client entity turbo batch 5 (Wave 8)
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T5_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T5_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T5_VM
{
    u8 pad[0x58];
    T5_SQObj* m_pArgs;
    T5_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T5_SQObj* m_pStack;
};
struct T5_VarSlot
{
    u8 pad0[8];
    void* pObj;
    u8 pad1[0xc];
    s32 varIdx;
    u8 pad2[8];
};
static_assert(sizeof(T5_VarSlot) == 0x28, "T5_VarSlot");

struct T5_TreeNode
{
    u16 left;
    u16 right;
    u32 pad0;
    u64 key;
    void* val;
};
static_assert(sizeof(T5_TreeNode) == 0x18, "T5_TreeNode");

struct T5_BufSlot
{
    char text[0x100];
    s32 flags;
};
static_assert(sizeof(T5_BufSlot) == 0x104, "T5_BufSlot");

struct T5_BtnEntry
{
    s32 code;
    u8 pad[0x20];
};
static_assert(sizeof(T5_BtnEntry) == 0x24, "T5_BtnEntry");

struct T5_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T5_EntInfo) == 0x20, "T5_EntInfo");

struct T5_Vec3 { float x, y, z; };

struct T5_Talker
{
    u8 pad0[8];
    s32 muted;
    char name[1];
};

extern T5_VarSlot g_T5_Vars[];
extern s32 (*g_pT5_FindVar)(void* ctx, const char* name, s32 a, u8 b);
extern u16 g_nT5_TreeRoot;
extern T5_TreeNode* g_pT5_TreeNodes;
extern bool (*g_pT5_TreeLess)(const void* a, const void* b);

extern s32 g_nT5_791_Mode;
extern void* g_pT5_791_Svc;
extern u8 g_T5_791_Cls[];
extern u8 g_T5_791_Iid[];
extern s32 g_nT5_791_Head;
extern s32 g_nT5_791_Tail;
extern s32 g_nT5_791_Extra;
extern T5_BufSlot g_T5_791_Ring[];

extern u32 g_nT5_MainThreadId;
extern void* g_T5_ThreadCtxA[];
extern void* g_T5_ThreadCtxB[];
extern void* g_pT5_VMMain;
extern void* g_pT5_VMOther;

extern void* g_pT5_Engine;
extern T5_BtnEntry g_T5_Buttons[];
extern const char g_szT5_Empty[];
extern void* g_pT5_ResMgr;
extern void* g_pT5_Alloc;

extern u8 g_bT5_7AF_Valid;
extern u32 g_nT5_7AF_Handle;
extern void* g_pT5_7AF_Mgr;

extern T5_EntInfo g_T5_EntList[];
extern void* g_pT5_TraceHelper;
extern void* g_pT5_MenuMgr;
extern s32 g_nT5_MenuCount;
extern void** g_pT5_MenuArr;
extern u8 g_T5_TalkerBuf[];
extern s64 g_nT5_TalkerTime;

extern void* g_pT5_CursorA;
extern void* g_pT5_CursorB;
extern void* g_pT5_InputA;
extern void* g_pT5_InputB;
extern void* g_pT5_PanelMgr;
extern u8 g_T5_GridMgr[];
extern s32 g_nT5_CursorDepth;

struct T5_Globals { u8 pad[0x10]; float curtime; };
extern T5_Globals* g_pT5Globals;
extern u32 g_nT5_Off_868;

extern "C" s32 T5_720A20(T5_VM* v, s32 idx);
extern "C" void T5_Warning(const char* fmt, ...);
extern "C" void T5_SQThrow(void* err, T5_VM* v);
extern "C" u16* T5_9015C0(T5_TreeNode* nodes, u16 idx);
extern "C" __declspec(dllimport) s32 T5_CoCreate(void* clsid, void* unk, u32 ctx, void* iid, void** out);
extern "C" void T5_91D210(const char* s);
extern "C" void T5_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" __declspec(dllimport) u32 T5_GetCurrentThreadId(void);
extern "C" void T5_109AED0(void* v, void* obj, T5_SQObj* out);
extern "C" void T5_10833A0(void* v, const char* fmt, const char* exp, const char* got);
extern "C" void T5_1061A50(T5_VM* v, const char* s, s32 len);
extern "C" u16 T5_771020(const char* tag, const char* name);
extern "C" void T5_1061CD0(T5_VM* v, s32 b);
extern "C" void* T5_4744E0(void* kv, const char* key, bool create);
extern "C" const char* T5_474AE0(void* kv, const char* key, const char* def);
extern "C" void* T5_462930(void);
extern "C" void T5_Memset(void* p, s32 v, s64 n);
extern "C" void* T5_90CB20(void* p);
extern "C" u8* T5_7D8850(u8* ent);
extern "C" bool T5_8AE210(void* self, void* node, s32 flags);
extern "C" u8* T5_7861B0(void* obj);
extern "C" bool T5_92B0E0(void* mgr);
extern "C" void T5_7868B0(u8* menu);
extern "C" s64 T5_466C70(void);
extern "C" void T5_5A90B0(T5_VM* v, void* ent);
extern "C" bool T5_752AB0(void);
extern "C" void T5_4C98C0(void* self, void* p);
extern "C" s32 T5_11ADD80(const char* s);
extern "C" void T5_945050(void* self, s32 code);
extern "C" void* T5_472FB0(void* kv, const char* a, const char* b, s32 id);
extern "C" bool T5_86E850(u8* self, s32 idx);
extern "C" void T5_91E290(void* sub, s32 slot, s32 a, float f0, float f1, bool b, float f2);
extern "C" bool T5_869210(u8* self);
extern "C" void* T5_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" void T5_7D49D0(u8* self, T5_Vec3* out);
extern u8 g_T5_868_KeyA[];
extern u8 g_T5_868_KeyB[];





// @decomp va=0x1407ae4e0 symbol=T5_7AE4E0 status=cleaned name=sub_1407ae4e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T5_7AE4E0(T5_VM* v)
{
    T5_SQObj* arg = &v->m_pArgs[1];
    s32 btn = (arg->type == 0x5000002u) ? arg->i : (s32)arg->f;
    const char* s;
    if ((u32)btn <= 0x8au)
    {
        typedef const char* (__fastcall* Fn)(void*, s32, s32);
        s = (*(Fn*)(*(u8**)g_pT5_Engine + 0x600))(g_pT5_Engine, g_T5_Buttons[btn].code, 0);
    }
    else
    {
        T5_Warning("Invalid button ID: %d", btn);
        s = g_szT5_Empty;
    }
    T5_1061A50(v, s, -1);
    T5_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 1;
    T5_SQThrow(sh->m_pErr, v);
    return -1;
}



// @decomp va=0x14090caa0 symbol=T5_90CAA0 status=cleaned name=sub_14090caa0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T5_90CAA0(void)
{
    if (!g_pT5_Alloc)
        g_pT5_Alloc = T5_462930();
    typedef void* (__fastcall* Fn)(void*, s64);
    void* raw = (*(Fn*)(*(u8**)g_pT5_Alloc + 8))(g_pT5_Alloc, 0xb40);
    T5_Memset(raw, 0, 0xb40);
    u8* obj = raw ? (u8*)T5_90CB20(raw) : nullptr;
    return obj ? (obj + 0xa00) : nullptr;
}






// @decomp va=0x140923a40 symbol=T5_923A40 status=cleaned name=sub_140923a40 subsys=client_entities
extern "C" DECOMP_NOINLINE void T5_923A40(void)
{
    typedef bool (__fastcall* BoolFn)(void*);
    typedef void (__fastcall* VoidFn)(void*, s32, s32);
    if (T5_752AB0())
        return;
    if (T5_GetCurrentThreadId() != g_nT5_MainThreadId)
        return;
    if (!g_pT5_InputA)
        return;
    bool skip;
    if (g_pT5_InputB && (*(BoolFn*)(*(u8**)g_pT5_InputB + 0x5d8))(g_pT5_InputB))
    {
        skip = true;
    }
    else
    {
        skip = false;
        ++g_nT5_CursorDepth;
    }
    (*(VoidFn*)(*(u8**)g_pT5_InputA + 0x58))(g_pT5_InputA, -1, 0);
    if (!skip)
        --g_nT5_CursorDepth;
}


// @decomp va=0x14092f0c0 symbol=T5_92F0C0 status=cleaned name=GridButton::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void T5_92F0C0(u8* self, s32 code)
{
    typedef void* (__fastcall* GetFn)(void*, s32);
    typedef void (__fastcall* PostFn)(void*, void*);
    T5_945050(self, code);
    if (code == 0x6c)
    {
        void* kv = (*(GetFn*)(*(u8**)g_T5_GridMgr + 8))(g_T5_GridMgr, 0x50);
        void* msg = kv ? T5_472FB0(kv, "ItemClicked", "itemID", *(s32*)(self + 0x778)) : nullptr;
        (*(PostFn*)(*(u8**)self + 0x1c0))(self, msg);
    }
}


// @decomp va=0x1408690e0 symbol=T5_8690E0 status=cleaned name=sub_1408690e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T5_8690E0(u8* self)
{
    if (!T5_869210(self))
    {
        T5_Warning("Lunge_GetSmoothTime: Should only be called while lunging.\n");
        return 0.0f;
    }
    return *(float*)(self + 0x3b18);
}


// @decomp va=0x1408b0d90 symbol=T5_8B0D90 status=cleaned name=C_PlayerVehicle::vfunc_199 subsys=client_entities
extern "C" DECOMP_NOINLINE T5_Vec3* T5_8B0D90(u8* self, T5_Vec3* out)
{
    typedef T5_Vec3* (__fastcall* Fn)(void*);
    if (*(s32*)(self + 0x1328) == 2)
    {
        T5_Vec3 tmp = *(*(Fn*)(*(u8**)self + 0x40))(self);
        tmp.z += 13.0f;
        *out = tmp;
        return out;
    }
    T5_7D49D0(self, out);
    return out;
}
