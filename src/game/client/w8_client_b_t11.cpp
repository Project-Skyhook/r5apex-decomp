// Client entity turbo batch 11 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T11_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T11_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T11_VM
{
    u8 pad[0x58];
    T11_SQObj* m_pArgs;
    T11_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T11_SQObj* m_pStack;
};

struct T11_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T11_EntInfo) == 0x20, "T11_EntInfo");

struct T11_Vec3 { float x, y, z; };
struct T11_Globals
{
    u8 pad0[8];
    s32 framecount;
    s32 pad1;
    float curtime;
    u8 pad2[0x14];
    float frametime;
};
struct T11_RetVal
{
    union { u8 b; s32 i; float f; u64 u; };
    u8 pad[0xa];
    s16 type;
};
struct T11_EventDesc
{
    u8 pad0[0x10];
    s32 offset;
    u8 pad1[0xfc];
};
static_assert(sizeof(T11_EventDesc) == 0x110, "T11_EventDesc");

struct T11_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T11_ListNode
{
    u8 pad0[0x20];
    u8* pItem;
};
static_assert(sizeof(T11_ListNode) == 0x28, "T11_ListNode");

struct T11_UtlVec
{
    T11_ListNode* data;
    u8 pad[0x10];
    s32 count;
    u32 pad2;
};

extern u32 g_nT11_Off_820A;
extern u32 g_nT11_Off_820B;
extern void* g_pT11_820_Sys;
extern void* g_pT11_Engine;
extern u8 g_T11_93A_KeyA[];
extern u8 g_T11_93A_KeyB[];
extern u8 g_T11_90B_KeyA[];
extern u8 g_T11_90B_KeyB[];
extern T11_Globals* g_pT11Globals;
extern T11_EntInfo g_T11_EntList[];
extern void* g_pT11_85E_Ctx;
extern void* g_pT11_85E_VM;
extern u32 g_nT11_85E_Off;
extern u32 g_nT11_783_Handle;
extern s32 g_nT11_783_Count;
extern void* g_T11_783_Arr[];
extern s32 g_nT11_8B6_Count;
extern volatile long g_nT11_8B6_Idx;
extern s32 g_nT11_8B6_Mask;
extern s32 g_nT11_8B6_Val;
extern void* g_pT11_8B6_Cfg;
extern T11_Vec3* g_pT11_8B6_End;
extern T11_Vec3* g_pT11_8B6_Start;
extern void* g_pT11_8B6_Vtbl;
extern void* g_pT11_Trace;
extern T11_ConVar* g_pT11_8B6_Dbg;
extern void* g_pT11_8F3_Tbl;
extern s32 g_nT11_8F3_Col;
extern T11_Vec3 g_T11_85F_Out;
extern void* g_pT11_8AD_CS;
extern void* g_pT11_8AD_Pool;
extern u8 g_T11_8AD_Slots[];
extern void* g_pT11_ParticleMgr;
extern void* g_pT11_904_Mgr;
extern u8 g_T11_90C_Tbl[];

extern "C" void T11_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" void T11_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" void T11_Warning(const char* fmt, ...);
extern "C" void T11_1061CD0(T11_VM* v, s32 b);
extern "C" void T11_SQThrow(void* err, T11_VM* v);
extern "C" const char* T11_474AE0(void* kv, const char* key, const char* def);
extern "C" void* T11_4C4E20(void* self, const char* name);
extern "C" void* T11_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" bool T11_8ADE40(u8* self, s32 a);
extern "C" bool T11_8ADDD0(u8* a, u8* b);
extern "C" bool T11_8ADF80(u8* a, u8* b, s32 c, s32 d);
extern "C" void T11_7BF310(u8* seq);
extern "C" void* T11_7D9330(u8* ent);
extern "C" void T11_1055BF0(void* vm, void* ctx, T11_SQObj* args, s32 n, T11_RetVal* out, void* extra);
extern "C" void T11_783A70(T11_VM* v);
extern "C" void T11_1D1EB0(void* ray, T11_Vec3* a, T11_Vec3* b);
extern "C" void T11_5A9CA0(void* tr, T11_Vec3* b);
extern "C" float T11_42FE50(float a);
extern "C" T11_Vec3* T11_8ED2E0(T11_Vec3* out, const char* a, const char* b, const T11_Vec3* def);
extern "C" float T11_872060(void* mgr, float a, float b, float c, float d, void* e, bool f);
extern "C" void T11_872A90(float a, float b, float c, float d, bool e, void* f, void* g);
extern "C" float T11_872630(float a, float b, float c, float d, void* e, bool f);
extern "C" float T11_872960(float a, float b, float c, void* d, bool e);
extern "C" T11_Vec3* T11_856C10(u8* self, T11_Vec3* out);
extern "C" u8* T11_90BE80(u8* ent, s32 mode);
extern "C" void T11_622FF0(u8* ent, u8 a, float b, float c);
extern "C" void T11_631CC0(u8* p, s32 a);
extern "C" __declspec(dllimport) void T11_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T11_LeaveCS(void* cs);
extern "C" s32 T11_4363F0(void* pool);
extern "C" void T11_8AD590(u8* slot);
extern "C" void T11_6450B0(void* desc, s32 a, s32 b);
extern "C" void T11_B18DF0(u8* p, s32 a, bool b, bool c, bool d);
extern "C" void T11_90D200(T11_UtlVec* v, s32 idx);
extern "C" bool T11_7365B0(void* p, s32 a);

static inline u8* T11_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T11_EntInfo* e = &g_T11_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T11_PushSQObj(T11_VM* v, const T11_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T11_SQObj* dst = &v->m_pStack[top];
    if (dst->type & 0x8000000u)
    {
        u8* old = (u8*)dst->p;
        *dst = obj;
        if (--(*(s32*)(old + 8)) == 0)
        {
            typedef void (__fastcall* Fn)(void*);
            (*(Fn*)(*(u8**)old + 8))(old);
        }
        return;
    }
    *dst = obj;
}

// @decomp va=0x1408206b0 symbol=T11_8206B0 status=cleaned name=sub_1408206b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T11_8206B0(u8* self, const char* suffix, s32 id, char* out)
{
    typedef u8* (__fastcall* GetFn)(void*, s32);
    typedef const char* (__fastcall* NameFn)(void*, u32);
    const char* cls = *(const char**)(*(u8**)(self + 0x2240) + g_nT11_Off_820A);
    u8* info = (*(GetFn*)(*(u8**)g_pT11_820_Sys + 0x30))(g_pT11_820_Sys, id);
    const char* surf = (*(NameFn*)(*(u8**)g_pT11_820_Sys + 0x38))(g_pT11_820_Sys, *(u16*)(info + 0x2c));
    char buf[0x80];
    T11_47CBE0(buf, 0x80, "%s.%s.%s", cls, suffix, surf);
    if (*(u8*)(*(u8**)(self + 0x2240) + g_nT11_Off_820B))
    {
        T11_47CBE0(out, 0x80, "%s.stealth", buf);
    }
    else
    {
        T11_11BD6D0(out, buf, 0x80);
        out[0x7f] = '\0';
    }
}



// @decomp va=0x1408adff0 symbol=T11_8ADFF0 status=cleaned name=sub_1408adff0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T11_8ADFF0(u8* self, u8* other, u8* target, s32 a, s32 b)
{
    typedef u8* (__fastcall* GetFn)(void*);
    if (!T11_8ADE40(self, a))
        return false;
    u8* ent = (*(GetFn*)(*(u8**)self + 0x30))(self);
    if (target && !(*(u64*)(target + 0x9e8) & *(u64*)(ent + 0x9e8)))
        return false;
    if (other && T11_8ADDD0(ent, (*(GetFn*)(*(u8**)other + 0x30))(other)))
        return false;
    return T11_8ADF80(ent, target, a, b);
}





// @decomp va=0x1408744d0 symbol=T11_8744D0 status=cleaned name=sub_1408744d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T11_8744D0(u8* ent, float a, float b, float c, float d)
{
    typedef u8* (__fastcall* Fn)(void*);
    if (ent)
    {
        u8* pl = (*(Fn*)(*(u8**)ent + 0x550))(ent);
        if (pl)
        {
            T11_872A90(a, b, c, d, *(s32*)(pl + 0x4098) == 2, pl + 0x4068, pl + 0x4074);
            return;
        }
    }
    T11_Warning("First argument was not a player\n");
}

// @decomp va=0x1408743c0 symbol=T11_8743C0 status=cleaned name=sub_1408743c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T11_8743C0(u8* ent, float a, float b, float c, float d)
{
    typedef u8* (__fastcall* Fn)(void*);
    if (ent)
    {
        u8* pl = (*(Fn*)(*(u8**)ent + 0x550))(ent);
        if (pl)
        {
            void* data = *(void**)(pl + 0x2240);
            bool flag = *(s32*)(pl + 0x4098) == 2;
            return T11_872630(a, b, c, d, data, flag);
        }
    }
    T11_Warning("First argument was not a player\n");
    return a;
}





