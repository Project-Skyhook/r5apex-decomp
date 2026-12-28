// Client entity turbo batch 7 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <math.h>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T7_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T7_EntInfo) == 0x20, "T7_EntInfo");

struct T7_Vec3 { float x, y, z; };
struct T7_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0x30];
    float tickInterval;
};
struct T7_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T7_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T7_VM
{
    u8 pad[0x58];
    T7_SQObj* m_pArgs;
    T7_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T7_SQObj* m_pStack;
};
struct T7_CBEntry
{
    T7_SQObj fn;
    u8 b0;
    u8 b1;
    u8 pad[6];
};
static_assert(sizeof(T7_CBEntry) == 0x18, "T7_CBEntry");

struct T7_Job
{
    s32 kind;
    u32 pad0;
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    float f0;
    float f1;
    s32 i0;
    s32 flag;
};

struct T7_GVarEntry
{
    void* cached;
    void* k0;
    void* k1;
};
static_assert(sizeof(T7_GVarEntry) == 0x18, "T7_GVarEntry");

struct T7_StrRec
{
    u8 pad[0x120];
};
static_assert(sizeof(T7_StrRec) == 0x120, "T7_StrRec");

extern T7_EntInfo g_T7_EntList[];
extern T7_Globals* g_pT7Globals;
extern void* g_pT7_GameUI;
extern void* g_pT7_AppA;
extern void* g_pT7_AppB;
extern u8 g_T7_PanelName[];
extern void* g_pT7_LoadingCfg;
extern u32 g_nT7_LocalPlayerHandle;
extern u8 g_T7_AsyncCS[];
extern u8 g_T7_AsyncPool[];
extern u8 g_T7_AsyncSlots[];
extern s32 g_nT7_TLS_8;
extern s32 g_nT7_TLS_9;
extern s32 g_nT7_JobCount;
extern void* g_pT7_TraceVtbl;
extern __m128 g_T7_TraceMask;
extern void* g_pT7_SQState;
extern T7_GVarEntry g_T7_GVars[];
extern T7_GVarEntry g_T7_GVarsEnd[];
extern void* g_pT7_Alloc;
extern s32 g_nT7_StrCount;
extern T7_StrRec* g_pT7_StrArr;
extern void* g_pT7_NetOwner;
extern void* g_pT7_ParticleMgr;
extern const char g_szT7_Empty[];

extern "C" s32 T7_5F4D40(u8* self, float a, s32 b, void* c, float d);
extern "C" void T7_A16380(u8* self);
extern "C" double T7_466C00(void);
extern "C" bool T7_82D9C0(u32 a, u32 b);
extern "C" T7_Vec3* T7_85F130(u8* ent);
extern "C" __declspec(dllimport) void T7_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T7_LeaveCS(void* cs);
extern "C" s32 T7_4363F0(void* pool);
extern "C" void T7_8AD590(u8* slot);
extern "C" __declspec(dllimport) u32 T7_GetCurrentThreadId(void);
extern "C" void T7_Warning(const char* fmt, ...);
extern "C" void* T7_B34650(void* tbl, const T7_SQObj* obj, void* outA, void* outB, bool flag);
extern "C" void T7_919A50(void* a, void* b, void* c);
extern "C" void T7_9190F0(s32 tid, void* a, void* b, float f0, float f1, s32 i0, bool flag, void* p0);
extern "C" void T7_919E80(s32 tid, void* a, void* b, void* c, void* d);
extern "C" void T7_9176A0(s32 tid, void* a);
extern "C" const char* T7_7DC230(u8* self);
extern "C" float T7_8920A0(u8* self, float t);
extern "C" void T7_8FE730(void* vec);
extern "C" void T7_81F070(u8* self, s32 mode);
extern "C" void T7_716530(void* tr);
extern "C" T7_SQObj* T7_105A930(T7_SQObj* out, void* vm, void* k0, void* k1);
extern "C" void* T7_462930(void);
extern "C" void T7_B34440(void* tbl, T7_SQObj* obj);
extern "C" void T7_8A31B0(void* self);
extern "C" void T7_1061A50(T7_VM* v, const char* s, s32 len);
extern "C" void T7_1064250(T7_VM* v, s32 idx);
extern "C" u8* T7_7861B0(void* obj);
extern "C" s32 T7_11ADE3C(const char* s, char** end, s32 base);
extern "C" void T7_94DD90(void* panel, float val, s32 flag);
extern "C" void T7_9ACD60(u8* menu);
extern "C" bool T7_88ADF0(const char* name, s32* outIdx);
extern "C" void T7_889920(void* owner, const char* name, s32 idx, s32* out);
extern "C" void T7_8899D0(void* owner, const char* name, s32 idx, float* out);
extern "C" const char* T7_7BEE60(void* ctx);
extern "C" s32 T7_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" void T7_1061CD0(T7_VM* v, s32 b);
extern "C" float T7_7F4740(u8* self, float t, s32 a, s32 b);
extern "C" void* T7_B34C60(void* tbl, const char* s, s32 len);
extern "C" void T7_SQThrow(void* err, T7_VM* v);

static inline u8* T7_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T7_EntInfo* e = &g_T7_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T7_PushSQObj(T7_VM* v, const T7_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T7_SQObj* dst = &v->m_pStack[top];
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








struct T7_NetVar { u8 pad0[0x0c]; s32 type; s32 offset; u8 pad1[0x24]; };

// @decomp va=0x140890a40 symbol=T7_890A40 status=cleaned name=sub_140890a40 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_890A40(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return (float)fabs((double)(*(float*)(self + 0x14a4) - *(float*)(self + 0x14a0))) / *(float*)(self + 0x14a8);
}

// @decomp va=0x140890ae0 symbol=T7_890AE0 status=cleaned name=sub_140890ae0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_890AE0(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return T7_8920A0(self, g_pT7Globals->curtime);
}

// @decomp va=0x1408909c0 symbol=T7_8909C0 status=cleaned name=sub_1408909c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_8909C0(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return *(float*)(self + 0x14a4);
}







extern T7_NetVar g_T7_NetVars[];





