// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include "vscript/script_numeric.h"

// --- Merged from c_client_ops_73.cpp ---
namespace ag_u0 {
// Exact-matched client entity leaf helpers (wave 6J).

namespace AgW6jExactLeaf
{
struct CEntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct CBaseHandle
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

struct __declspec(align(16)) CData16
{
    u32 v[4];
};

struct CAligned7B4
{
    u64 m_u00;
    void* m_p08;
    CData16 m_data;
    s32 m_n20;
    float m_fl24;
    u8 m_rest[1];
};

extern "C"
{
    extern CEntInfo g_EntInfoTable_141F33F58[];
    void Call_7221C0(void* ctx, void* p08, CData16* data, s32 n20, float fl24);
}

FORCEINLINE u8* ResolveHandle_Val(CBaseHandle h)
{
    if (h.raw == 0xffffffffu)
        return nullptr;
    CEntInfo* info = &g_EntInfoTable_141F33F58[h.index];
    if (info->m_nSerial == static_cast<s32>(h.serial))
        return info->m_pEntity;
    return nullptr;
}
} // namespace AgW6jExactLeaf

using namespace AgW6jExactLeaf;

// @decomp va=0x14074f1e0 symbol=GetSubEntFlag_74F1E0 status=cleaned name=sub_14074f1e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetSubEntFlag_74F1E0(u8* self)
{
    CBaseHandle h = *reinterpret_cast<CBaseHandle*>(self + 0x2f8);
    if (ResolveHandle_Val(h))
        return (ResolveHandle_Val(h)[0xa34] & 1) != 0;
    return false;
}

// @decomp va=0x1407b4fc0 symbol=Stream_ReadRecord_7B4FC0 status=cleaned name=sub_1407b4fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Stream_ReadRecord_7B4FC0(u8* ptr)
{
    uintptr_t pad = (0 - static_cast<u32>(reinterpret_cast<uintptr_t>(ptr))) & 7u;
    CAligned7B4* rec = reinterpret_cast<CAligned7B4*>(ptr + pad);
    CData16 tmp = rec->m_data;
    Call_7221C0(ptr, rec->m_p08, &tmp, rec->m_n20, rec->m_fl24);
    return rec->m_rest;
}
} // namespace ag_u0

// --- Merged from c_client_ops_74.cpp ---
namespace ag_u1 {
// Exact-matched client entity leaf helpers (wave 6J).

namespace AgW6jGoldLeaf
{
struct Engine67B
{
    virtual void v();
    void* FnC50(void* p)
    {
        return reinterpret_cast<void* (*)(Engine67B*, void*)>((*reinterpret_cast<void***>(this))[0xC50 / 8])(this, p);
    }
};

extern "C" Engine67B* g_Engine_14D415040;
} // namespace AgW6jGoldLeaf

using namespace AgW6jGoldLeaf;

// @decomp va=0x14067b850 symbol=Engine_Query2220_67B850 status=cleaned name=sub_14067b850 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Engine_Query2220_67B850(u8* self)
{
    return g_Engine_14D415040->FnC50(*reinterpret_cast<void**>(self + 0x2220));
}

// @decomp va=0x140912230 symbol=FloatIsPos_912230 status=cleaned name=sub_140912230 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 FloatIsPos_912230(float v)
{
    return _mm_movemask_ps(_mm_cmpgt_ss(_mm_set_ss(v), _mm_setzero_ps()));
}
} // namespace ag_u1

// --- Merged from c_client_ops_75.cpp ---
namespace ag_u2 {
// Exact-matched player float calculation helper (wave 6J).

namespace AgW6jPlayerCalc
{
struct PlayerObj
{
    struct Vtbl
    {
        void* pad[0x550 / 8];
        u8* (*AsPlayer)(PlayerObj*);
    }* vtbl;
};

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
    float Call_140872960(float a, float b, float c, void* data, bool flag);
}
} // namespace AgW6jPlayerCalc

using namespace AgW6jPlayerCalc;

// @decomp va=0x140874450 symbol=PlayerCalc_874450 status=cleaned name=sub_140874450 subsys=client_entities
extern "C" DECOMP_NOINLINE float PlayerCalc_874450(PlayerObj* ent, float a, float b, float c)
{
    if (ent)
    {
        u8* pl = ent->vtbl->AsPlayer(ent);
        if (pl)
        {
            void* data = *reinterpret_cast<void**>(pl + 0x2240);
            bool flag = *reinterpret_cast<s32*>(pl + 0x4098) == 2;
            return Call_140872960(a, b, c, data, flag);
        }
    }
    Warning_1408DDB70("First argument was not a player\n");
    return b;
}
} // namespace ag_u2

// --- Merged from c_client_ops_76.cpp ---
namespace ag_u3 {
// Exact-matched client entity release helper (wave 6J).

namespace AgW6jRelease
{
struct PtrVecRel
{
    void** entries;
    u8 pad08[0x10];
    s32 count;

    FORCEINLINE int Find(void* elem)
    {
        int i = 0;
        if (i >= count)
            return -1;
        void** cur = entries;
        for (; i < count; ++i, ++cur)
            if (*cur == elem)
                return i;
        return -1;
    }
};

extern "C"
{
    extern void** g_Tbl_16447AE00;
    extern PtrVecRel g_Vec_16447CA10;
    void* MemMove_14119E100(void*, const void*, size_t);
    void ReleaseBase_1406179B0(u8*);
}
} // namespace AgW6jRelease

using namespace AgW6jRelease;

// @decomp va=0x1406daca0 symbol=ReleaseEntity_6DACA0 status=cleaned name=sub_1406daca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseEntity_6DACA0(u8* networkable)
{
    s32 idx = *reinterpret_cast<s32*>(networkable + 0xaa8);
    if (idx >= 0)
        g_Tbl_16447AE00[idx] = nullptr;
    void* self = networkable - 0x18;
    PtrVecRel& vec = g_Vec_16447CA10;
    int found = vec.Find(self);
    if (found != -1)
    {
        s64 rem = vec.count - found - 1;
        if (rem > 0)
            MemMove_14119E100(&vec.entries[found], &vec.entries[found + 1], rem * sizeof(void*));
        --vec.count;
    }
    ReleaseBase_1406179B0(networkable);
}
} // namespace ag_u3

// --- Merged from c_client_ops_77.cpp ---
namespace ag_u4 {
// Client color correction manager Squirrel script bindings.

namespace AgW6kCcMgrSq
{
struct SQVal
{
    u32 type;
    u32 pad04;
    union { s32 i; float f; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
};

struct CcSlot
{
    u8 pad00[0x0d];
    u8 inUse;
    u8 pad0e[2];
};
static_assert(sizeof(CcSlot) == 0x10, "CcSlot size");

struct CcMgr
{
    u8 hdr[0x08];
    CcSlot slots[0x20];
    u8 pad208[0x08];
    s32 monitors[3];
};

extern "C"
{
    extern CcMgr g_CcMgr_141F11FD0;
    void Warning_1408DDB70(const char*, ...);
    void PushBool_141061CD0(SQVM*, s32);
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x05000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool UnassignMonitor(s32 monitor)
{
    if (static_cast<u32>(monitor) <= 2u)
    {
        if (g_CcMgr_141F11FD0.monitors[monitor] == -1)
        {
            Warning_1408DDB70("CColorCorrectionMgr::ScriptUnassignMonitor: Monitor %i isn't assigned to a color correction.\n", monitor);
            return false;
        }
        g_CcMgr_141F11FD0.monitors[monitor] = -1;
        return true;
    }
    Warning_1408DDB70("CColorCorrectionMgr::ScriptUnassignMonitor: Invalid monitor index %i. Valid range is 0 - %u.\n", monitor, 2);
    return false;
}

static FORCEINLINE bool AssignMonitor(s32 monitor, s32 idx)
{
    if (static_cast<u32>(monitor) <= 2u)
    {
        if (static_cast<u32>(idx) <= 0x1fu)
        {
            if (!g_CcMgr_141F11FD0.slots[idx].inUse)
            {
                Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Index %i has no colorcorrection registered.\n", idx);
                return false;
            }
            g_CcMgr_141F11FD0.monitors[monitor] = idx;
            return true;
        }
        Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Invalid colorcorrection index %i. Valid range is 0 - %i.\n", idx, 0x20);
        return false;
    }
    Warning_1408DDB70("CColorCorrectionMgr::ScriptAssignMonitor: Invalid monitor index %i. Valid range is 0 - %u.\n", monitor, 2);
    return false;
}

} // namespace AgW6kCcMgrSq

using namespace AgW6kCcMgrSq;

extern "C" {

// @decomp va=0x1406b26d0 symbol=sub_1406b26d0 status=cleaned name=sub_1406b26d0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406b26d0(SQVM* vm)
{
    s32 monitor = SQGetInt(&vm->stackBase[1]);
    PushBool_141061CD0(vm, UnassignMonitor(monitor));
    return Finish(vm, 1);
}

// @decomp va=0x1406b2770 symbol=sub_1406b2770 status=cleaned name=sub_1406b2770 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406b2770(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    s32 monitor = SQGetInt(&base[1]);
    PushBool_141061CD0(vm, AssignMonitor(monitor, idx));
    return Finish(vm, 1);
}

} // extern "C"
} // namespace ag_u4

// --- Merged from c_client_ops_78.cpp ---
namespace ag_u5 {
// Client entity system Squirrel script bindings.

namespace AgW6kEntSysSq
{
struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32 type;
    u32 pad04;
    union { s32 i; float f; SQRefCounted* ref; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad00[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
    u8 pad68[0x10];
    u32 top;
    u8 pad7c[0x0c];
    SQVal* stack;
};

struct EntSysVtbl
{
    u8 pad[0xd78];
    bool (*Query)(void*, s32*, s32*, s32*, bool*);
};

struct EntSys
{
    EntSysVtbl* vtbl;
};

extern "C"
{
    extern EntSys* g_EntSys_14D415040;
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE void PushIntVal(SQVM* vm, s32 val)
{
    SQVal obj;
    obj.type = 0x05000002u;
    obj.pad04 = 0;
    obj.u = 0;
    obj.i = val;
    u32 idx = vm->top++;
    SQVal& dst = vm->stack[idx];
    if (dst.type & 0x08000000u)
    {
        SQRefCounted* old = dst.ref;
        dst = obj;
        if (!--old->refs)
            old->Release();
    }
    else
    {
        dst = obj;
    }
}

} // namespace AgW6kEntSysSq

using namespace AgW6kEntSysSq;

extern "C" {

// @decomp va=0x1407a87c0 symbol=sub_1407a87c0 status=cleaned name=sub_1407a87c0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a87c0(SQVM* vm)
{
    s32 a, b, c;
    bool d;
    s32 res = -1;
    if (g_EntSys_14D415040->vtbl->Query(g_EntSys_14D415040, &a, &b, &c, &d))
        res = c;
    PushIntVal(vm, res);
    return Finish(vm, 1);
}

// @decomp va=0x1407a8700 symbol=sub_1407a8700 status=cleaned name=sub_1407a8700 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a8700(SQVM* vm)
{
    s32 a, b, c;
    bool d;
    s32 res = -1;
    if (g_EntSys_14D415040->vtbl->Query(g_EntSys_14D415040, &a, &b, &c, &d))
        res = a;
    PushIntVal(vm, res);
    return Finish(vm, 1);
}

} // extern "C"
} // namespace ag_u5

// --- Merged from c_client_ops_79.cpp ---
namespace ag_u6 {
// Client entity HUD optional lookup bindings.

using namespace ScriptNumeric;

extern "C"
{
    void* HudLookupA_1407864a0(Value*, const char*, const char*);
    void* HudLookupB_140786340(Value*, const char*, const char*);
    void SQ_PushHandle_1405a8fb0(VM*, void*);
}

static FORCEINLINE int Finish(VM* vm, int count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" {

// @decomp va=0x1407ade40 symbol=sub_1407ade40 status=cleaned name=sub_1407ade40 subsys=client_entities
DECOMP_NOINLINE int sub_1407ade40(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    void* res = HudLookupA_1407864a0(
        first.type == 0x01000001u ? nullptr : &first,
        args[2].stringObject + 0x40,
        args[3].stringObject + 0x40);
    SQ_PushHandle_1405a8fb0(vm, res);
    return Finish(vm, 1);
}

// @decomp va=0x1407adec0 symbol=sub_1407adec0 status=cleaned name=sub_1407adec0 subsys=client_entities
DECOMP_NOINLINE int sub_1407adec0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    void* res = HudLookupB_140786340(
        first.type == 0x01000001u ? nullptr : &first,
        args[2].stringObject + 0x40,
        args[3].stringObject + 0x40);
    SQ_PushHandle_1405a8fb0(vm, res);
    return Finish(vm, 1);
}

} // extern "C"
} // namespace ag_u6

// --- Merged from c_client_ops_8.cpp ---
namespace ag_u7 {
// ADSFOVTargetProxy::Init material proxy initialization.

namespace ADSFOVTargetProxyImpl
{
struct KeyValues
{
    u8 m_pad00[0x08];
    const char* m_sValue; // +0x08
    void* m_wsValue;      // +0x10
    s32 m_iValue;         // +0x18
    u8 m_pad1C[0x0C];
    s8 m_iDataType;       // +0x28
};

struct CADSFOVTargetProxy
{
    u8 m_pad00[0x20];
    float m_flRange; // +0x20
    bool m_bInvert;  // +0x24
    u8 m_pad25[0x03];
    float m_flScale; // +0x28
};

extern "C" bool ProxyBase_Init_1406E7910(CADSFOVTargetProxy* self, void* mat, KeyValues* kv);
extern "C" float KV_GetFloat_140474A20(KeyValues* kv, const char* key, float defVal);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* key, bool create);
extern "C" s32 atoi_1411ADD80(const char* s);
extern "C" s32 wtoi_1411ADD54(const void* ws);

static DECOMP_FORCEINLINE s32 KV_GetInt(KeyValues* kv, const char* key, s32 defVal)
{
    KeyValues* dat = KV_FindKey_1404744E0(kv, key, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return atoi_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<s32>(*reinterpret_cast<float*>(&dat->m_iValue));
        case 5:
            return wtoi_1411ADD54(dat->m_wsValue);
        case 7:
            return defVal;
        default:
            return dat->m_iValue;
        }
    }
    return defVal;
}
} // namespace ADSFOVTargetProxyImpl

using namespace ADSFOVTargetProxyImpl;

// @decomp va=0x14073c680 symbol=ADSFOVTargetProxy_Init_14073C680 status=cleaned name=ADSFOVTargetProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ADSFOVTargetProxy_Init_14073C680(CADSFOVTargetProxy* self, void* mat, KeyValues* kv)
{
    if (!ProxyBase_Init_1406E7910(self, mat, kv))
        return false;

    self->m_flRange = KV_GetFloat_140474A20(kv, "range", 5.0f);
    self->m_bInvert = KV_GetInt(kv, "invert", 0) != 0;
    self->m_flScale = KV_GetFloat_140474A20(kv, "scale", 1.0f);
    return true;
}
} // namespace ag_u7

// --- Merged from c_client_ops_80.cpp ---
namespace ag_u8 {
// Client entity lerped blend target accessor.

namespace AgW6kLerpedVal
{
struct EntInfo20
{
    u8* entity;
    s32 serial;
    u8 pad[0x14];
};
static_assert(sizeof(EntInfo20) == 0x20, "EntInfo20 size");

struct CBaseHandle
{
    u32 m_Index;
    FORCEINLINE u8* Get() const;
};

struct CBaseEntity
{
    u8 pad[0x16f4];
    CBaseHandle hTarget;
};

struct BlendTargetEnt
{
    u8 pad[0x1ee4];
    float minVal;
    u8 pad1ee8[4];
    float maxVal;
};

extern "C"
{
    extern EntInfo20 g_entList_141f33f58[]; // 0x141f33f58
    float Entity_GetBlendFrac_140865d90(void* self);
}

FORCEINLINE u8* CBaseHandle::Get() const
{
    if (m_Index == 0xffffffffu)
        return nullptr;
    EntInfo20* pInfo = &g_entList_141f33f58[m_Index & 0xffffu];
    if (pInfo->serial != static_cast<s32>(m_Index >> 16))
        return nullptr;
    return pInfo->entity;
}
} // namespace AgW6kLerpedVal

using namespace AgW6kLerpedVal;

// @decomp va=0x140856e50 symbol=sub_140856e50 status=cleaned name=sub_140856e50 subsys=client_entities
extern "C" DECOMP_NOINLINE float sub_140856e50(CBaseEntity* self)
{
    BlendTargetEnt* t = reinterpret_cast<BlendTargetEnt*>(self->hTarget.Get());
    if (!t)
        return 0.0f;
    float frac = Entity_GetBlendFrac_140865d90(self);
    return t->minVal + (t->maxVal - t->minVal) * frac;
}
} // namespace ag_u8

// --- Merged from c_client_ops_81.cpp ---
namespace ag_u9 {
// Client entity netvar int getter.

namespace AgW6kNetvar
{
struct EntInfo20
{
    void* entity;
    s32 serial;
    u8 pad[0x14];
};
static_assert(sizeof(EntInfo20) == 0x20, "EntInfo20 size");

extern "C"
{
    extern EntInfo20 g_entList_141f33f58[]; // 0x141f33f58
    void* GetNetVarTbl_1407bee60(void* self);
    s32 FindNetVar_1408894e0(const char* name, void* tbl, s32 a, s32 b, void* c);
    void ReadNetVar_140889920(void* ent, const char* name, s32 idx, s32* out);
}
} // namespace AgW6kNetvar

using namespace AgW6kNetvar;

// @decomp va=0x1407bf020 symbol=sub_1407bf020 status=cleaned name=sub_1407bf020 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 sub_1407bf020(u8* self, const char* name)
{
    void* tbl = GetNetVarTbl_1407bee60(self);
    s32 idx = FindNetVar_1408894e0(name, tbl, 3, -1, nullptr);
    if (idx < 0)
        return 0;
    s32 out = 0;
    u32 hdl = *reinterpret_cast<u32*>(self + 0xa08);
    void* ent = nullptr;
    if (hdl != 0xffffffffu)
    {
        u16 slot = static_cast<u16>(hdl);
        u32 serial = hdl >> 16;
        if (g_entList_141f33f58[slot].serial == static_cast<s32>(serial))
            ent = g_entList_141f33f58[slot].entity;
    }
    ReadNetVar_140889920(ent, name, idx, &out);
    return out;
}
} // namespace ag_u9
