// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>

// --- Merged from c_client_ops_ltcg_17.cpp ---
namespace ag_u0 {
// Client entity LTCG Squirrel boolean query wrapper.

namespace AgW6kSqLtcg5
{

struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    bool __fastcall sub_14089d530(void*, s32, bool);
    void __fastcall PushBool_141061cd0(SQVM*, u32);
    void __fastcall sub_141055b50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_sq_ltcg5(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

} // namespace AgW6kSqLtcg5

using namespace AgW6kSqLtcg5;

// @decomp va=0x1408facf0 symbol=sub_1408facf0 status=cleaned name=sub_1408facf0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1408facf0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 rawFlag = base[3].i;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    void* obj = sub_141056980(vm, &arg1, &g_SQType_141f30cf0);
    PushBool_141061cd0(vm, sub_14089d530(obj, idx, rawFlag != 0));
    return Finish(vm, 1);
}
} // namespace ag_u0

// --- Merged from c_client_ops_ltcg_18.cpp ---
namespace ag_u1 {
// Client entity LTCG trace and hitbox Squirrel bindings.

namespace AgW6kTraceHitboxLtcg
{

struct Vec3 { float x, y, z; };

struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

struct Ent58 { u8 pad[0x10]; void** vtbl10; };
struct EntVtbl { u8 pad[0x550]; u8* (*AsPlayer)(void*); };
struct EntObj { EntVtbl* vtbl; };

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM* /*vm*/, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

extern "C"
{
    extern u8 g_SQType_141f30cf0;
    extern void* g_pSysA_14d40b3b0;
    extern void* g_pSysB_14d415040;
    extern void* g_pModel_14d413e20;
    void __fastcall Warning_1408ddb70(const char*, ...);
    void __fastcall PushBool_141061cd0(SQVM*, u32);
    void __fastcall sub_141055b50(void*, SQVM*);
    s32* __fastcall GetOut_1408b7a60(SQVM*);
    s32 __fastcall TraceRay_1408ad8d0(s32, const Vec3*, const Vec3*, void*, s32, s32, s32, s32);
    s32 __fastcall TraceHull_1408ad720(s32, const Vec3*, const Vec3*, const Vec3*, const Vec3*, s32, void*, s32, s32, s32);
}

extern "C" __declspec(dllexport) void* __keep_ag_w6k_trace_hitbox_ltcg(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 SQGetOptInt(const SQVal* v, s32 def)
{
    if (v->type & 0x04000000u)
        return (v->type == 0x05000004u) ? static_cast<s32>(v->f) : v->i;
    return def;
}

static FORCEINLINE const Vec3* SQGetOptVec(const SQVal* v)
{
    return (v->type == 0x40000u) ? reinterpret_cast<const Vec3*>(reinterpret_cast<const u8*>(v) + 4) : nullptr;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055b50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool HasHitboxFlag(Ent58* ent, s32 idx)
{
    void* model = reinterpret_cast<void* (*)(void*)>(ent->vtbl10[0x58 / 8])(&ent->vtbl10);
    if (!model)
        return false;
    void* sys = g_pModel_14d413e20;
    u8* hdr = reinterpret_cast<u8* (*)(void*, void*)>((*reinterpret_cast<void***>(sys))[0xf8 / 8])(sys, model);
    if (!hdr)
        return false;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xb0);
    for (s32 i = 0; i < count; ++i)
    {
        u8* set = hdr + *reinterpret_cast<s32*>(hdr + 0xb4) + static_cast<s64>(i) * 0xc;
        if (*reinterpret_cast<s32*>(set + 4) > idx)
        {
            u8* box = set + 8 + *reinterpret_cast<s32*>(set + 8) + static_cast<s64>(idx) * 0x2c;
            if (box[0x1c] & 2)
                return true;
        }
    }
    return false;
}

static FORCEINLINE u8* AsPlayerHelper(EntObj* ent)
{
    if (!ent)
        return nullptr;
    return ent->vtbl->AsPlayer(ent);
}

static FORCEINLINE bool ParseIgnore(SQVM* vm, SQVal* slot, void** out)
{
    if (slot->type == 0x01000001u)
        return true;
    SQVal tmp = *slot;
    void* ent = sub_141056980(vm, &tmp, &g_SQType_141f30cf0);
    if (!ent)
        return false;
    *out = ent;
    return true;
}

} // namespace AgW6kTraceHitboxLtcg

using namespace AgW6kTraceHitboxLtcg;

extern "C" {

// @decomp va=0x1407b0760 symbol=sub_1407b0760 status=cleaned name=sub_1407b0760 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407b0760(SQVM* vm)
{
    SQVal arg1 = vm->stackBase[1];
    EntObj* ent = static_cast<EntObj*>(sub_141056980(vm, &arg1, &g_SQType_141f30cf0));
    u8* player = AsPlayerHelper(ent);
    void* sysA = g_pSysA_14d40b3b0;
    reinterpret_cast<void (*)(void*, const char*)>((*reinterpret_cast<void***>(sysA))[0x338 / 8])(sysA, "UI_Menu_Accept");
    void* sysB = g_pSysB_14d415040;
    reinterpret_cast<void (*)(void*, void*)>((*reinterpret_cast<void***>(sysB))[0x5e8 / 8])(sysB, *reinterpret_cast<void**>(player + 0x2220));
    return Finish(vm, 0);
}

// @decomp va=0x1408f92a0 symbol=sub_1408f92a0 status=cleaned name=sub_1408f92a0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f92a0(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    Ent58* ent = static_cast<Ent58*>(sub_141056980(vm, &arg1, &g_SQType_141f30cf0));
    PushBool_141061cd0(vm, HasHitboxFlag(ent, idx));
    return Finish(vm, 1);
}

// @decomp va=0x1408b7b30 symbol=sub_1408b7b30 status=cleaned name=sub_1408b7b30 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408b7b30(SQVM* vm, s32 traceType, s32 extraFlag)
{
    SQVal* base = vm->stackBase;
    s32 nargs = vm->top - vm->topBase;
    const Vec3* start = SQGetOptVec(&base[1]);
    const Vec3* end = SQGetOptVec(&base[2]);
    void* ignore = nullptr;
    if (nargs >= 4 && !ParseIgnore(vm, &base[3], &ignore))
    {
        Warning_1408ddb70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
    s32 mask = 0x2400b;
    if (nargs >= 5)
        mask = SQGetOptInt(&vm->stackBase[4], mask);
    s32 colGroup = 0;
    if (nargs >= 6)
        colGroup = SQGetOptInt(&vm->stackBase[5], colGroup);
    s32* out = GetOut_1408b7a60(vm);
    *out = TraceRay_1408ad8d0(traceType, start, end, ignore, mask, colGroup, extraFlag, 0);
    return 1;
}

// @decomp va=0x1408b7c90 symbol=sub_1408b7c90 status=cleaned name=sub_1408b7c90 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408b7c90(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 nargs = vm->top - vm->topBase;
    const Vec3* start = SQGetOptVec(&base[1]);
    const Vec3* end = SQGetOptVec(&base[2]);
    const Vec3* mins = SQGetOptVec(&base[3]);
    const Vec3* maxs = SQGetOptVec(&base[4]);
    void* ignore = nullptr;
    if (nargs >= 4 && !ParseIgnore(vm, &base[5], &ignore))
    {
        Warning_1408ddb70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
    s32 mask = 0x2400b;
    if (nargs >= 7)
        mask = SQGetOptInt(&vm->stackBase[4], mask);
    s32 colGroup = 0;
    if (nargs >= 8)
        colGroup = SQGetOptInt(&vm->stackBase[5], colGroup);
    s32* out = GetOut_1408b7a60(vm);
    *out = TraceHull_1408ad720(0x17, start, end, mins, maxs, mask, ignore, colGroup, 0, 3);
    return 1;
}

} // extern "C"
} // namespace ag_u1

// --- Merged from c_client_ops_ltcg_2.cpp ---
namespace ag_u2 {
// Client entities: scalar deleting destructors for singleton client entities.

namespace EntityDtorCluster
{
struct IMemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct EntityBase
{
    void* m_pVtbl00; // +0x00
    u8 m_pad08[0x08];
    void* m_pVtbl10; // +0x10
    void* m_pVtbl18; // +0x18
    void* m_pVtbl20; // +0x20
    void* m_pVtbl28; // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* MemAlloc_Bootstrap_140462930();
extern "C" void MemAlloc_FreeSized_1401B3280(void* ptr, size_t size);

extern "C" void* g_pSingleton_14D414740;
extern "C" void* g_Vtbl00_1413E3980;
extern "C" void* g_Vtbl10_1413D27C0;
extern "C" void* g_Vtbl18_1413DD4D8;
extern "C" void* g_Vtbl20_1413D7950;
extern "C" void* g_Vtbl28_1413D84E0;
extern "C" void EntityBase_Dtor_140616890(EntityBase* self);

extern "C" void* g_pSingleton_16859E480;
extern "C" void* g_Vtbl00_1414554B8;
extern "C" void* g_Vtbl10_141452BE8;
extern "C" void* g_Vtbl18_141455C48;
extern "C" void* g_Vtbl20_14144D278;
extern "C" void* g_Vtbl28_141453668;
extern "C" void EntityBase_Dtor_140888D20(EntityBase* self);

static DECOMP_FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Bootstrap_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    return alloc;
}

template<size_t Size>
static DECOMP_FORCEINLINE void* DeleteEntity(EntityBase* self, u32 flags)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
        {
            IMemAlloc* alloc = GetMemAlloc();
            alloc->vtbl->Free(alloc, self);
        }
        else
        {
            MemAlloc_FreeSized_1401B3280(self, Size);
        }
    }
    return self;
}
} // namespace EntityDtorCluster

using namespace EntityDtorCluster;

// @decomp va=0x14068d590 symbol=ClientEntity_ScalarDtor_14068D590 status=cleaned name=ClientEntity_ScalarDtor_14068D590 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntity_ScalarDtor_14068D590(EntityBase* self, u32 flags)
{
    self->m_pVtbl00 = &g_Vtbl00_1413E3980;
    g_pSingleton_14D414740 = nullptr;
    self->m_pVtbl10 = &g_Vtbl10_1413D27C0;
    self->m_pVtbl18 = &g_Vtbl18_1413DD4D8;
    self->m_pVtbl20 = &g_Vtbl20_1413D7950;
    self->m_pVtbl28 = &g_Vtbl28_1413D84E0;
    EntityBase_Dtor_140616890(self);
    return DeleteEntity<0x3080>(self, flags);
}

// @decomp va=0x14088ac40 symbol=ClientEntity_ScalarDtor_14088AC40 status=cleaned name=ClientEntity_ScalarDtor_14088AC40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntity_ScalarDtor_14088AC40(EntityBase* self, u32 flags)
{
    self->m_pVtbl00 = &g_Vtbl00_1414554B8;
    g_pSingleton_16859E480 = nullptr;
    self->m_pVtbl10 = &g_Vtbl10_141452BE8;
    self->m_pVtbl18 = &g_Vtbl18_141455C48;
    self->m_pVtbl20 = &g_Vtbl20_14144D278;
    self->m_pVtbl28 = &g_Vtbl28_141453668;
    EntityBase_Dtor_140888D20(self);
    return DeleteEntity<0x0D80>(self, flags);
}
} // namespace ag_u2

// --- Merged from c_client_ops_ltcg_3.cpp ---
namespace ag_u3 {
// Source Engine client entities: script VM entity queries and table registration helpers (200-399 B).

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
} // namespace ag_u3

// --- Merged from c_client_ops_ltcg_4.cpp ---
namespace ag_u4 {
// Client entities: bone accessors, lock-free ring queues, effect flags, callback registration,
// entity list lookups, Squirrel boolean setters, bitstream writers, resource cost checks,
// entity handle helpers, UI button flags, and engine proxy/helper routines.

namespace AgW1bClientEntities
{

struct CGlobalVarsBase
{
    u8 m_pad00[0x10];
    u32 m_flCurTimeBits; // +0x10
};

struct Vec3
{
    float x, y, z;
};

struct EntityHandle
{
    union
    {
        u32 raw;
        struct
        {
            u16 index;
            u16 serial;
        };
    };
};

struct EntHandleEntry
{
    u8* ptr;
    s32 serial;
    u8 pad[20];
};

struct AllocBlock
{
    u8 m_pad00[0x08];
    u8* m_pBase;   // +0x08
    u32 m_nOffset; // +0x10
};

struct SQVM_Shared
{
    u8 m_pad00[0x4428];
    void* m_pStack;  // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nError;    // +0x4438
};

struct SQVM
{
    u8 m_pad00[0x58];
    u8* m_pArgs;            // +0x58
    SQVM_Shared* m_pShared; // +0x60
};

struct BitWriter
{
    u8* m_pBuf;      // +0x00
    u32 m_pad08;
    s32 m_nMaxBits;  // +0x0c
    s32 m_nCurBit;   // +0x10
    u8 m_bOverflow;  // +0x14
};

struct VecPtr
{
    void** m_pMemory;
    u8 m_pad08[0x10];
    s32 m_Size;
};
static_assert(offsetof(VecPtr, m_Size) == 0x18, "Vector count offset");

struct Node24
{
    u8 pad[0x10];
    u16 prev;
    u16 next;
    u32 pad14;
};

struct List24
{
    Node24* m_pMemory;
    s32 m_nAllocCount;
    s32 m_nGrowSize;
    u16 m_pad10[4];
    u16 m_Head;      // +0x18
    u16 m_Tail;      // +0x1a
    u16 m_FirstFree; // +0x1c
    u16 m_ElemCount; // +0x1e
    u16 m_NumAlloc;  // +0x20
    u16 m_LastAlloc; // +0x22
};

struct EntVtbl_24 { u8 pad[0x328]; void (*OnChange)(void*); };
struct Ent24 { EntVtbl_24* vtbl; };

struct CascadeVtbl { u8 pad[0x1e8]; void (*SetCascade)(void*, u8); };
struct CascadeSys { CascadeVtbl* vtbl; };

struct EntitySubVtbl { u8 pad[0x58]; void* (*GetModel)(void*); };
struct EntitySub { EntitySubVtbl* vtbl; };

struct ModelSysVtbl { u8 pad[0xf8]; u8* (*GetData)(void*, void*); };
struct ModelSys { ModelSysVtbl* vtbl; };

struct Vtbl62D { u8 pad[0x550]; u8* (*AsPlayer)(void*); };
struct Obj62D { Vtbl62D* vtbl; };

struct Vtbl8B1 { u8 pad[0x30]; void* (*Get)(void*); };
struct Obj8B1 { Vtbl8B1* vtbl; };

struct Vtbl730 { u8 pad[0x108]; u8* (*GetKey)(void*); };
struct Obj730 { Vtbl730* vtbl; };

struct Vtbl6FA { u8 pad[0x130]; void (*Init)(void*); };
struct Sys6FA { Vtbl6FA* vtbl; };

struct Cam6FAVtbl { u8 pad[0x70]; void (*Update)(void*, void*); };
struct Cam6FA { Cam6FAVtbl* vtbl; u8 pad[0x48]; void* target; };

struct CURLButton
{
    struct Vtbl
    {
        u8 pad00[0x1f8];
        bool (*IsEnabled)(CURLButton*);
        u8 pad200[0x40];
        void (*InvalidateLayout)(CURLButton*, bool, bool);
        u8 pad248[0x6a0];
        void (*RecalculateDepressedState)(CURLButton*);
    };
    Vtbl* vtbl;
    u8 pad08[0x316];
    u16 m_nButtonFlags;
};

struct Vtbl925 { u8 pad[0x690]; const char* (*GetName)(void*); };
struct Sys925 { Vtbl925* vtbl; };

struct VtblWater { u8 pad[0xb8]; void (*GetDist)(void*, float*, float*); };
struct SysWater { VtblWater* vtbl; };

struct MatVtbl { u8 pad[0x3b8]; void (*SetFloat)(void*, u16, float); };
struct MatObj { MatVtbl* vtbl; };

extern "C"
{
    extern CGlobalVarsBase* g_pGlobals_14171F448;
    extern u8* g_pEntFlags_141720698;
    extern s32 g_RingWrite_142313778;
    extern s32 g_RingCommit_142313774;
    extern u32 g_RingBuf_142303770[];
    extern s32 g_AllocCur_1635A7310;
    extern s64 g_AllocPeak_1635A7318;
    extern s32 g_ListCount_16447CB30;
    extern u8** g_pListItems_16447CB18;
    extern u8 g_ScriptFlagA_14D4108BD;
    extern u8 g_ScriptFlagB_14D413E14;
    extern u8 g_ScriptFlagC_14D46CBDB;

    extern volatile EntityHandle g_GlobalHandleA_14172E9CC;
    extern volatile EntityHandle g_GlobalHandleB_141732B04;
    extern EntHandleEntry g_EntHandles_141F33F58[];

    extern void* g_Vtbl692_1413CFA50;
    extern void* g_Vtbl692_1413D2948;
    extern void* g_Vtbl692_1413E7718;
    extern void* g_Vtbl692_1413D0488;
    extern void* g_Vtbl692_1413D1F20;
    extern VecPtr g_Vec692_16434DC70;
    extern u8 g_Bitset_1646E4680[];
    extern u8 g_BitMgr_164713300[];
    extern char g_Spaces_16A2E1830[];
    extern List24 g_List70E_1422CDE10;
    extern ModelSys* g_pModelSys_14D413E20;
    extern CascadeSys* g_pCascadeSys_14D40B378;
    extern void* g_pCascadeEnt_14D413E28;
    extern char g_Buf789_16A2B1E70[0x40];
    extern const char g_Empty_141324120[];
    extern const char g_Str868A_14145A720[];
    extern const char g_Str868B_14145A770[];
    extern const char g_Str8B1_141462378[];
    extern Sys6FA g_Sys6FA_1422D0710;
    extern Cam6FA* g_pCam6FA_1422C5AB8;
    extern Sys925* g_pSys925_14D415040;
    extern SysWater* g_pWaterSys_14D4138F0;
    extern const char g_Warn_141411D48[];
    extern void* g_Dispatcher_14D4138F0;

    float GetBoneFloatImpl_1401D6100(void* hdr, s32 idx, u8* out);
    AllocBlock* AllocBlock_1403DE660(void* pool, s32 size, s32 align);
    void PoolInit_14026AA50();
    void CallbackFn_140649D10();
    void Script_SetError_141055B50(void* stack, SQVM* v);
    void BitWriter_WriteBits_14046D090(BitWriter* bw, u32 val, s32 numBits);
    bool CheckResourceValid_14084BE90(u8* self);
    void DestroyBase_1405EB920(void* self);
    void FreeBitNode_140436450(void* mgr, s32 idx);
    void Warning_1408DDB70(const char* fmt, ...);
    u64 GetMask787_140786140();
    void V_snprintf_14047CBE0(char* dst, s32 len, const char* fmt, ...);
    bool CheckBase618_1406183C0(void* self);
    bool CheckA_140869210(void* self);
    bool CheckB_140869300(void* self);
    bool Check62D_1407C4E40(u8* ent);
    void Base5FB_14061DF10(u8* self);
    void Init5FB_1407D7A20(u8* base);
    void Link5FB_14061AD80(u8* base, u8* owner);
    void Notify6FA_140681230(u8* ent);
}

static __forceinline s32 CheckVMReturn(SQVM* v, s32 ret)
{
    SQVM_Shared* sh = v->m_pShared;
    if (sh->m_nError == 0)
        return ret;
    Script_SetError_141055B50(sh->m_pStack, v);
    return -1;
}

static __forceinline u8* LookupLocalA()
{
    u32 h = g_GlobalHandleA_14172E9CC.raw;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == g_GlobalHandleA_14172E9CC.serial)
            return e->ptr;
    }
    return nullptr;
}

static __forceinline u8* LookupLocalB()
{
    u32 h = g_GlobalHandleB_141732B04.raw;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == g_GlobalHandleB_141732B04.serial)
            return e->ptr;
    }
    return nullptr;
}

static __forceinline u8* LookupEnt(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == static_cast<s32>(h >> 16))
            return e->ptr;
    }
    return nullptr;
}

static __forceinline u8* LookupEntS32(s32 h)
{
    if (h == -1)
        return nullptr;
    EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
    return (e->serial == (static_cast<u32>(h) >> 16)) ? e->ptr : nullptr;
}

static __forceinline void SetFlag100(u8* self)
{
    u32* flags = reinterpret_cast<u32*>(g_pEntFlags_141720698 + 0x40);
    s32 idx = *reinterpret_cast<s32*>(self + 0x4d8);
    if ((flags[idx] & 0x100u) == 0 && *reinterpret_cast<u32*>(self + 0x3ec) != 0x100u)
    {
        *reinterpret_cast<u32*>(self + 0x3ec) = 0x100u;
        reinterpret_cast<Ent24*>(self)->vtbl->OnChange(self);
    }
}

static __forceinline s32 FindPtrVec(VecPtr* vec, void* elem)
{
    for (s32 i = 0; i < vec->m_Size; ++i)
    {
        if (vec->m_pMemory[i] == elem)
            return i;
    }
    return -1;
}

static __forceinline void FindAndFastRemove(VecPtr* vec, void* elem)
{
    s32 idx = FindPtrVec(vec, elem);
    if (idx != -1 && vec->m_Size > 0)
    {
        if (idx != vec->m_Size - 1)
            vec->m_pMemory[idx] = vec->m_pMemory[vec->m_Size - 1];
        --vec->m_Size;
    }
}

} // namespace AgW1bClientEntities

using namespace AgW1bClientEntities;

// @decomp va=0x1405c37a0 symbol=GetGlobalEntIndexA_1405C37A0 status=cleaned name=sub_1405c37a0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetGlobalEntIndexA_1405C37A0()
{
    u8* ent = LookupLocalA();
    return ent ? *reinterpret_cast<s32*>(ent + 0x38) : 0;
}

// @decomp va=0x1405f9cf0 symbol=GetBoneFloat_1405F9CF0 status=cleaned name=sub_1405f9cf0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetBoneFloat_1405F9CF0(u8* self, u8* hdr, s32 idx)
{
    if (!hdr)
        return 0.1f;
    u8* ext = *reinterpret_cast<u8**>(hdr + 0x10);
    s32 count = (!ext) ? *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(hdr + 0x08) + 0xc0) : *reinterpret_cast<s32*>(ext + 0x20);
    if (idx >= count || idx < 0)
        return 0.1f;
    return GetBoneFloatImpl_1401D6100(hdr, idx, self + 0xf34);
}

// @decomp va=0x1405fb440 symbol=C_BoneFollower_vfunc7_1405FB440 status=cleaned name=C_BoneFollower::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BoneFollower_vfunc7_1405FB440(u8* self, s32 mode)
{
    Base5FB_14061DF10(self);
    if (mode == 1)
    {
        Init5FB_1407D7A20(self - 0x18);
        u8* owner = LookupEntS32(*reinterpret_cast<s32*>(self + 0x424));
        Link5FB_14061AD80(self - 0x18, owner);
    }
}

// @decomp va=0x1405fb4c0 symbol=C_BoneFollower_vfunc223_1405FB4C0 status=cleaned name=C_BoneFollower::vfunc_223 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BoneFollower_vfunc223_1405FB4C0(u8* self)
{
    if (!self[0x55])
    {
        self[0x55] = 1;
        s32 idx = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_RingWrite_142313778), 1);
        g_RingBuf_142303770[idx & 0x3fff] = *reinterpret_cast<u32*>(self + 0x08);
        do
        {
            _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&g_RingCommit_142313774), idx + 1, idx);
        } while (static_cast<u32>(idx) >= static_cast<u32>(g_RingCommit_142313774));
    }
}

// @decomp va=0x140617040 symbol=Shared_VFunc_617040_140617040 status=cleaned name=shared_vfunc_617040 subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_VFunc_617040_140617040(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x7ac) = g_pGlobals_14171F448->m_flCurTimeBits;
    SetFlag100(self);
}

// @decomp va=0x140618460 symbol=Shared_VFunc_618460_140618460 status=cleaned name=shared_vfunc_618460 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Shared_VFunc_618460_140618460(u8* self)
{
    if (self[0x441] == 0xa)
        return false;
    u8* ent = LookupLocalA();
    if (ent && (*reinterpret_cast<u64*>(self + 0x9d8) & *reinterpret_cast<u64*>(ent + 0x9e8)) == 0)
        return false;
    return CheckBase618_1406183C0(self - 0x10);
}

// @decomp va=0x14062d4f0 symbol=C_CombatWeaponClone_vfunc68_14062D4F0 status=cleaned name=C_CombatWeaponClone::vfunc_68 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_CombatWeaponClone_vfunc68_14062D4F0(u8* self)
{
    u8* data = *reinterpret_cast<u8**>(self + 0x1338);
    u8* ent = LookupEnt(*reinterpret_cast<u32*>(data + 0x1300));
    if (ent)
    {
        u8* player = reinterpret_cast<Obj62D*>(ent)->vtbl->AsPlayer(ent);
        if (player && Check62D_1407C4E40(player))
            return true;
    }
    return Check62D_1407C4E40(self);
}

// @decomp va=0x140633550 symbol=C_CascadeLight_vfunc24_140633550 status=cleaned name=C_CascadeLight::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CascadeLight_vfunc24_140633550(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x7ac) = g_pGlobals_14171F448->m_flCurTimeBits;
    SetFlag100(self);
    g_pCascadeEnt_14D413E28 = self;
    g_pCascadeSys_14D40B378->vtbl->SetCascade(g_pCascadeSys_14D40B378, self[0xa2d]);
}

// @decomp va=0x140648bf0 symbol=C_StatueProp_vfunc24_140648BF0 status=cleaned name=C_StatueProp::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_StatueProp_vfunc24_140648BF0(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x7ac) = g_pGlobals_14171F448->m_flCurTimeBits;
    SetFlag100(self);
    *reinterpret_cast<u16*>(self + 0x3c) |= 2;
}

// @decomp va=0x140649d20 symbol=RegisterCallback_140649D20 status=cleaned name=sub_140649d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterCallback_140649D20()
{
    AllocBlock* b = AllocBlock_1403DE660(reinterpret_cast<void*>(&PoolInit_14026AA50), 8, 7);
    *reinterpret_cast<void**>(b->m_pBase + b->m_nOffset) = reinterpret_cast<void*>(&CallbackFn_140649D10);
    s32 cur = g_AllocCur_1635A7310 + 8;
    s64 delta = static_cast<s64>(static_cast<u32>(cur)) - static_cast<s64>(static_cast<u32>(g_AllocPeak_1635A7318));
    g_AllocCur_1635A7310 = cur;
    _InterlockedExchangeAdd64(&g_AllocPeak_1635A7318, delta);
}

// @decomp va=0x140692980 symbol=DtorUnregister_140692980 status=cleaned name=sub_140692980 subsys=client_entities
extern "C" DECOMP_NOINLINE void DtorUnregister_140692980(u8* self)
{
    u8 bReg = self[0x1300];
    *reinterpret_cast<void**>(self + 0x00) = &g_Vtbl692_1413CFA50;
    *reinterpret_cast<void**>(self + 0x10) = &g_Vtbl692_1413D2948;
    *reinterpret_cast<void**>(self + 0x18) = &g_Vtbl692_1413E7718;
    *reinterpret_cast<void**>(self + 0x20) = &g_Vtbl692_1413D0488;
    *reinterpret_cast<void**>(self + 0x28) = &g_Vtbl692_1413D1F20;
    if (bReg)
        FindAndFastRemove(&g_Vec692_16434DC70, self);
    DestroyBase_1405EB920(self);
}

// @decomp va=0x1406fac30 symbol=UpdateCam6FA_1406FAC30 status=cleaned name=sub_1406fac30 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateCam6FA_1406FAC30()
{
    g_Sys6FA_1422D0710.vtbl->Init(&g_Sys6FA_1422D0710);
    u8* local = LookupLocalA();
    if (local)
        Notify6FA_140681230(local);
    g_pCam6FA_1422C5AB8->vtbl->Update(g_pCam6FA_1422C5AB8, g_pCam6FA_1422C5AB8->target);
}

// @decomp va=0x14070e940 symbol=UtlList24_Unlink_14070E940 status=cleaned name=sub_14070e940 subsys=client_entities
extern "C" DECOMP_NOINLINE void UtlList24_Unlink_14070E940(void*, u16 elem)
{
    List24& list = g_List70E_1422CDE10;
    if (elem >= static_cast<u16>(list.m_nAllocCount) || elem > list.m_LastAlloc)
        return;
    Node24* node = &list.m_pMemory[elem];
    if (node->prev == elem)
        return;
    if (node->prev != 0xffffu)
        list.m_pMemory[node->prev].next = node->next;
    else
        list.m_Head = node->next;
    if (node->next != 0xffffu)
        list.m_pMemory[node->next].prev = node->prev;
    else
        list.m_Tail = node->prev;
    node->next = elem;
    node->prev = elem;
    --list.m_ElemCount;
}

// @decomp va=0x14071c660 symbol=ReleaseBitNode_14071C660 status=cleaned name=sub_14071c660 subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseBitNode_14071C660(u8* node)
{
    u8 id = node[0];
    u64* w1 = reinterpret_cast<u64*>(g_Bitset_1646E4680 + 0x2ec20) + (id >> 6);
    *w1 &= ~(1ULL << (id & 63));
    u16 ref = --(*reinterpret_cast<u16*>(node + 4));
    node[6] = 3;
    if (ref == 0)
    {
        s32 full = *reinterpret_cast<s32*>(node);
        u8 id2 = static_cast<u8>(full);
        u64* w2 = reinterpret_cast<u64*>(g_Bitset_1646E4680 + 0x2ec40) + (id2 >> 6);
        *w2 &= ~(1ULL << (id2 & 63));
        FreeBitNode_140436450(g_BitMgr_164713300, full);
    }
}

// @decomp va=0x140730750 symbol=CompareEntries730_140730750 status=cleaned name=sub_140730750 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareEntries730_140730750(u8** pa, u8** pb)
{
    u8* a = *pa;
    u8* b = *pb;
    u8* ea = LookupEntS32(*reinterpret_cast<s32*>(a + 0x7b0));
    u8* ka = ea ? reinterpret_cast<Obj730*>(ea)->vtbl->GetKey(ea) : nullptr;
    u8* eb = LookupEntS32(*reinterpret_cast<s32*>(b + 0x7b0));
    u8* kb = eb ? reinterpret_cast<Obj730*>(eb)->vtbl->GetKey(eb) : nullptr;
    if (ka != kb)
        return (ka < kb) ? -1 : 1;
    return (a < b) ? -1 : 1;
}

// @decomp va=0x140774720 symbol=DispatchVec3_140774720 status=cleaned name=sub_140774720 subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchVec3_140774720(void* target, void* ctx, const Vec3* pos)
{
    if (!target)
    {
        Warning_1408DDB70(g_Warn_141411D48);
        return;
    }
    Vec3 copy;
    copy.x = pos->x;
    copy.y = pos->y;
    copy.z = pos->z;
    using Fn = void (*)(void*, void*, void*, Vec3*);
    (*reinterpret_cast<Fn**>(g_Dispatcher_14D4138F0))[0xa8 / 8](g_Dispatcher_14D4138F0, target, ctx, &copy);
}

// @decomp va=0x140787310 symbol=HasMaskBit787_140787310 status=cleaned name=sub_140787310 subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasMaskBit787_140787310()
{
    u64 mask = GetMask787_140786140();
    if (!mask)
        return false;
    u8* ent = LookupLocalB();
    if (ent)
        return (*reinterpret_cast<u64*>(ent + 0x4110) & mask) != 0;
    return false;
}

// @decomp va=0x1407886a0 symbol=FindAndCall718_1407886A0 status=cleaned name=sub_1407886a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindAndCall718_1407886A0(s32 id)
{
    for (s32 i = 0; i < g_ListCount_16447CB30; ++i)
    {
        u8* p = g_pListItems_16447CB18[i];
        if (*reinterpret_cast<s32*>(p + 0xa14) == id)
        {
            u8* target = g_pListItems_16447CB18[i];
            if (!target)
                return nullptr;
            typedef void* (*Fn)(u8*);
            return (*reinterpret_cast<Fn*>(*reinterpret_cast<u8**>(target) + 0x718))(target);
        }
    }
    return nullptr;
}

// @decomp va=0x1407895b0 symbol=GetLocalIdStr_1407895B0 status=cleaned name=sub_1407895b0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetLocalIdStr_1407895B0()
{
    u8* ent = LookupLocalB();
    if (ent)
    {
        V_snprintf_14047CBE0(g_Buf789_16A2B1E70, 0x40, "%lld", *reinterpret_cast<s64*>(ent + 0x2220));
        return g_Buf789_16A2B1E70;
    }
    return g_Empty_141324120;
}

// @decomp va=0x1407a18a0 symbol=CWaterLODMaterialProxy_vfunc1_1407A18A0 status=cleaned name=CWaterLODMaterialProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CWaterLODMaterialProxy_vfunc1_1407A18A0(u8* self)
{
    float a;
    alignas(16) float b;
    g_pWaterSys_14D4138F0->vtbl->GetDist(g_pWaterSys_14D4138F0, &a, &b);
    MatObj* mat = *reinterpret_cast<MatObj**>(self + 8);
    mat->vtbl->SetFloat(mat, *reinterpret_cast<u16*>(self + 0x10), a);
    mat = *reinterpret_cast<MatObj**>(self + 8);
    mat->vtbl->SetFloat(mat, *reinterpret_cast<u16*>(self + 0x12), b);
}

// @decomp va=0x1407a8280 symbol=SQ_SetFlagA_1407A8280 status=cleaned name=sub_1407a8280 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagA_1407A8280(SQVM* v)
{
    g_ScriptFlagA_14D4108BD = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1407aedf0 symbol=SQ_SetFlagB_1407AEDF0 status=cleaned name=sub_1407aedf0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagB_1407AEDF0(SQVM* v)
{
    g_ScriptFlagB_14D413E14 = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1407b1390 symbol=SQ_SetFlagC_1407B1390 status=cleaned name=sub_1407b1390 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagC_1407B1390(SQVM* v)
{
    g_ScriptFlagC_14D46CBDB = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x140868c20 symbol=GetLinkedEnt_140868C20 status=cleaned name=sub_140868c20 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetLinkedEnt_140868C20(u8* self)
{
    if (!CheckA_140869210(self) && !CheckB_140869300(self))
    {
        Warning_1408DDB70(g_Str868A_14145A720);
        return nullptr;
    }
    if (self[0x3ae0])
    {
        Warning_1408DDB70(g_Str868B_14145A770);
        return nullptr;
    }
    return LookupEnt(*reinterpret_cast<u32*>(self + 0x3adc));
}

// @decomp va=0x1408a61f0 symbol=BitWriter_WriteOptBits_1408A61F0 status=cleaned name=sub_1408a61f0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool BitWriter_WriteOptBits_1408A61F0(BitWriter* bw, s32, u32 a, u32 b, s32 numBits)
{
    s32 cur = bw->m_nCurBit;
    s32 maxB = bw->m_nMaxBits;
    s32 nxt = cur + 1;
    if (a != b)
    {
        if (nxt > maxB)
            bw->m_bOverflow = 1;
        else if (!bw->m_bOverflow)
        {
            bw->m_pBuf[cur >> 3] |= static_cast<u8>(1u << (cur & 7));
            ++bw->m_nCurBit;
        }
        BitWriter_WriteBits_14046D090(bw, b, numBits);
        return true;
    }
    if (nxt > maxB)
    {
        bw->m_bOverflow = 1;
        return false;
    }
    if (!bw->m_bOverflow)
    {
        bw->m_pBuf[cur >> 3] &= static_cast<u8>(~(1u << (cur & 7)));
        ++bw->m_nCurBit;
    }
    return false;
}

// @decomp va=0x1408af970 symbol=Resource_ConsumeCost_1408AF970 status=cleaned name=sub_1408af970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Resource_ConsumeCost_1408AF970(u8* self, s32* pAmount)
{
    s32 cost = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(self + 0x60) + 0x408);
    if (cost < 0)
    {
        *pAmount = 0;
        return false;
    }
    if (!CheckResourceValid_14084BE90(self))
    {
        *pAmount = 0;
        return false;
    }
    if (cost > *pAmount)
    {
        *pAmount = 0;
        return false;
    }
    *pAmount -= cost;
    return true;
}

// @decomp va=0x1408b19f0 symbol=GetSubByIdx8B1_1408B19F0 status=cleaned name=sub_1408b19f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetSubByIdx8B1_1408B19F0(s32 idx)
{
    if (idx >= 0x10000)
    {
        Warning_1408DDB70(g_Str8B1_141462378, 0x10000);
        return nullptr;
    }
    if (idx < 0)
    {
        Obj8B1* obj = (idx <= -2) ? reinterpret_cast<Obj8B1*>(g_EntHandles_141F33F58[0x3ffe - idx].ptr) : nullptr;
        return obj->vtbl->Get(obj);
    }
    EntHandleEntry* e = &g_EntHandles_141F33F58[idx];
    if (e && e->ptr)
    {
        Obj8B1* obj = reinterpret_cast<Obj8B1*>(e->ptr);
        return obj->vtbl->Get(obj);
    }
    return nullptr;
}

// @decomp va=0x1408cc0d0 symbol=FindAndCall728_1408CC0D0 status=cleaned name=sub_1408cc0d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindAndCall728_1408CC0D0(s32 id)
{
    u8* target = nullptr;
    for (s32 i = 0; i < g_ListCount_16447CB30; ++i)
    {
        u8* p = g_pListItems_16447CB18[i];
        if (*reinterpret_cast<s32*>(p + 0xa14) == id)
        {
            target = g_pListItems_16447CB18[i];
            break;
        }
    }
    typedef void* (*Fn)(u8*);
    return (*reinterpret_cast<Fn*>(*reinterpret_cast<u8**>(target) + 0x728))(target);
}

// @decomp va=0x1408ce710 symbol=GetModelByte8CE_1408CE710 status=cleaned name=sub_1408ce710 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetModelByte8CE_1408CE710(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x38) == 0)
    {
        Warning_1408DDB70("Not valid with world ent.");
        return -1;
    }
    EntitySub* sub = reinterpret_cast<EntitySub*>(self + 0x10);
    void* mdl = sub->vtbl->GetModel(sub);
    if (!mdl)
        return 0;
    u8* data = g_pModelSys_14D413E20->vtbl->GetData(g_pModelSys_14D413E20, mdl);
    if (!data)
        return 0;
    return data[0x180];
}

// @decomp va=0x1408d5410 symbol=FillSpaces_1408D5410 status=cleaned name=sub_1408d5410 subsys=client_entities
extern "C" DECOMP_NOINLINE char* FillSpaces_1408D5410(s32 count)
{
    s32 n = count * 2;
    s32 i = 0;
    for (; i < n && i < 127; ++i)
        g_Spaces_16A2E1830[i] = ' ';
    g_Spaces_16A2E1830[i] = '\0';
    return g_Spaces_16A2E1830;
}

// @decomp va=0x1409251d0 symbol=CRunGameEngine_vfunc5_1409251D0 status=cleaned name=CRunGameEngine::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CRunGameEngine_vfunc5_1409251D0(void*)
{
    return g_pSys925_14D415040->vtbl->GetName(g_pSys925_14D415040)
        && strlen(g_pSys925_14D415040->vtbl->GetName(g_pSys925_14D415040)) != 0;
}

// @decomp va=0x1409257f0 symbol=URLButton_vfunc286_1409257F0 status=cleaned name=URLButton::vfunc_286 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_vfunc286_1409257F0(CURLButton* self, bool state)
{
    if ((bool)((self->m_nButtonFlags >> 7) & 1) != state)
    {
        u16& flags = self->m_nButtonFlags;
        static_cast<volatile u16&>(flags) = state ? flags | 0x80 : flags & 0xff7f;
        self->vtbl->RecalculateDepressedState(self);
        self->vtbl->InvalidateLayout(self, false, false);
    }
}

// @decomp va=0x140925860 symbol=URLButton_vfunc284_140925860 status=cleaned name=URLButton::vfunc_284 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_vfunc284_140925860(CURLButton* self, bool state)
{
    if ((bool)((self->m_nButtonFlags >> 2) & 1) != state)
    {
        u16& flags = self->m_nButtonFlags;
        static_cast<volatile u16&>(flags) = state ? flags | 0x4 : flags & 0xfffb;
        self->vtbl->RecalculateDepressedState(self);
        self->vtbl->InvalidateLayout(self, false, false);
    }
}
} // namespace ag_u4

// --- Merged from c_client_ops_ltcg_5.cpp ---
namespace ag_u5 {
// Client entities (< 200 B): 0x140a61020 lookup-and-eval wrappers (LTCG non-escaping out-params).

namespace AgW1c905Ltcg
{

struct Obj905
{
    u8 pad00[0x1428];
    float f1428;
    u8 pad142C[0x72c];
    s32 count1B58;
    u8 pad1B5C[0x28];
    u8 flag1B84;
};

extern "C"
{
    extern u8* g_Globals_14171F448;
    float EvalA_140A50AA0(Obj905* obj);
    float EvalB_140A59FD0(Obj905* obj);
    float EvalC_140A61230(Obj905* obj, void* aux);
    void* MakePtr_Inner(void* ctx);
}

static DECOMP_FORCEINLINE float Clamp(float v, float lo, float hi)
{
    float a = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(hi)));
}

static DECOMP_NOINLINE void Lookup905_140A61020(void* ctx, Obj905** outObj, void** outAux)
{
    void* p = MakePtr_Inner(ctx);
    *outObj = static_cast<Obj905*>(p);
    *outAux = p;
}

} // namespace AgW1c905Ltcg

using namespace AgW1c905Ltcg;

// @decomp va=0x140905420 symbol=EvalWrapperA905_140905420 status=cleaned name=sub_140905420 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperA905_140905420(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalA_140A50AA0(obj);
}

// @decomp va=0x140905820 symbol=EvalWrapperB905_140905820 status=cleaned name=sub_140905820 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperB905_140905820(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalB_140A59FD0(obj);
}

// @decomp va=0x140905530 symbol=EvalWrapperC905_140905530 status=cleaned name=sub_140905530 subsys=client_entities
extern "C" DECOMP_NOINLINE float EvalWrapperC905_140905530(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    return EvalC_140A61230(obj, aux);
}

// @decomp va=0x140905690 symbol=GetCount905_140905690 status=cleaned name=sub_140905690 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetCount905_140905690(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    s32 c = obj->count1B58;
    if (c <= 0)
        return -1.0f;
    if (obj->flag1B84)
        return -1.0f;
    return static_cast<float>(static_cast<u32>(c));
}

// @decomp va=0x1409054c0 symbol=GetFade905_1409054C0 status=cleaned name=sub_1409054c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetFade905_1409054C0(void* ctx, u64 unused)
{
    (void)unused;
    Obj905* obj;
    void* aux;
    Lookup905_140A61020(ctx, &obj, &aux);
    if (!obj)
        return 0.0f;
    float t = *reinterpret_cast<float*>(g_Globals_14171F448 + 0x28) - obj->f1428;
    return 1.0f - Clamp(t, 0.0f, 1.0f);
}

extern "C" __declspec(dllexport) void AgW1c905Ltcg_Keeper(void* p, Obj905** o, void** a)
{
    Lookup905_140A61020(p, o, a);
}
} // namespace ag_u5

// --- Merged from c_client_ops_ltcg_6.cpp ---
namespace ag_u6 {
// Client entities (< 200 B): LTCG IPRA entity constructors sharing the 0x1406161b0 base initializer.

namespace AgW1cCtorLtcg
{

extern "C"
{
    extern u8 g_Vtbl638B_0_1413DA460[];
    extern u8 g_Vtbl638B_1_1413D7240[];
    extern u8 g_Vtbl638B_2_1413DB878[];
    extern u8 g_Vtbl638B_3_1413DB3D8[];
    extern u8 g_Vtbl638B_4_1413CB408[];

    extern u8 g_Vtbl638A_0_1413D9578[];
    extern u8 g_Vtbl638A_1_1413D1490[];
    extern u8 g_Vtbl638A_2_1413D7AA0[];
    extern u8 g_Vtbl638A_3_1413D6C30[];
    extern u8 g_Vtbl638A_4_1413CE748[];

    extern u8 g_Vtbl6C8_0_1413FAB90[];
    extern u8 g_Vtbl6C8_1_1413FF208[];
    extern u8 g_Vtbl6C8_2_1413FB378[];
    extern u8 g_Vtbl6C8_3_1413F2B60[];
    extern u8 g_Vtbl6C8_4_1413F7040[];

    void Ctor616_1406161B0(void* self);
    void Unreg_Inner(u16 id);
}

static DECOMP_NOINLINE void Unreg_1405C8870(void* self, u16 id)
{
    (void)self;
    Unreg_Inner(id);
}

static DECOMP_FORCEINLINE void ResetSlot(u8* self)
{
    u16 id = *reinterpret_cast<u16*>(self + 0x742);
    if ((static_cast<u16>(id + 3u) & static_cast<u16>(0xfffdu)) != 0)
        Unreg_1405C8870(self, id);
    *reinterpret_cast<u16*>(self + 0x742) = 0xfffdu;
}

} // namespace AgW1cCtorLtcg

using namespace AgW1cCtorLtcg;

// @decomp va=0x1406381b0 symbol=Ctor638B_1406381B0 status=cleaned name=sub_1406381b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor638B_1406381B0(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl638B_0_1413DA460;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl638B_1_1413D7240;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl638B_2_1413DB878;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl638B_3_1413DB3D8;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl638B_4_1413CB408;
    ResetSlot(self);
    *reinterpret_cast<u64*>(self + 0xa00) = 0;
    *reinterpret_cast<u64*>(self + 0xa08) = 0;
    *reinterpret_cast<u64*>(self + 0xa10) = 0;
    return self;
}

// @decomp va=0x140638110 symbol=Ctor638A_140638110 status=cleaned name=sub_140638110 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor638A_140638110(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl638A_0_1413D9578;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl638A_1_1413D1490;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl638A_2_1413D7AA0;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl638A_3_1413D6C30;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl638A_4_1413CE748;
    ResetSlot(self);
    self[0xa00] = 0;
    *reinterpret_cast<u32*>(self + 0xa28) = 0x3f800000u;
    *reinterpret_cast<u32*>(self + 0xa64) = 0;
    return self;
}

// @decomp va=0x1406c8690 symbol=Ctor6C8_1406C8690 status=cleaned name=sub_1406c8690 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor6C8_1406C8690(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl6C8_0_1413FAB90;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl6C8_1_1413FF208;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl6C8_2_1413FB378;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl6C8_3_1413F2B60;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl6C8_4_1413F7040;
    ResetSlot(self);
    *reinterpret_cast<u64*>(self + 0xa98) = 0;
    *reinterpret_cast<u16*>(self + 0xb70) = 0xffffu;
    *reinterpret_cast<u64*>(self + 0xaa0) = 0;
    *reinterpret_cast<u64*>(self + 0xacc) = 0;
    *reinterpret_cast<u32*>(self + 0xad4) = 0;
    *reinterpret_cast<u64*>(self + 0xad8) = 0;
    *reinterpret_cast<u32*>(self + 0xb60) = 0;
    *reinterpret_cast<u64*>(self + 0xb68) = 0;
    self[0xb72] = 0;
    *reinterpret_cast<u64*>(self + 0xa00) = 0;
    return self;
}

extern "C" __declspec(dllexport) void AgW1cCtorLtcg_Keeper(void* p, u16 id)
{
    Unreg_1405C8870(p, id);
}
} // namespace ag_u6

// --- Merged from c_client_ops_ltcg_7.cpp ---
namespace ag_u7 {
// Client entities (< 200 B): LTCG functions with interprocedural callee stubs.

namespace AgW1cLtcg
{

struct GlobalsLtcg
{
    u8 pad00[0x10];
    float curtime;
};

struct Ent24Vtbl
{
    u8 pad00[0x328];
    void (*OnChange)(void* self);
};

struct Ent24
{
    Ent24Vtbl* vtbl;
};

extern "C"
{
    extern s32 g_nRangeIdA_1685A5058;
    extern s32 g_nRangeIdB_16859D658;
    extern GlobalsLtcg* g_pGlobals_14171F448;
    extern u32* g_pClassFlags_141720698;
    extern u8 g_Vtbl8A5_1414523B0;
    extern u8 g_Vtbl8A5_14144EC20;
    extern u8 g_Vtbl8A5_1414521B0;
    extern u8 g_Vtbl8A5_141451430;
    extern u8 g_Vtbl8A5_14144CED8;

    void Player_PrePostThink_140623050(u8* self);
    void BaseDtor8A5_1405B8F00(u8* self);
    void Edict_ClearBit_Inner_1405C8870(u16 id);
}

static DECOMP_NOINLINE void Player_CopyState_14042E410(u8* dst, u8* src)
{
    *reinterpret_cast<u32*>(dst) = *reinterpret_cast<u32*>(src);
}

static DECOMP_NOINLINE void Float_QueryRange_14089D7C0(void* self, s32 id, float* mn, float* mx, u8 f)
{
    static volatile float sink;
    sink = *mn + *mx + static_cast<float>(id + f);
    if (mn)
        *mn = static_cast<float>(id);
    if (mx)
        *mx = static_cast<float>(f);
    (void)self;
}

static DECOMP_NOINLINE void Float_ApplyRange_1408A0680(float v, float e)
{
    static volatile float sink;
    sink = v + e;
}

static DECOMP_NOINLINE void FreeSlot8A5_1405C8870(u8* self, u16 id)
{
    (void)self;
    Edict_ClearBit_Inner_1405C8870(id);
}

extern "C" __declspec(dllexport) void AgW1cKeep_Player_CopyState_14042E410(u8* dst, u8* src)
{
    Player_CopyState_14042E410(dst, src);
}

extern "C" __declspec(dllexport) void AgW1cKeep_Float_Range_14089D7C0(void* self, s32 id, float* mn, float* mx, u8 f)
{
    Float_QueryRange_14089D7C0(self, id, mn, mx, f);
    Float_ApplyRange_1408A0680(0.0f, 1.0f);
}

extern "C" __declspec(dllexport) void AgW1cKeep_FreeSlot8A5_1405C8870(u8* self, u16 id)
{
    FreeSlot8A5_1405C8870(self, id);
}

} // namespace AgW1cLtcg

using namespace AgW1cLtcg;

// @decomp va=0x140670650 symbol=C_Player_vfunc131_140670650 status=cleaned name=C_Player::vfunc_131 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_vfunc131_140670650(u8* self)
{
    Player_PrePostThink_140623050(self);
    if (self[0x3a93])
        Player_CopyState_14042E410(self + 0x2104, self + 0x1c58);
    self[0xa2e] = self[0xa2c];
}

// @decomp va=0x1408a0950 symbol=Float_UpdateRangeA_1408A0950 status=cleaned name=sub_1408a0950 subsys=client_entities
extern "C" DECOMP_NOINLINE void Float_UpdateRangeA_1408A0950(void* self)
{
    float minVal = 0.0f;
    float maxVal = 0.0f;
    Float_QueryRange_14089D7C0(self, g_nRangeIdA_1685A5058, &minVal, &maxVal, 0);
    Float_ApplyRange_1408A0680(minVal, 0.001f);
}

// @decomp va=0x1408a09a0 symbol=Float_UpdateRangeB_1408A09A0 status=cleaned name=sub_1408a09a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Float_UpdateRangeB_1408A09A0(void* self)
{
    float minVal = 0.0f;
    float maxVal = 0.0f;
    Float_QueryRange_14089D7C0(self, g_nRangeIdB_16859D658, &minVal, &maxVal, 0);
    Float_ApplyRange_1408A0680(minVal, 0.0f);
}

// @decomp va=0x1408a5870 symbol=Dtor8A5_1408A5870 status=cleaned name=sub_1408a5870 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Dtor8A5_1408A5870(u8* self)
{
    BaseDtor8A5_1405B8F00(self);
    u16 id = *reinterpret_cast<u16*>(self + 0x742);
    *reinterpret_cast<void**>(self + 0x00) = &g_Vtbl8A5_1414523B0;
    *reinterpret_cast<void**>(self + 0x10) = &g_Vtbl8A5_14144EC20;
    *reinterpret_cast<void**>(self + 0x18) = &g_Vtbl8A5_1414521B0;
    *reinterpret_cast<void**>(self + 0x20) = &g_Vtbl8A5_141451430;
    *reinterpret_cast<void**>(self + 0x28) = &g_Vtbl8A5_14144CED8;
    if (id != 0xfffdu && id != 0xffffu)
        FreeSlot8A5_1405C8870(self, id);
    *reinterpret_cast<u16*>(self + 0x742) = 0xfffdu;
    return self;
}

// @decomp va=0x14088e7b0 symbol=DoorMover_Client_vfunc24_14088E7B0 status=cleaned name=DoorMover_Client::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void DoorMover_Client_vfunc24_14088E7B0(u8* self)
{
    *reinterpret_cast<float*>(self + 0x7ac) = g_pGlobals_14171F448->curtime;
    u32* flags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(g_pClassFlags_141720698) + 0x40);
    s32 idx = *reinterpret_cast<s32*>(self + 0x4d8);
    if ((flags[idx] & 0x100u) == 0 && *reinterpret_cast<u32*>(self + 0x3ec) != 0x100u)
    {
        *reinterpret_cast<u32*>(self + 0x3ec) = 0x100u;
        reinterpret_cast<Ent24*>(self)->vtbl->OnChange(self);
    }
    *reinterpret_cast<u32*>(self + 0x750) |= 1u;
    self[0x452] = 0;
    self[0x453] = 0;
}
} // namespace ag_u7
