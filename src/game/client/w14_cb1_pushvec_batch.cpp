// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace W14CB1PushVec
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQObject
{
    union
    {
        struct { u32 type; f32 x, y, z; };
        struct
        {
            u32 type2;
            u32 pad;
            union
            {
                u64   raw;
                s32   i;
                f32   f;
                void* p;
            };
        };
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10");

struct SQState
{
    u8          pad_00[0x58];
    SQObject*   m_pArgs;
    SQVMShared* m_pShared;
    u8          pad_68[0x10];
    u32         m_nTop;
    u8          pad_7C[0x0C];
    SQObject*   m_pStack;
};

struct Vec3
{
    f32 x, y, z;
};

struct ViewSetupObj
{
    u8   pad_00[0xD0];
    Vec3 m_vecOrigin;
    Vec3 m_vecAngles;
};

extern "C"
{
    extern Vec3 g_vecZero_167215060;
    extern void* g_pViewRender_14D4138F0;

    void sub_141055b50(void* errCtx, SQState* s);
    void sub_1408ddb70(const char* fmt, ...);
    Vec3* sub_1407715c0(Vec3* out, s32 a, s32 b);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

static FORCEINLINE s32 PushVec(SQState* s, Vec3 v)
{
    u32 top = s->m_nTop;
    s->m_nTop = top + 1;
    SQObject* dst = &s->m_pStack[top];
    struct SQVecObj
    {
        u32 type;
        f32 x, y, z;
    };
    SQVecObj tmp;
    tmp.type = 0x40000;
    tmp.x = v.x;
    tmp.y = v.y;
    tmp.z = v.z;
    if (dst->type & 0x08000000u)
    {
        u8* pOld = reinterpret_cast<u8*>(dst->p);
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
        if (--(*reinterpret_cast<u32*>(pOld + 8)) == 0)
        {
            typedef void (*Fn)(void*);
            void** vt = *reinterpret_cast<void***>(pOld);
            reinterpret_cast<Fn>(vt[1])(pOld);
        }
    }
    else
    {
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
    }
    return RetOne(s);
}

static FORCEINLINE s32 PushVec3F(SQState* s, f32 x, f32 y, f32 z)
{
    u32 top = s->m_nTop;
    s->m_nTop = top + 1;
    SQObject* dst = &s->m_pStack[top];
    struct SQVecObj
    {
        u32 type;
        f32 x, y, z;
    };
    SQVecObj tmp;
    tmp.type = 0x40000;
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    if (dst->type & 0x08000000u)
    {
        u8* pOld = reinterpret_cast<u8*>(dst->p);
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
        if (--(*reinterpret_cast<u32*>(pOld + 8)) == 0)
        {
            typedef void (*Fn)(void*);
            void** vt = *reinterpret_cast<void***>(pOld);
            reinterpret_cast<Fn>(vt[1])(pOld);
        }
    }
    else
    {
        *reinterpret_cast<SQVecObj*>(dst) = tmp;
    }
    return RetOne(s);
}

static FORCEINLINE s32 GetIntArg(SQObject* arg)
{
    return (arg->type == 0x5000002) ? arg->i : static_cast<s32>(arg->f);
}

// @decomp va=0x1407af700 symbol=SQ_GetVec7715C0_1407AF700 status=matched name=sub_1407af700 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_GetVec7715C0_1407AF700(SQState* s)
{
    SQObject* args = s->m_pArgs;
    s32 b = GetIntArg(&args[2]);
    s32 a = GetIntArg(&args[1]);
    Vec3 tmp;
    Vec3* r = sub_1407715c0(&tmp, a, b);
    Vec3 v = *r;
    return PushVec(s, v);
}

// @decomp va=0x1407b1760 symbol=SQ_ViewSetupGetOrigin_1407B1760 status=matched name=sub_1407b1760 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ViewSetupGetOrigin_1407B1760(SQState* s)
{
    s32 slot = GetIntArg(&s->m_pArgs[1]);
    Vec3 v;
    if (slot >= 1)
    {
        sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
        v = g_vecZero_167215060;
    }
    else
    {
        typedef ViewSetupObj* (*Fn)(void*, s32);
        void** vt = *reinterpret_cast<void***>(g_pViewRender_14D4138F0);
        ViewSetupObj* vs = reinterpret_cast<Fn>(vt[0x70 / 8])(g_pViewRender_14D4138F0, slot);
        if (!vs)
        {
            sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
            v = g_vecZero_167215060;
        }
        else
        {
            v = vs->m_vecOrigin;
        }
    }
    return PushVec(s, v);
}

// @decomp va=0x1407b1620 symbol=SQ_ViewSetupGetAngles_1407B1620 status=matched name=sub_1407b1620 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ViewSetupGetAngles_1407B1620(SQState* s)
{
    s32 slot = GetIntArg(&s->m_pArgs[1]);
    f32 x, y, z;
    if (slot >= 1)
    {
        sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
        x = g_vecZero_167215060.x;
        y = g_vecZero_167215060.y;
        z = g_vecZero_167215060.z;
    }
    else
    {
        typedef ViewSetupObj* (*Fn)(void*, s32);
        void** vt = *reinterpret_cast<void***>(g_pViewRender_14D4138F0);
        ViewSetupObj* vs = reinterpret_cast<Fn>(vt[0x70 / 8])(g_pViewRender_14D4138F0, slot);
        if (!vs)
        {
            sub_1408ddb70("ViewSetup does not exist for given slot: %d\n", slot);
            x = g_vecZero_167215060.x;
            y = g_vecZero_167215060.y;
            z = g_vecZero_167215060.z;
        }
        else
        {
            x = vs->m_vecAngles.x;
            y = vs->m_vecAngles.y;
            z = vs->m_vecAngles.z;
        }
    }
    return PushVec3F(s, x, y, z);
}

} // namespace W14CB1PushVec
