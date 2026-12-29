// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from c_client_ops_64.cpp ---
namespace ag_u0 {
// Exact IMemAlloc client entity helpers (wave 6H, batch 7).

namespace
{
struct IMemAlloc_e7
{
    void* (*pad00)(void*);
    void* (*Alloc)(void*, size_t);
    void* (*Realloc)(void*, void*, size_t);
    void (*Free)(void*, void*);
    void* (*pad20)(void*);
    void (*FreeObj)(void*, void*);
};

extern "C" {
    extern IMemAlloc_e7* g_pMemAlloc;
    IMemAlloc_e7* sub_140462930();

    extern void* g_vtbl0_6d6[];
    extern void* g_vtbl1_6d6[];
    extern void* g_vtbl2_6d6[];
    extern void* g_vtbl3_6d6[];
    extern void* g_vtbl4_6d6[];
    extern u8* g_pHead_6d6;
    void sub_140616890(void* self);
    void sub_1401b3280(void* p, size_t sz);
}

template <class T> static __forceinline T& F_e7(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }

static __forceinline IMemAlloc_e7* GetMemAlloc_e7()
{
    IMemAlloc_e7* p = g_pMemAlloc;
    if (!p)
    {
        p = sub_140462930();
        g_pMemAlloc = p;
    }
    return p;
}
} // namespace

// @decomp va=0x1406d6fc0 size=222 status=cleaned symbol=C_TriggerPlayerMovement_vfunc_1
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_vfunc_1(u8* self, u32 flags)
{
    F_e7<void*>(self, 0x00) = g_vtbl0_6d6;
    F_e7<void*>(self, 0x10) = g_vtbl1_6d6;
    F_e7<void*>(self, 0x18) = g_vtbl2_6d6;
    F_e7<void*>(self, 0x20) = g_vtbl3_6d6;
    F_e7<void*>(self, 0x28) = g_vtbl4_6d6;

    u8** prev = &g_pHead_6d6;
    for (u8* cur = *prev; cur; prev = &F_e7<u8*>(cur, 0xA80), cur = *prev)
    {
        if (cur == self)
        {
            *prev = F_e7<u8*>(cur, 0xA80);
            break;
        }
    }

    sub_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            IMemAlloc_e7* alloc = GetMemAlloc_e7();
            using Fn = void (*)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(alloc))[0x28 / 8])(alloc, self);
        }
        else
        {
            sub_1401b3280(self, 0xAC0);
        }
    }
    return self;
}
} // namespace ag_u0

// --- Merged from c_client_ops_65.cpp ---
namespace ag_u1 {
// Client entity open-addressing hash table lookup helpers (wave 6H).

namespace
{
struct HashSlot
{
    u64 key;
    u64 pad08;
    void* val;
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot size");

extern "C" {
    extern u8 g_HashBase_867[];
    extern const char g_szEmpty_867[];
    void sub_1409ef160(void* obj, u32 key, u32 size, u64* out);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}

static __forceinline void* FindHashEntry(u64 key)
{
    HashSlot* table = reinterpret_cast<HashSlot*>(g_HashBase_867 + 0x1000);
    u32 idx = static_cast<u32>(key) & 0x3FFFFu;
    for (;;)
    {
        u64 k = table[idx].key;
        if (k == key)
            return table[idx].val;
        if (k == 0)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}
} // namespace

// @decomp va=0x140867cb0 size=134 status=cleaned symbol=HashLookup867_867cb0
extern "C" DECOMP_NOINLINE const char** HashLookup867_867cb0(u8* self, const char** out)
{
    u64 key = FieldRef<u64>(self, 0x2130);
    if (!key)
    {
        *out = g_szEmpty_867;
        return out;
    }
    *out = FieldRef<const char*>(FindHashEntry(key), 0x10);
    return out;
}

// @decomp va=0x1408fef80 size=126 status=cleaned symbol=HashLookup8fe_8fef80
extern "C" DECOMP_NOINLINE u64 HashLookup8fe_8fef80(u64 self, u64 key, u32 subKey)
{
    sub_1409ef160(FindHashEntry(key), subKey, 8u, &self);
    return self;
}
} // namespace ag_u1

// --- Merged from c_client_ops_66.cpp ---
namespace ag_u2 {
// Client entity exact-matched zero-call helpers: fade cleanup, handle guards,
// intrusive active-list insertion/toggle, flag clearing, and convar toggle save.

namespace
{
struct EntInfo_h1
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct FadeEntry_h1
{
    u8 pad00[0x14];
    u32 m_nFlags;
};

struct ViewEffects_h1
{
    u8 pad00[0x10];
    FadeEntry_h1* m_pFades;
    u8 pad18[0x10];
    s32 m_nCount;
};

struct ActiveEnt_h1
{
    u8 pad00[0x3E0];
    u32 m_nState;
    u8 pad3E4[0x594];
    ActiveEnt_h1* m_pNext;
    ActiveEnt_h1* m_pPrev;
    u32 m_nSavedState;
    u8 m_bFlag98C;
    u8 m_bFlag98D;
};

struct FlagObj_h1
{
    u8 pad00[0x6C];
    s32 m_nVal;
};

struct InnerState_822_h1
{
    u8 pad00[0x1A80];
    u8 m_b1A80;
    u8 pad1A81[0xD94];
    bool m_b2815;
    u8 pad2816[0xAB4];
    u8 m_b32CA;
    u8 pad32CB[0x08];
    u8 m_b32D3;
};

struct OuterState_822_h1
{
    u8 pad00[0x08];
    InnerState_822_h1* m_pInner;
};

struct ConVar_789_h1
{
    void (**vtbl)(...);
    u8 pad08[0x64];
    s32 m_nVal;
};

extern "C" {
    extern EntInfo_h1 g_EntList_h1[];
    extern ActiveEnt_h1* g_pActiveHead_h1;
    extern FlagObj_h1* g_pFlag_h1;
    extern ConVar_789_h1* g_pCvar_789_h1;
    extern void* g_pEngine_789_h1;
    void sub_140782370(void* p);
}

static __forceinline u8* ResolveHandle_h1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_h1* info = &g_EntList_h1[h & 0xFFFFu];
    if (info->m_nSerial == static_cast<s32>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}

static __forceinline void LinkActive_h1(ActiveEnt_h1* self)
{
    if (!self->m_pNext && !self->m_pPrev && g_pActiveHead_h1 != self)
    {
        if (g_pActiveHead_h1)
            g_pActiveHead_h1->m_pPrev = self;
        self->m_pNext = g_pActiveHead_h1;
        g_pActiveHead_h1 = self;
        self->m_nSavedState = self->m_nState;
    }
}
} // namespace

// @decomp va=0x140770b40 size=113 status=cleaned symbol=CViewEffects_ClearPermanentFades
extern "C" DECOMP_NOINLINE void CViewEffects_ClearPermanentFades(ViewEffects_h1* self)
{
    for (s32 i = self->m_nCount - 1; i >= 0; --i)
    {
        if (self->m_pFades[i].m_nFlags & 8u)
        {
            if (self->m_nCount > 0)
            {
                s32 last = self->m_nCount - 1;
                if (i != last)
                    self->m_pFades[i] = self->m_pFades[last];
                --self->m_nCount;
            }
        }
    }
}

// @decomp va=0x14086d110 size=70 status=cleaned symbol=GetSubEntIfActive_86d110
extern "C" DECOMP_NOINLINE u8* GetSubEntIfActive_86d110(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x27D4);
    if (ResolveHandle_h1(h) && self[0x2800])
        return ResolveHandle_h1(h);
    return nullptr;
}

// @decomp va=0x1406239b0 size=85 status=cleaned symbol=EnableActiveList_6239b0
extern "C" DECOMP_NOINLINE void EnableActiveList_6239b0(ActiveEnt_h1* self)
{
    self->m_bFlag98D = 1;
    _ReadWriteBarrier();
    LinkActive_h1(self);
}

// @decomp va=0x140623a30 size=110 status=cleaned symbol=ToggleActiveList_623a30
extern "C" DECOMP_NOINLINE void ToggleActiveList_623a30(ActiveEnt_h1* self, bool enable)
{
    if (enable)
    {
        self->m_bFlag98C = 1;
        _ReadWriteBarrier();
        LinkActive_h1(self);
    }
    else
    {
        self->m_bFlag98C = 0;
        if (!self->m_bFlag98D)
            sub_140782370(self);
    }
}

// @decomp va=0x1408220c0 size=68 status=cleaned symbol=ClearFlags_8220c0
extern "C" DECOMP_NOINLINE void ClearFlags_8220c0(OuterState_822_h1* self)
{
    InnerState_822_h1* p = self->m_pInner;
    if (!p->m_b2815)
        return;
    p->m_b2815 = false;
    _ReadWriteBarrier();
    if (p->m_b32CA)
    {
        p->m_b32CA = 0;
        p->m_b32D3 = 1;
    }
    if (g_pFlag_h1->m_nVal)
        self->m_pInner->m_b1A80 = 0;
}

// @decomp va=0x140789520 size=70 status=cleaned symbol=SetCvarAndSave_789520
extern "C" DECOMP_NOINLINE void SetCvarAndSave_789520(bool val)
{
    ConVar_789_h1* cv = g_pCvar_789_h1;
    bool cur = cv->m_nVal != 0;
    if (val != cur)
    {
        using FnSet = void (*)(void*, s32);
        reinterpret_cast<FnSet>(cv->vtbl[0x80 / 8])(cv, val ? 1 : 0);
        using FnCmd = void (*)(void*, const char*);
        reinterpret_cast<FnCmd>((*reinterpret_cast<void***>(g_pEngine_789_h1))[0xB8 / 8])(g_pEngine_789_h1, "savePlayerConfig");
    }
}
} // namespace ag_u2

// --- Merged from c_client_ops_67.cpp ---
namespace ag_u3 {
// Client entity exact-matched leaf and particle helpers (wave 6H).

namespace
{
struct Vec3
{
    f32 x, y, z;
};

struct ParticleData
{
    u8 pad00[0x0C];
    Vec3 m_vMin;
    u8 pad18[0x0C];
    Vec3 m_vMax;
    f32 m_fl30;
    f32 m_fl34;
    f32 m_fl38;
};

extern "C" {
    extern ParticleData g_PartEff_716;
    void sub_14061a4d0(void* p);
    void sub_14061a530(void* p);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}
} // namespace

// @decomp va=0x1407161b0 size=121 status=cleaned symbol=CParticleEffect_vfunc_24
extern "C" DECOMP_NOINLINE ParticleData* CParticleEffect_vfunc_24(u8* self)
{
    FieldRef<u64>(&g_PartEff_716, 0x30) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x08) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x18) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x10) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x20) = 0;
    FieldRef<u64>(&g_PartEff_716, 0x28) = 0;
    g_PartEff_716.m_vMin.x = 1.0f;
    g_PartEff_716.m_vMin.y = 1.0f;
    g_PartEff_716.m_vMin.z = 1.0f;
    g_PartEff_716.m_vMax.x = FieldRef<f32>(self, 0x44);
    g_PartEff_716.m_vMax.y = FieldRef<f32>(self, 0x48);
    g_PartEff_716.m_vMax.z = FieldRef<f32>(self, 0x4C);
    return &g_PartEff_716;
}

// @decomp va=0x1406e4570 size=70 status=cleaned symbol=SetBit3AndNotify_6e4570
extern "C" DECOMP_NOINLINE void SetBit3AndNotify_6e4570(u8* self, bool set)
{
    u32 oldVal = FieldRef<u32>(self, 0xA34);
    u32 newVal = oldVal & ~8u;
    if (set)
        newVal |= 8u;
    if (oldVal != newVal)
    {
        FieldRef<u32>(self, 0xA34) = newVal;
        sub_14061a4d0(self);
        sub_14061a530(self);
    }
}
} // namespace ag_u3

// --- Merged from c_client_ops_68.cpp ---
namespace ag_u4 {
// Client entity Squirrel native helpers (wave 6H).

namespace
{
struct SqObj
{
    u32 type;
    u32 pad04;
    u64 val;
};
static_assert(sizeof(SqObj) == 0x10, "SqObj size");

struct SqVM
{
    u8 pad00[0x58];
    SqObj* m_pStack;
    u8* m_pShared;
};

extern "C" {
    void* sub_1404847a0();
    void sub_140487680(void* mgr, void* ctx, const char* name);
    void sub_141055b50(void* err, void* vm);

    extern void* g_pDispatchCtx_7ac;
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}

static __forceinline s32 SqReturn(SqVM* vm, s32 count)
{
    u8* shared = vm->m_pShared;
    if (FieldRef<s32>(shared, 0x4438) == 0)
        return count;
    sub_141055b50(FieldRef<void*>(shared, 0x4428), vm);
    return -1;
}
} // namespace

// @decomp va=0x1407ac730 size=120 status=cleaned symbol=SqDispatchStr_7ac730
extern "C" DECOMP_NOINLINE s32 SqDispatchStr_7ac730(SqVM* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pStack[1].val + 0x40);
    void* ctx = g_pDispatchCtx_7ac;
    sub_140487680(sub_1404847a0(), ctx, name);
    return SqReturn(vm, 0);
}
} // namespace ag_u4
