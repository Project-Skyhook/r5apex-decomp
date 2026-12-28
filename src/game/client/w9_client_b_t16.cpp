// Client entity weapon settings, UI, status effect, and trace helpers (Wave 9 turbo 16)
#include <stdint.h>
#pragma float_control(precise, on)

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

struct T16_BaseObj
{
    void** vtbl;
};

struct T16_WepInfoEntry
{
    u8 _pad0[0x10];
    u8* m_pSettings; // +0x10
}; // sizeof = 0x18

struct T16_SQVal
{
    u64 m_type;
    u64 m_val;
};

struct T16_SQRefObj
{
    void** vtbl;
    s32 m_nRefCount;
};

struct T16_SQShared
{
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct T16_SQVM
{
    u8 _pad0[0x60];
    T16_SQShared* m_pShared; // +0x60
    u8 _pad1[0x10];
    s32 m_nTop;              // +0x78
    u8 _pad2[0x0c];
    T16_SQVal* m_pStack;     // +0x88
};

struct T16_RayInfo
{
    u8 _pad0[0x10];
    u8 m_ray[0x20];
    float m_flFraction; // +0x30
    u8 _pad34[0x04];
    u8 m_bAllSolid;     // +0x38
    u8 m_bStartSolid;   // +0x39
};

struct T16_Panel : T16_BaseObj
{
    u8 _pad0[0x368];
    s32 m_nState;       // +0x370
    u8 _pad374[4];
    u8 m_bFlag378;      // +0x378
    u8 m_bFlag379;      // +0x379
    u8 _pad37a[0x5e];
    s32 m_nTick;        // +0x3d8
};

struct T16_Sub22EF0
{
    u8 _pad0[0x28];
    float m_flVal; // +0x28
};

struct T16_Obj22EF0 : T16_BaseObj
{
    u8 _pad0[0x2f8];
    s32 m_n300;
    s32 m_n304;
    s32 m_n308;
    float m_fl30c;
    u8 m_buf310[0x10];
};

extern "C" {
extern void* g_t16WepMgr;
extern u8 g_t16Init0;
extern u8 g_t16Init1;
extern u8 g_t16Init2;
extern u8 g_t16Init3;
extern u8 g_t16Init4;
extern u8 g_t16Init5;
extern T16_WepInfoEntry* g_t16WepInfoArr;
extern const char s_t16CantLoadWep[];

extern u8* g_t16GameUI;
extern T16_BaseObj* g_t16EntList;
extern T16_BaseObj* g_t16EntitySys;
extern u8 g_t16TypeTag;

extern T16_BaseObj* g_t16Engine;
extern s32 g_t16KeyA;
extern s32 g_t16KeyB;
extern s32 g_t16KeyC;

extern T16_BaseObj* g_t16ModelInfo;
extern const char s_t16ScriptMover[];
extern const char s_t16InitFail[];
extern const char s_t16ModelFail[];

extern T16_BaseObj* g_t16EngineTrace;

extern T16_BaseObj* g_t16ConVarMgr;
extern u8 g_t16NullEnt[0x40];
extern u8 g_t16NullSub[];
extern u8 g_t16Flag27D;

extern s32 g_t16MaxStatusEff;
extern const char s_t16StatusAddTimed[];
extern const char s_t16StatusCantAdd[];
extern const char s_t16StatusEnumName[];
extern const char s_t16StatusBadIdx[];

extern u8 g_t16FadeCtx[];
extern const char s_t16FadeTimeErr[];
extern const char s_t16FadeHoldErr[];
extern const char s_t16FadeFlagErr[];
extern const char s_t16FadePlayerErr[];

extern u8* g_t16ConVarFloat;
extern u8 g_t16FlagCB;
extern void* g_t16GlobalStr;
extern void* g_t16ScriptCtx;

void T16_WepPre(const char* name);
bool T16_WepInit0();
void T16_WepInit1();
void T16_WepInit2();
void T16_WepInit3();
void T16_WepInit4();
void T16_WepInit5();
u16 T16_FindWepIndex(const char* name);
void* T16_LoadWepKV(void* mgr, const char* name);
void T16_Fatal(const char* fmt, ...);
void T16_ParseWepSettings(u8* entry, void* kv, const char* name);

s32 T16_UI_GetIndex(u8* ui);
s32 T16_UI_GetMode(u8* ui);

void T16_SQPushKey(T16_SQVM* vm, s32 key);
void T16_SQSetSlot(T16_SQVM* vm, s32 key);
void T16_SQPushStr(T16_SQVM* vm, const char* s, s32 len);
void T16_ThrowError(void* err, T16_SQVM* vm);

T16_BaseObj* T16_EntityFactory();
void T16_Warning(const char* fmt, ...);
void T16_SetName(void* ent, const char* name);
void T16_SetOrigin(void* ent, const float* pos);
void T16_PostSpawn(void* ent);
void T16_SetModelIndex(void* ent, s32 idx);

bool T16_TraceFast(T16_BaseObj* self, void* rayA, void* rayB, s32 mask, void* extra, u8* outTrace);
bool T16_StatusCanCall(const char* fn, T16_BaseObj* ent);
s32 T16_StatusAddImpl(T16_BaseObj* ent, s32 idx, float a, float b, float c);
void T16_SendFade(void* ctx, u8 b1, u8 b2, u8 b3, u8 b4, s32 flags);
void T16_SQCallSimple(void* ctx, void* str, s32 a, s32 b, void* c, void* d);
void T16_PanelRefresh(T16_Panel* self);
}

static __forceinline void T16_AssignSQVal(T16_SQVal* slot, const T16_SQVal& v)
{
    if (slot->m_type & 0x8000000u)
    {
        T16_SQRefObj* ref = (T16_SQRefObj*)slot->m_val;
        *slot = v;
        if (--ref->m_nRefCount == 0)
        {
            typedef void (__fastcall *FnRel)(T16_SQRefObj*);
            ((FnRel)ref->vtbl[1])(ref);
        }
    }
    else
    {
        *slot = v;
    }
}

static __forceinline u8* T16_ResolvePanel(s64 handle)
{
    if (handle != -1)
    {
        typedef void* (__fastcall *FnGet)(T16_BaseObj*, s64);
        void* obj = ((FnGet)g_t16EntList->vtbl[0x98 / 8])(g_t16EntList, handle);
        if (obj)
        {
            typedef u8* (__fastcall *FnCast)(T16_BaseObj*, void*, u8*);
            return ((FnCast)g_t16EntitySys->vtbl[0x270 / 8])(g_t16EntitySys, obj, &g_t16TypeTag);
        }
    }
    return nullptr;
}

// @decomp symbol=T16_StatusEffectAddTimed_89CD60 va=0x14089cd60
extern "C" s32 T16_StatusEffectAddTimed_89CD60(T16_BaseObj* self, s32 idx, float a, float b, float c)
{
    if (!T16_StatusCanCall(s_t16StatusAddTimed, self))
        return -1;
    if (idx < 0 || idx >= g_t16MaxStatusEff)
    {
        T16_Warning(s_t16StatusBadIdx, idx, s_t16StatusEnumName);
        return -1;
    }
    typedef bool (__fastcall *FnBool)(T16_BaseObj*);
    if (!((FnBool)self->vtbl[0x4b8 / 8])(self) &&
        !((FnBool)self->vtbl[0x598 / 8])(self) &&
        !((FnBool)self->vtbl[0x4c8 / 8])(self) &&
        *(void**)((u8*)self + 0x9d0) == nullptr)
    {
        typedef const char* (__fastcall *FnName)(T16_BaseObj*);
        const char* cls = ((FnName)self->vtbl[0x450 / 8])(self);
        T16_Warning(s_t16StatusCantAdd, cls);
        return -1;
    }
    return T16_StatusAddImpl(self, idx, a, b, c);
}

// @decomp symbol=T16_PanelRefresh_92B7D0 va=0x14092b7d0
extern "C" void T16_PanelRefresh_92B7D0(T16_Panel* self)
{
    if (self->m_nState)
        return;
    self->m_nTick++;
    typedef void (__fastcall *FnShow)(T16_BaseObj*, bool);
    ((FnShow)self->vtbl[0x130 / 8])(self, true);
    if (T16_UI_GetMode((u8*)self) == 2)
    {
        if (self->m_bFlag379)
            return;
        if (*(float*)(g_t16ConVarFloat + 0x68) <= 0.0f)
            return;
    }
    typedef bool (__fastcall *FnBool)(T16_BaseObj*);
    if (self->m_bFlag378 || ((FnBool)g_t16Engine->vtbl[0x628 / 8])(g_t16Engine))
    {
        typedef const char* (__fastcall *FnStr)(T16_BaseObj*);
        const char* map = ((FnStr)g_t16Engine->vtbl[0x690 / 8])(g_t16Engine);
        if (!map || !map[0] || !((FnBool)g_t16Engine->vtbl[0x818 / 8])(g_t16Engine))
        {
            T16_PanelRefresh(self);
            return;
        }
    }
    if (!g_t16FlagCB && g_t16GlobalStr)
        T16_SQCallSimple(g_t16ScriptCtx, g_t16GlobalStr, 0, 0, nullptr, nullptr);
    T16_PanelRefresh(self);
    T16_PanelRefresh(self);
}

