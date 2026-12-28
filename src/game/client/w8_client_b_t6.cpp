// Client entity turbo batch 6 (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T6_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0x14];
    float frametime;
};
struct T6_TeamInfo
{
    u8 pad0[0xf98];
    s32 state;
    u8 pad1[0xb2c];
};
static_assert(sizeof(T6_TeamInfo) == 0x1ac8, "T6_TeamInfo");

struct T6_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T6_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T6_VM
{
    u8 pad[0x58];
    T6_SQObj* m_pArgs;
    T6_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T6_SQObj* m_pStack;
};
struct T6_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T6_EntInfo) == 0x20, "T6_EntInfo");

struct T6_NetVar
{
    s32 pad0;
    s32 pad1;
    s32 ownerIdx;
    s32 type;
    s32 offset;
    u8 pad2[0x24];
};
static_assert(sizeof(T6_NetVar) == 0x38, "T6_NetVar");

struct T6_NetBlock
{
    u8 pad0[0xa8];
    float times[1];
    u8 pad1[0x160];
};
static_assert(sizeof(T6_NetBlock) == 0x20c, "T6_NetBlock");

struct T6_BvhNode
{
    __m128 lo;
    __m128 hi;
};
static_assert(sizeof(T6_BvhNode) == 0x20, "T6_BvhNode");

struct T6_Vec3 { float x, y, z; };
struct T6_RetVal
{
    union { u8 b; s32 i; float f; u64 u; };
    u8 pad[0xa];
    s16 type;
};

extern T6_Globals* g_pT6Globals;
extern T6_TeamInfo* g_pT6Teams;
extern void* g_pT6_867_Ctx;
extern void* g_pT6_867_VM;
extern T6_BvhNode* g_pT6_BvhNodes;
extern const __m128 g_T6_AbsMask;
extern T6_EntInfo g_T6_EntList[];
extern void* g_pT6_904_Mgr;
extern const char* g_pT6_VecTypeStr;
extern const char* g_pT6_FltTypeStr;
extern T6_NetVar g_T6_NetVars[];
extern T6_NetBlock g_T6_NetBlocks[];
extern void* g_pT6_88A_Owner;
extern const char* g_pT6_StrTblA[];
extern const char* g_pT6_StrTblB[];
extern const char g_szT6_Empty[];
extern s32 g_nT6_7AB_Id;
extern void* g_pT6_Bink;

extern "C" void* T6_7D9330(u8* ent);
extern "C" void T6_1055BF0(void* vm, void* ctx, T6_SQObj* args, s32 n, T6_RetVal* out, void* extra);
extern "C" s32 T6_917D30(u8* self, s32 mode, __m128* pLo, __m128* pHi);
extern "C" void T6_912DF0(void* bits, u32 idx);
extern "C" bool T6_854090(u8* self);
extern "C" void T6_86B530(u8* self, T6_Vec3* out, const T6_Vec3* in);
extern "C" void T6_86B1F0(u8* self, T6_Vec3* out, const T6_Vec3* in);
extern "C" void* T6_7D0870(void* owner);
extern "C" s32 T6_7C84E0(void* owner, s32 act, u8* pA, s32 b);
extern "C" void T6_91E360(u8* self, s32 slot, s32 seq, float f0, float f1, bool b, float f2);
extern "C" u16 T6_B1C900(void* mgr);
extern "C" void* T6_B1C8A0(void* mgr, u16 idx);
extern "C" void* T6_903FC0(void* self, void* item, s32 a, s32 b, const T6_Vec3* v, void* p1, bool flag, void* p2);
extern "C" s32 T6_86E990(const char* name, u8* outFlag);
extern "C" void T6_8899D0(u8* ent, const char* name, s32 idx, float* out);
extern "C" void T6_889BA0(const char* name, s32 idx, float* out);
extern "C" u8* T6_FB3E00(void* tbl, const char* name);
extern "C" void T6_Warning(const char* fmt, ...);
extern "C" u8* T6_A23650(u8* self);
extern "C" T6_Vec3* T6_88D090(u8* self, T6_Vec3* out);
extern "C" const char* T6_7BEE60(void* ctx);
extern "C" s32 T6_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" float T6_7F04A0(void* a, void* b);
extern "C" void T6_61F810(u8* self);
extern "C" void T6_620060(u8* self);
extern "C" void T6_86C220(u8* self, T6_Vec3* v, bool flag);
extern "C" void T6_61EF30(u8* self, T6_Vec3* v);
extern "C" void* T6_86BC40(u8* self);
extern "C" void* T6_86BCA0(u8* self);
extern "C" void T6_86BD70(const T6_Vec3* a, void* b, void* c);
extern "C" void T6_1061A50(T6_VM* v, const char* s, s32 len);
extern "C" void T6_1064250(T6_VM* v, s32 idx);
extern "C" T6_Vec3* T6_7715C0(T6_Vec3* out, s32 a, s32 b);
extern "C" void T6_SQThrow(void* err, T6_VM* v);
extern "C" s32 T6_8B42D0(T6_SQObj* obj, s32 val);
extern "C" float T6_2461E0(s32 id);
extern "C" s32 T6_8D4310(const char* a, const char* b);
extern "C" bool T6_88ADF0(const char* name, s32* outIdx);

static inline u8* T6_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T6_EntInfo* e = &g_T6_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T6_PushSQObj(T6_VM* v, const T6_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T6_SQObj* dst = &v->m_pStack[top];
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





// @decomp va=0x14091e290 symbol=T6_91E290 status=cleaned name=sub_14091e290 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_91E290(u8* self, s32 slot, s32 act, float f0, float f1, bool b, float f2)
{
    void* owner = *(void**)(self + 0x1c0);
    if (owner && T6_7D0870(owner))
    {
        if (act == 0x2c || act == 0x2e)
            act = 0xf0;
    }
    if (!self[0x14c])
    {
        s32 seq = T6_7C84E0(*(void**)(self + 0x1c0), act, self + 0xe2, *(s32*)(self + 0x12c));
        if (seq > 0)
        {
            T6_91E360(self, slot, seq, f0, f1, b, f2);
            *(s32*)(self + (s64)slot * 12 + 0x154) = act;
        }
    }
}








// @decomp va=0x14086c5b0 symbol=T6_86C5B0 status=cleaned name=C_Player::vfunc_270 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_86C5B0(u8* self)
{
    T6_620060(self);
    T6_Vec3 pos = *(T6_Vec3*)(self + 0x140);
    if (self[0x2800])
        T6_86C220(self, &pos, true);
    T6_61EF30(self, &pos);
}

// @decomp va=0x14086be50 symbol=T6_86BE50 status=cleaned name=C_Player::vfunc_274 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_86BE50(u8* self)
{
    T6_Vec3 up = { 0.0f, 0.0f, 1.0f };
    T6_86BD70(&up, T6_86BCA0(self), T6_86BC40(self));
}








