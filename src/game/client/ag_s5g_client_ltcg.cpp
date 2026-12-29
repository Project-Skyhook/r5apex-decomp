// @decomp-ltcg
// Source Engine client entities: script VM entity queries and table registration helpers (200-399 B).
#include "tier0/platform.h"

namespace
{
struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct SQRef
{
    void** vtbl;
    u32    m_ref;
};

struct SQObj
{
    u32 m_type;
    u32 m_pad;
    union
    {
        s32    m_int;
        float  m_float;
        u64    m_u64;
        SQRef* m_ref;
    };
};

struct SQSharedState
{
    u8    pad_00[0x4428];
    void* m_pErr4428;
    u8    pad_4430[0x08];
    s32   m_err4438;
};

struct SQVM
{
    u8             pad_00[0x54];
    s32            m_stackbase54;
    SQObj*         m_stackbasePtr58;
    SQSharedState* m_ss60;
    u8             pad_68[0x10];
    u32            m_top78;
    u8             pad_7C[0x0C];
    SQObj*         m_stack88;
};

struct Mgr8A3
{
    u8    pad_00[0x08];
    SQVM* m_vm08;
};

struct EntSQVtbl
{
    u8 pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
};
struct EntSQ
{
    EntSQVtbl* vtbl;
    u8         pad_08[0x728];
    u8         m_b730;
    u8         pad_731[0x38F];
    u32*       m_arrAC0;
    u8         pad_AC8[0x10];
    s32        m_countAD8;
};

struct DataFieldDesc
{
    u8  pad_00[0x08];
    s32 m_type08;
};
struct DataTable
{
    s32            m_numFields00;
    u32            m_pad04;
    DataFieldDesc* m_fields08;
};

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];

    extern void sub_1408a31b0(Mgr8A3* self);
    extern s32 g_Count8A3_164c68cf8;
    extern const char** g_List8A3_164c68ce0;

    extern EntSQ** g_EntsF00_14231eb30;
    extern s32 g_CountF00_14231eb48;
    extern DataTable* g_TblF3F_167ed8588;

    extern void sub_141061a50(SQVM* vm, const char* s, s32 len);
    extern void sub_141064250(SQVM* vm, s32 idx);
    extern void sub_141062040(SQVM* vm, s32 zero);
    extern SQObj* sub_1407d9330(EntSQ* ent);
    extern void sub_1410621f0(SQVM* vm, s32 idx);
    extern void sub_141055b50(void* err, SQVM* vm);
    extern bool sub_14082d8a0(s32 a, s32 b);
    extern void sub_14109aed0(SQVM* vm, SQObj* src, SQObj* dst);
    extern void sub_1410833a0(SQVM* vm, const char* fmt, const char* exp, const char* got);
    extern s32 sub_140841f60(DataTable* tbl, s32 zero, const char* name);
    extern void sub_141061c70(SQVM* vm, s32 val);
    extern void sub_1408ddb70(const char* fmt, ...);
}

static FORCEINLINE void ReleaseRef(SQRef* ref)
{
    if (--ref->m_ref == 0)
        ((void(*)(SQRef*))ref->vtbl[1])(ref);
}

static FORCEINLINE void PushObj(SQVM* vm, const SQObj& obj)
{
    if (obj.m_type & 0x8000000)
        ++obj.m_ref->m_ref;
    u32 top = vm->m_top78;
    vm->m_top78 = top + 1;
    SQObj* dst = &vm->m_stack88[top];
    if (obj.m_type & 0x8000000)
        ++obj.m_ref->m_ref;
    if (dst->m_type & 0x8000000)
    {
        SQRef* old = dst->m_ref;
        *dst = obj;
        ReleaseRef(old);
    }
    else
    {
        *dst = obj;
    }
    if (obj.m_type & 0x8000000)
        ReleaseRef(obj.m_ref);
}

static FORCEINLINE s32 ReturnCheck(SQVM* vm, s32 ret)
{
    if (!vm->m_ss60->m_err4438)
        return ret;
    sub_141055b50(vm->m_ss60->m_pErr4428, vm);
    return -1;
}

static FORCEINLINE EntSQ* GetEnt(const u32& h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntHandleEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
        if (e->m_SerialNumber == (s32)(h >> 16))
            return (EntSQ*)e->m_pEntity;
    }
    return nullptr;
}
} // namespace

// @decomp va=0x1408a35e0 symbol=sub_1408a35e0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_1408a35e0(Mgr8A3* self)
{
    sub_1408a31b0(self);
    s32 n = g_Count8A3_164c68cf8;
    SQVM* vm = self->m_vm08;
    for (s32 i = 1; i < n; ++i)
    {
        sub_141061a50(vm, g_List8A3_164c68ce0[i * 36], -1);
        SQObj obj;
        obj.m_type = 0x5000002;
        obj.m_pad = 0;
        obj.m_u64 = 0;
        obj.m_int = i;
        u32 top = vm->m_top78;
        vm->m_top78 = top + 1;
        SQObj* slot = &vm->m_stack88[top];
        if (slot->m_type & 0x8000000)
        {
            SQRef* ref = slot->m_ref;
            *slot = obj;
            if (--ref->m_ref == 0)
                ((void(*)(SQRef*))ref->vtbl[1])(ref);
        }
        else
        {
            *slot = obj;
        }
        sub_141064250(vm, -3);
    }
}

// @decomp va=0x1408f00d0 symbol=sub_1408f00d0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1408f00d0(SQVM* vm)
{
    sub_141062040(vm, 0);
    EntSQ** arr = (g_CountF00_14231eb48 > 0) ? g_EntsF00_14231eb30 : nullptr;
    for (s32 i = 0; i < g_CountF00_14231eb48; ++i)
    {
        EntSQ* ent = arr[i];
        if (!ent->m_b730 && ent->vtbl->GetTeam(ent) != 1)
        {
            SQObj* p = sub_1407d9330(ent);
            if (p)
            {
                SQObj obj = *p;
                PushObj(vm, obj);
                sub_1410621f0(vm, -2);
            }
        }
    }
    return ReturnCheck(vm, 1);
}

// @decomp va=0x1408ccfb0 symbol=sub_1408ccfb0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1408ccfb0(SQVM* vm, s32 team, bool useFilter)
{
    sub_141062040(vm, 0);
    EntSQ** arr = (g_CountF00_14231eb48 > 0) ? g_EntsF00_14231eb30 : nullptr;
    for (s32 i = 0; i < g_CountF00_14231eb48; ++i)
    {
        EntSQ* ent = arr[i];
        if (!ent->m_b730)
        {
            s32 t = ent->vtbl->GetTeam(ent);
            bool match;
            if (useFilter)
                match = sub_14082d8a0(team, t);
            else if (team == -1)
                match = true;
            else if (team == -2)
                match = (t != 1);
            else
                match = (team == t);
            if (match)
            {
                SQObj* p = sub_1407d9330(ent);
                if (p)
                {
                    SQObj obj = *p;
                    PushObj(vm, obj);
                    sub_1410621f0(vm, -2);
                }
            }
        }
    }
    return 1;
}

// @decomp va=0x1406d99c0 symbol=sub_1406d99c0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1406d99c0(EntSQ* self, SQVM* vm)
{
    sub_141062040(vm, 0);
    for (s32 i = 0; i < self->m_countAD8; ++i)
    {
        EntSQ* ent = GetEnt(self->m_arrAC0[i]);
        if (ent)
        {
            SQObj* p = sub_1407d9330(ent);
            if (p)
            {
                SQObj obj = *p;
                PushObj(vm, obj);
                sub_1410621f0(vm, -2);
            }
        }
    }
    return 1;
}

// @decomp va=0x1408f3e50 symbol=sub_1408f3e50 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1408f3e50(SQVM* vm)
{
    SQObj* slot = &vm->m_stackbasePtr58[1];
    const char* name = nullptr;
    if (slot->m_type != 0x8000010)
    {
        SQObj tmp = { 0x1000001, 0, { 0 } };
        sub_14109aed0(vm, slot, &tmp);
        sub_1410833a0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", (const char*)tmp.m_ref + 0x40);
        if (tmp.m_type & 0x8000000)
            if (--tmp.m_ref->m_ref == 0)
                ((void(*)(SQRef*))tmp.m_ref->vtbl[1])(tmp.m_ref);
    }
    else
    {
        name = (const char*)slot->m_ref + 0x40;
    }
    s32 ret;
    DataTable* tbl = g_TblF3F_167ed8588;
    if (tbl && tbl->m_numFields00 > 0 && tbl->m_fields08[0].m_type08 == 4)
    {
        s32 idx = sub_140841f60(tbl, 0, name);
        if (idx >= 0)
        {
            sub_141061c70(vm, idx);
            ret = 1;
            goto done;
        }
    }
    sub_1408ddb70("The specified colorName string %s was not found in the colorpalette table.", name);
    ret = -1;
done:
    return ReturnCheck(vm, ret);
}
