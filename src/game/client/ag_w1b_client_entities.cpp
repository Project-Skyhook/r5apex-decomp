// @decomp-ltcg
// Client entities: bone accessors, lock-free ring queues, effect flags, callback registration,
// entity list lookups, Squirrel boolean setters, bitstream writers, resource cost checks,
// entity handle helpers, UI button flags, and engine proxy/helper routines.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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
    s32 m_nAllocCount;
    s32 m_nGrowSize;
    s32 m_Size;
};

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
    extern u8 g_ScriptFlagB_14D4108BC;
    extern u8 g_ScriptFlagC_14D4108BE;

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
    g_ScriptFlagB_14D4108BC = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
    return CheckVMReturn(v, 0);
}

// @decomp va=0x1407b1390 symbol=SQ_SetFlagC_1407B1390 status=cleaned name=sub_1407b1390 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetFlagC_1407B1390(SQVM* v)
{
    g_ScriptFlagC_14D4108BE = (*reinterpret_cast<s32*>(v->m_pArgs + 0x18) != 0);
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
