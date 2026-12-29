// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace W14CB1DamageInfo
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
    u32 type;
    u32 pad;
    union
    {
        u64   raw;
        s32   i;
        f32   f;
        void* p;
    };
};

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

struct ScriptDmgInfo
{
    u8   pad_00[0x04];
    Vec3 m_vecA;
    Vec3 m_vecB;
};

struct ScriptDmgWrap
{
    u8             pad_00[0x08];
    ScriptDmgInfo* m_pInfo;
};

extern "C"
{
    extern u8 g_typeTag_142317F20[];
    extern Vec3 g_vecZero_167215060;

    void sub_141055b50(void* errCtx, SQState* s);
    void* sub_141056980(SQState* s, SQObject* obj, void* tag);
    void sub_1408ddb70(const char* msg);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

static FORCEINLINE ScriptDmgWrap* GetDmgWrap(SQState* s)
{
    SQObject obj = s->m_pArgs[1];
    if (obj.type == 0x1000001)
        return nullptr;
    return reinterpret_cast<ScriptDmgWrap*>(sub_141056980(s, &obj, g_typeTag_142317F20));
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

// @decomp va=0x140843b20 symbol=DamageInfo_GetVecA_140843B20 status=matched name=sub_140843b20 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 DamageInfo_GetVecA_140843B20(SQState* s)
{
    ScriptDmgWrap* w = GetDmgWrap(s);
    Vec3 v;
    if (w)
    {
        v = w->m_pInfo->m_vecA;
    }
    else
    {
        sub_1408ddb70("first parameter is not a ScriptDamageInfo object");
        v = g_vecZero_167215060;
    }
    return PushVec(s, v);
}

// @decomp va=0x1408444b0 symbol=DamageInfo_GetVecB_1408444B0 status=matched name=sub_1408444b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 DamageInfo_GetVecB_1408444B0(SQState* s)
{
    ScriptDmgWrap* w = GetDmgWrap(s);
    Vec3 v;
    if (w)
    {
        v = w->m_pInfo->m_vecB;
    }
    else
    {
        sub_1408ddb70("first parameter is not a ScriptDamageInfo object");
        v = g_vecZero_167215060;
    }
    return PushVec(s, v);
}

} // namespace W14CB1DamageInfo
