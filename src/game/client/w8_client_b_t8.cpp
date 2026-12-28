// Client entity turbo batch 8 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <math.h>
#include <pmmintrin.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T8_Vec3 { float x, y, z; };
struct T8_Quat { float x, y, z, w; };
struct T8_Mat3x4 { float m[3][4]; };
struct T8_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0xc];
    float fraction;
    u8 pad2[4];
    float frametime;
};
struct T8_ConVar { u8 pad[0x68]; float fVal; s32 iVal; };
struct T8_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T8_EntInfo) == 0x20, "T8_EntInfo");

struct T8_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T8_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T8_VM
{
    u8 pad[0x58];
    T8_SQObj* m_pArgs;
    T8_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T8_SQObj* m_pStack;
};

struct T8_DynVar
{
    u32 mask;
    float fallback;
    T8_ConVar* cvar;
};

extern T8_Globals* g_pT8Globals;
extern T8_EntInfo g_T8_EntList[];
extern float g_fT8_889;
extern T8_ConVar* g_pT8_857_Flag;
extern u32 g_nT8_857_Off;
extern T8_Vec3 g_T8_857_Zero;
extern T8_ConVar* g_pT8_857_A;
extern T8_ConVar* g_pT8_857_B;
extern T8_ConVar* g_pT8_857_C;
extern T8_ConVar* g_pT8_857_D;
extern void* g_pT8_90B_Mgr;
extern __m128 g_T8_MaskA;
extern __m128 g_T8_MaskB;
extern __m128 g_T8_MaskC;
extern u8 g_bT8_85F_Flag;
extern void* g_pT8_Engine;
extern u8* g_pT8_Ring;
extern T8_DynVar g_T8_865_Var;

extern "C" void T8_7CA870(u8* owner);
extern "C" float T8_5F99D0(u8* owner, void* mdl, s32 idx);
extern "C" T8_Vec3* T8_856C10(u8* self, T8_Vec3* out);
extern "C" void T8_42C3A0(const T8_Vec3* ang, T8_Vec3* fwd, T8_Vec3* right, T8_Vec3* up);
extern "C" void T8_42C150(const T8_Vec3* ang, T8_Vec3* fwd);
extern "C" float T8_11C57C0(float base, float exp);
extern "C" void T8_856EC0(T8_Vec3* out, u8* self, float t, float b, float c, float d, float e);
extern "C" bool T8_806CF0(u8* self, u8* pA, u8* pB, float r, T8_Vec3* pN);
extern "C" void T8_8161E0(u8* self, const T8_Vec3* delta);
extern "C" T8_Quat* T8_42CFC0(const T8_Vec3* ang, T8_Quat* out);
extern "C" void T8_42B580(const T8_Quat* q, T8_Mat3x4* out);
extern "C" void T8_858710(u8* self, T8_Vec3* out, bool flag);
extern "C" u8* T8_7D8850(u8* ent);
extern "C" void T8_A61020(void* a, void** outEnt, void** outExtra);
extern "C" s32 T8_A5A6A0(void* ent);
extern "C" void T8_SQThrow(void* err, T8_VM* v);
extern "C" void T8_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" float T8_8AF9E0(float t);
extern "C" float T8_865240(u8* self);
extern "C" void T8_A44520(u8* ent, bool a, s32 b);
extern "C" void T8_31B270(const T8_Quat* a, const T8_Vec3* b, const T8_Vec3* c, const T8_Quat* d, const T8_Vec3* e, void* f, float g);
extern "C" void T8_Warning(const char* fmt, ...);
extern "C" void T8_61F810(u8* ent);
extern "C" bool T8_864C40(u8* self, s32 idx);
extern "C" u8* T8_7D0870(u8* self);
extern "C" bool T8_861860(u8* self);
extern "C" float T8_42FF30(float a, float b);
extern "C" float T8_865D90(u8* self);
extern "C" float T8_857880(u8* self, float s, float a, float b, float c, float d, void* p);

static inline u8* T8_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T8_EntInfo* e = &g_T8_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T8_EnsureModel(u8* owner)
{
    if (!*(void**)(owner + 0x10e0))
    {
        typedef void* (__fastcall* Fn)(void*);
        if ((*(Fn*)(*(u8**)(owner + 0x10) + 0x58))(owner + 0x10))
            T8_7CA870(owner);
    }
}

static inline void T8_PushSQObj(T8_VM* v, const T8_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T8_SQObj* dst = &v->m_pStack[top];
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

// @decomp va=0x14091fd80 symbol=T8_91FD80 status=cleaned name=sub_14091fd80 subsys=client_entities
extern "C" DECOMP_NOINLINE float T8_91FD80(u8* self)
{
    u8* owner = *(u8**)(self + 0x1c0);
    T8_EnsureModel(owner);
    if (!*(void**)(owner + 0x10e0))
        return 1.0f;
    u8* owner2 = *(u8**)(self + 0x1c0);
    s32 idx = *(s32*)(owner2 + 0xf2c);
    T8_EnsureModel(owner2);
    return T8_5F99D0(owner2, *(void**)(owner2 + 0x10e0), idx);
}

static inline T8_Vec3 T8_GetEyeAng(u8* self)
{
    typedef bool (__fastcall* Fn)(void*);
    if (self && (*(Fn*)(*(u8**)self + 0x4b8))(self) && self[0x3a92] &&
        (*(Fn*)(*(u8**)self + 0x4b8))(self) && self[0x3a93])
    {
        T8_Vec3 tmp;
        T8_856C10(self, &tmp);
        return tmp;
    }
    return *(T8_Vec3*)(self + 0x1ebc);
}





















