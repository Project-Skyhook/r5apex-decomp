// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>
#include "vscript/script_numeric.h"
#include <stdarg.h>
#include <string.h>
#include "vscript/script_instance.h"
#include "tier1/utl_buffer_purge.h"

// --- Merged from sv_world_ops_28.cpp ---
namespace ag_u0 {
// Server networked variable setter helpers.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct NetVarDesc {
    u8 m_pad00[0x0c];
    s32 m_type;   // +0x0c
    u32 m_offset; // +0x10
    u8 m_pad14[0x0c];
};
static_assert(sizeof(NetVarDesc) == 0x20, "NetVarDesc size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    extern NetVarDesc g_netVars_169509820[]; // 0x169509820

    s32 __cdecl sub_140b62790(void* self, const char* name); // 0x140b62790
    void __cdecl sub_1408ddb70(const char* fmt, ...); // 0x1408ddb70
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x494];
    CBaseHandle m_h49c; // 0x49c
};

extern "C" {

// @decomp va=0x140d0c200 size=168 status=cleaned symbol=sub_140d0c200
void __fastcall sub_140d0c200(CBaseEntity* self, const char* name, bool val) {
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return;
    CBaseEntity* target = self->m_h49c.Get();
    if (g_netVars_169509820[idx].m_type != 0) {
        sub_1408ddb70("Network var \"%s\" is not a bool", name);
        return;
    }
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, u32, bool)>(target->vtable[0x8f0 / 8])(
        target, g_netVars_169509820[idx].m_offset, val);
}

// @decomp va=0x140d0c420 size=166 status=cleaned symbol=sub_140d0c420
void __fastcall sub_140d0c420(CBaseEntity* self, const char* name, float val) {
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return;
    CBaseEntity* target = self->m_h49c.Get();
    if (g_netVars_169509820[idx].m_type != 6) {
        sub_1408ddb70("Network var \"%s\" is not a time", name);
        return;
    }
    reinterpret_cast<void(__fastcall*)(CBaseEntity*, u32, float)>(target->vtable[0x908 / 8])(
        target, g_netVars_169509820[idx].m_offset, val);
}

} // extern "C"
} // namespace ag_u0

// --- Merged from sv_world_ops_29.cpp ---
namespace ag_u1 {
// Server entity local/world origin and angle accessors.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

struct CBaseEntity;
struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u64 m_pad20;
    u64 m_pad28;
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct Vec3 {
    float x, y, z;
};
static_assert(sizeof(Vec3) == 12, "Vec3 size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
    void __cdecl CalcAbsPosition_140d00790(CBaseEntity* self); // 0x140d00790
}

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const {
        if (m_Index != 0xffffffffu) {
            u32 i = m_Index;
            if (g_entInfoList[static_cast<u16>(i)].m_serialNumber == (i >> 16))
                return g_entInfoList[static_cast<u16>(i)].m_pEntity;
        }
        return nullptr;
    }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x228];
    u32 m_flags230; // 0x230
    u8 pad234[0xdc];
    CBaseHandle m_hParent; // 0x310
    u8 pad314[0x13c];
    Vec3 m_absOrigin; // 0x450
    Vec3 m_absAngles; // 0x45c
    u8 pad468[0xec];
    Vec3 m_localOrigin; // 0x554
    Vec3 m_localAngles; // 0x560
};

extern "C" {

// @decomp va=0x140d03c40 size=132 status=cleaned symbol=shared_vfunc_d03c40
Vec3* __fastcall shared_vfunc_d03c40(CBaseEntity* self, Vec3* out) {
    Vec3 tmp;
    if (self->m_hParent.Get()) {
        tmp = self->m_localOrigin;
    } else {
        if (u8(self->m_flags230 >> 11) & 1)
            CalcAbsPosition_140d00790(self);
        tmp = self->m_absOrigin;
    }
    *out = tmp;
    return out;
}

// @decomp va=0x140d03cd0 size=132 status=cleaned symbol=shared_vfunc_d03cd0
Vec3* __fastcall shared_vfunc_d03cd0(CBaseEntity* self, Vec3* out) {
    Vec3 tmp;
    if (self->m_hParent.Get()) {
        tmp = self->m_localAngles;
    } else {
        if (u8(self->m_flags230 >> 11) & 1)
            CalcAbsPosition_140d00790(self);
        tmp = self->m_absAngles;
    }
    *out = tmp;
    return out;
}

} // extern "C"
} // namespace ag_u1

// --- Merged from sv_world_ops_3.cpp ---
namespace ag_u2 {
// CanTargetEntity: rejects self, flagged, masked, dead/spectator, or friendly entities when selecting targets.

namespace EntCA1440
{
struct BaseEntity
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;   // +0x234
    byte pad238[0x261];
    u8 m_bFlag499;    // +0x499
    byte pad49A[0x11a];
    u8 m_spawnflags;  // +0x5b4
    byte pad5B5[0x533];
    u64 m_uMaskAE8;   // +0xae8
};

struct Filter
{
    byte pad00[0x08];
    BaseEntity* m_pOwner; // +0x08
};

extern "C" bool IsDead_140B5A030(BaseEntity* ent, bool flag);
extern "C" bool IsSpectator_140B55BB0(BaseEntity* ent);
extern "C" s32 CheckRelation_140CDB7F0(BaseEntity* owner, BaseEntity* target);

using BoolFn = bool (*)(BaseEntity*);
} // namespace EntCA1440

// @decomp va=0x140ca1440 symbol=CanTargetEntity_140CA1440 status=cleaned name=sub_140ca1440 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanTargetEntity_140CA1440(EntCA1440::Filter* self, EntCA1440::BaseEntity* ent)
{
    using namespace EntCA1440;
    BaseEntity* owner = self->m_pOwner;
    if (ent == owner)
        return false;
    if (ent->m_bFlag499)
        return false;
    if (!(ent->m_uMaskAE8 & owner->m_uMaskAE8))
        return false;

    if (reinterpret_cast<BoolFn>(ent->vtbl[0x2e8 / 8])(ent))
    {
        if (ent->m_fEffects & 0x8000u)
            return false;
        BaseEntity* player = reinterpret_cast<BoolFn>(ent->vtbl[0x2e8 / 8])(ent) ? ent : nullptr;
        if (IsDead_140B5A030(player, true) || IsSpectator_140B55BB0(player))
            return false;
    }
    if (ent->m_spawnflags & 1)
        return false;
    BaseEntity* owner2 = self->m_pOwner;
    if (reinterpret_cast<BoolFn>(ent->vtbl[0x230 / 8])(ent) &&
        CheckRelation_140CDB7F0(owner2, ent) != 1)
    {
        return false;
    }
    return true;
}
} // namespace ag_u2

// --- Merged from sv_world_ops_30.cpp ---
namespace ag_u3 {
// Server and world entity dirty-flag, handle, thread-local allocator, and constructor helpers.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef short s16;
typedef int s32;
typedef long long s64;

struct CBaseEntity;

struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* m_pEdicts; // 0x78
};

struct CBaseHandle {
    u32 m_Index;
    __forceinline CBaseEntity* Get() const;
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;             // 0x58
    u8 pad5a[0x2ce];
    u8 m_phys328[0x28];        // 0x328
    u32 m_physFlags350;        // 0x350
    u8 pad354[0x2e8];
    u8 m_flag63c;              // 0x63c
    u8 pad63d[0xf1b];
    CBaseHandle m_ring1558[8]; // 0x1558
    s32 m_head1578;            // 0x1578
    s32 m_count157c;           // 0x157c
    u8 pad1580[0x48f4];
    u8 m_flag5e74;             // 0x5e74
    u8 pad5e75[0x4cf];
    CBaseHandle m_h6344;       // 0x6344
};

extern "C" {
    extern u8 __ImageBase[];
    extern CEntInfo g_entInfoList[];                   // 0x14241f1a8
    extern CGlobalVarsBase* g_pGlobals_14d4ec368;      // 0x14d4ec368
    extern void* g_pObj_14d4ec388;                     // 0x14d4ec388
    extern u32 g_tid_1641e443c;                        // 0x1641e443c
    extern void* g_pFallbackA_14d4d9700;               // 0x14d4d9700
    extern void* g_pFallbackB_14d4ea680;               // 0x14d4ea680
    extern u8 g_vtD03_14150da40[];                     // 0x14150da40

    extern u32 (__fastcall* GetCurrentThreadId_imp)(); // 0x141296978

    void __cdecl sub_1408ddb70(const char* fmt, ...);              // 0x1408ddb70
    void __cdecl sub_140ce3770(CBaseEntity* self, u8 flag);        // 0x140ce3770
    void __cdecl sub_140b72a90(void* phys, u32 flags);             // 0x140b72a90
    void __cdecl sub_140b75090(void* phys);                        // 0x140b75090
    void __cdecl sub_140b74d70(void* phys);                        // 0x140b74d70
}

__forceinline CBaseEntity* CBaseHandle::Get() const {
    if (m_Index == 0xffffffffu)
        return nullptr;
    CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
    return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
}

static __forceinline void MarkDirty(CBaseEntity* self) {
    s16 idx = self->m_edict58;
    if (idx != -1) {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        _InterlockedOr16(&flags[idx], 0x200);
    }
}

extern "C" {

// @decomp va=0x140c44b60 size=84 status=cleaned symbol=sub_140c44b60
void* __fastcall sub_140c44b60() {
    u32 isNotMain = (GetCurrentThreadId_imp() != g_tid_1641e443c) ? 1u : 0u;
    s32 slot = *reinterpret_cast<s32*>(__ImageBase + static_cast<u64>(isNotMain) * 4 + 0x0d4ee8b8);
    if (slot != 0) {
        void* p = *reinterpret_cast<void**>(
            __ImageBase + (static_cast<u64>(isNotMain) * 0x200 + static_cast<s64>(slot)) * 8 + 0x0d4ee8b8);
        if (p)
            return p;
    }
    return !isNotMain ? g_pFallbackA_14d4d9700 : g_pFallbackB_14d4ea680;
}

// @decomp va=0x140d03e00 size=97 status=cleaned symbol=sub_140d03e00
CBaseEntity* __fastcall sub_140d03e00(CBaseEntity* self) {
    sub_140ce3770(self, 1);
    self->vtable = reinterpret_cast<void**>(g_vtD03_14150da40);
    self->m_flag63c = 0;
    void* phys = self->m_phys328;
    sub_140b72a90(phys, *reinterpret_cast<u32*>(reinterpret_cast<u8*>(phys) + 0x28) | 0x4000u);
    sub_140b75090(self->m_phys328);
    sub_140b74d70(self->m_phys328);
    return self;
}

// @decomp va=0x140dd7ef0 size=98 status=cleaned symbol=sub_140dd7ef0
void __fastcall sub_140dd7ef0(CBaseEntity* self) {
    s16 idx = self->m_edict58;
    s32 edict = (idx != -1) ? idx : 0;
    void* obj = g_pObj_14d4ec388;
    u8 val = reinterpret_cast<u8(__fastcall*)(void*, s32)>((*reinterpret_cast<void***>(obj))[0x78 / 8])(obj, edict);
    if (self->m_flag5e74 != val) {
        MarkDirty(self);
        self->m_flag5e74 = val;
    }
}

// @decomp va=0x140dc59c0 size=193 status=cleaned symbol=sub_140dc59c0
void __fastcall sub_140dc59c0(CBaseEntity* self, CBaseEntity* pet) {
    if (pet && !reinterpret_cast<bool(__fastcall*)(CBaseEntity*)>(pet->vtable[0x230 / 8])(pet)) {
        sub_1408ddb70("SetPetTitan: Pet is not an NPC");
        return;
    }
    if (self->m_h6344.Get() != pet) {
        MarkDirty(self);
        if (pet) {
            self->m_h6344.m_Index = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pet) + 8);
            return;
        }
        self->m_h6344.m_Index = 0xffffffffu;
    }
}

// @decomp va=0x140c25120 size=195 status=cleaned symbol=sub_140c25120
int __fastcall sub_140c25120(CBaseEntity* self, CBaseEntity* target) {
    for (s32 i = self->m_count157c - 1; i > 0; --i) {
        s32 idx = (self->m_head1578 + i) % 8;
        if (self->m_ring1558[idx].Get() == target) {
            s32 prevIdx = (idx == 0) ? 7 : (idx - 1);
            CBaseEntity* prev = self->m_ring1558[prevIdx].Get();
            if (!prev)
                return 0;
            return reinterpret_cast<int(__fastcall*)(CBaseEntity*)>(prev->vtable[0x270 / 8])(prev);
        }
    }
    return 0;
}

} // extern "C"
} // namespace ag_u3

// --- Merged from sv_world_ops_31.cpp ---
namespace ag_u4 {
// Server entity networked flag setters using CNetworkVarBase-style subobjects.

typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* m_pEdicts; // 0x78
};

extern "C" {
    extern CGlobalVarsBase* g_pGlobals_14d4ec368;     // 0x14d4ec368
    void __cdecl sub_1408ddb70(const char* fmt, ...); // 0x1408ddb70
}

template<size_t Offset, size_t VfuncOff>
struct CNetFlagField {
    u32 m_val;

    __forceinline void Set(const u32& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }

    __forceinline void operator|=(u32 bit) { Set(m_val | bit); }
    __forceinline void operator&=(u32 mask) { Set(m_val & mask); }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;                             // 0x58
    u8 pad5a[0x1e];
    const char* m_name78;                      // 0x78
    u8 pad80[0x80];
    CNetFlagField<0x100, 0x620> m_visFlags100; // 0x100
    u8 pad104[0x130];
    CNetFlagField<0x234, 0x6f8> m_flags234;    // 0x234
};

static __forceinline void SetNameVisibleFlag(CBaseEntity* self, bool enable, u32 bit) {
    if (!reinterpret_cast<bool(__fastcall*)(CBaseEntity*)>(self->vtable[0x630 / 8])(self)) {
        const char* name = self->m_name78;
        sub_1408ddb70("NameVisible network flags not implemented for this entity type: %s", name ? name : "");
        return;
    }
    if (enable)
        self->m_visFlags100 |= bit;
    else
        self->m_visFlags100 &= ~bit;
}

static __forceinline void MarkEdictBit(CBaseEntity* self, short bit, bool set) {
    s16 idx = self->m_edict58;
    if (idx != -1) {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        if (set)
            _InterlockedOr16(&flags[idx], bit);
        else
            _InterlockedAnd16(&flags[idx], static_cast<short>(~bit));
    }
}

extern "C" {

// @decomp va=0x140d098d0 size=127 status=cleaned symbol=SetNameVisibleToOwner
void __fastcall SetNameVisibleToOwner(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 1u);
}

// @decomp va=0x140d09950 size=127 status=cleaned symbol=SetNameVisibleToFriendly
void __fastcall SetNameVisibleToFriendly(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 2u);
}

// @decomp va=0x140d099d0 size=127 status=cleaned symbol=SetNameVisibleToEnemy
void __fastcall SetNameVisibleToEnemy(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 4u);
}

// @decomp va=0x140d09a50 size=127 status=cleaned symbol=SetNameVisibleToNeutral
void __fastcall SetNameVisibleToNeutral(CBaseEntity* self, bool enable) {
    SetNameVisibleFlag(self, enable, 8u);
}

// @decomp va=0x140d641b0 size=116 status=cleaned symbol=sub_140d641b0
void __fastcall sub_140d641b0(CBaseEntity* self) {
    u32 v = self->m_flags234.m_val;
    if (!(v & 0x08000000u)) {
        self->m_flags234.Set(v | 0x08000000u);
        MarkEdictBit(self, 0x400, true);
    }
}

// @decomp va=0x140d64230 size=116 status=cleaned symbol=sub_140d64230
void __fastcall sub_140d64230(CBaseEntity* self) {
    if (self->m_flags234.m_val & 0x08000000u) {
        self->m_flags234.Set(self->m_flags234.m_val & ~0x08000000u);
        MarkEdictBit(self, 0x400, false);
    }
}

} // extern "C"
} // namespace ag_u4

// --- Merged from sv_world_ops_32.cpp ---
namespace ag_u5 {
// Server and world CNetworkVarBase-style handle and integer field setters.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

struct CBaseEntity;

struct CEntInfo {
    CBaseEntity* m_pEntity;
    u32 m_serialNumber;
    u32 m_pad;
    u8 m_rest[0x20];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo size");

extern "C" {
    extern CEntInfo g_entInfoList[]; // 0x14241f1a8
}

template<size_t Off>
struct CNetHandleField {
    u32 m_Index;

    __forceinline CBaseEntity* Get() const {
        if (m_Index == 0xffffffffu)
            return nullptr;
        CEntInfo& e = g_entInfoList[static_cast<u16>(m_Index)];
        return (e.m_serialNumber == (m_Index >> 16)) ? e.m_pEntity : nullptr;
    }

    __forceinline void Notify() {
        u8* outer = reinterpret_cast<u8*>(this) - Off;
        reinterpret_cast<void(__fastcall*)(void*, void*)>(
            (*reinterpret_cast<void***>(outer))[0])(outer, this);
    }

    __forceinline void Set(CBaseEntity* val) {
        if (Get() != val) {
            Notify();
            if (val)
                m_Index = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(val) + 8);
            else
                m_Index = 0xffffffffu;
        }
    }
};

template<typename T, size_t Offset, size_t VfuncOff>
struct CNetVarField {
    T m_val;

    __forceinline void operator=(const T& v) {
        if (m_val != v) {
            u8* outer = reinterpret_cast<u8*>(this) - Offset;
            reinterpret_cast<void(__fastcall*)(void*, void*)>(
                (*reinterpret_cast<void***>(outer))[VfuncOff / 8])(outer, this);
            m_val = v;
        }
    }

    __forceinline void operator+=(T d) { *this = m_val + d; }
};

struct CBaseEntity {
    void** vtable;
    u8 pad08[0x50];
    s16 m_edict58;                             // 0x58
    u8 pad5a[0x42e];
    s32 m_maxHealth488;                        // 0x488
    CNetVarField<s32, 0x48c, 0x7b8> m_health;  // 0x48c
    u8 pad490[0x14];
    u8 m_lifeState4a4;                         // 0x4a4
    u8 pad4a5[0x03];
    u32 m_flags4a8;                            // 0x4a8
};

extern "C" {

// @decomp va=0x140dd5640 size=119 status=cleaned symbol=sub_140dd5640
void __fastcall sub_140dd5640(u8* self, CBaseEntity* val) {
    reinterpret_cast<CNetHandleField<0x21c>*>(self + 0x5cac)->Set(val);
}

// @decomp va=0x140e5b030 size=119 status=cleaned symbol=sub_140e5b030
CBaseEntity* __fastcall sub_140e5b030(CNetHandleField<0x0c>* field, CBaseEntity* val) {
    field->Set(val);
    return val;
}

// @decomp va=0x140ce7400 size=198 status=cleaned symbol=shared_vfunc_ce7400
s32 __fastcall shared_vfunc_ce7400(CBaseEntity* self, float amount) {
    if (self->m_edict58 == -1 || self->m_flags4a8 > 0 || self->m_lifeState4a4 != 2)
        return 0;
    s32 maxH = self->m_maxHealth488;
    s32 cur = self->m_health.m_val;
    if (cur >= maxH)
        return 0;
    s32 old = cur;
    self->m_health += static_cast<s32>(amount);
    if (self->m_health.m_val > maxH)
        self->m_health = maxH;
    return self->m_health.m_val - old;
}

} // extern "C"
} // namespace ag_u5

// --- Merged from sv_world_ops_33.cpp ---
namespace ag_u6 {
// Server entity route lookup and forwarding helper.

namespace AgW2iSrvRoute
{
struct NPC
{
    struct Methods
    {
        void* pad[0xcd8 / 8];
        int (*FindRoute)(NPC*, const void*);
    };
    Methods* methods;
};

extern "C" bool SetRoute_140edb3f0(NPC*, const void*, int);
} // namespace AgW2iSrvRoute

using namespace AgW2iSrvRoute;

extern "C" {

// @decomp va=0x140d2aa80 size=71 status=cleaned symbol=FindAndSetRoute_140D2AA80
DECOMP_NOINLINE bool FindAndSetRoute_140D2AA80(u8* self, const void* goal)
{
    NPC* npc = reinterpret_cast<NPC*>(self - 0x5968);
    const int route = npc->methods->FindRoute(npc, goal);
    if (!route)
        return false;
    return SetRoute_140edb3f0(npc, goal, route);
}

} // extern "C"
} // namespace ag_u6

// --- Merged from sv_world_ops_34.cpp ---
namespace ag_u7 {
// Server and world exact utility, entity factory, hash lookup, and script binding twins.

namespace AgW2iSrvTwinsA
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

struct SqRefVtbl
{
    void* pad00;
    void (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32 m_nRefCount;
};

struct SqStr
{
    u8 pad00[0x40];
    char m_szText[1];
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32 nVal;
        float fVal;
        void* pVal;
        SqStr* pStr;
        SqRefObj* pRef;
    };
};

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x58];
    SqObj* m_pStackBase;     // +0x58
    SqSharedState* m_pShared;// +0x60
    u8 pad68[0x10];
    u32 m_nTop;              // +0x78
    u8 pad7C[0x0C];
    SqObj* m_pStack;         // +0x88
};

struct ScriptHolder
{
    void* methods;
    ScriptNumeric::VM* vm;
};

struct ScriptArg
{
    union
    {
        void* object;
        s32 value;
    };
    s32 length;
    union
    {
        s32 type;
        struct
        {
            s16 flags;
            s16 kind;
        };
    };
};

struct HashSlot
{
    u64 key;
    u64 pad08;
    void* val;
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot size");

template<typename T>
struct UtlMem
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* a = g_pMemAlloc_14d40b538;
                if (!a)
                {
                    a = CreateGlobalMemAlloc_140462930();
                    g_pMemAlloc_14d40b538 = a;
                }
                a->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct StorageContainer
{
    const char* vtbl;
    u8 pad08[0x10];
    UtlMem<u8> m_mem;
};

struct PlayerVtbl
{
    u8 pad00[0x230];
    bool (*CheckActive)(void* self);
};

struct PlayerEnt
{
    PlayerVtbl* vtbl;
    u8 pad08[0x5b38];
    s32 m_nSlot; // +0x5b40
};

struct SlotInfo
{
    u8 pad00[0x10dc];
    s32 m_nMode;     // +0x10dc
    u8 pad10e0[0xd30];
};
static_assert(sizeof(SlotInfo) == 0x1e10, "SlotInfo size");

struct UtlListNode8
{
    u8 pad00[0x04];
    u16 prev; // +0x04
    u16 next; // +0x06
};
static_assert(sizeof(UtlListNode8) == 0x08, "UtlListNode8 size");

struct UtlList8
{
    UtlListNode8* m_pMem;  // +0x00
    u8 pad08[0x10];
    u16 m_nHead;           // +0x18
    u16 m_nTail;           // +0x1a
    u16 m_nFirstFree;      // +0x1c
    u16 m_nCount;          // +0x1e
    u16 pad20;
    u16 m_nMaxAlloc;       // +0x22
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc_14d40b538;                  // 0x14d40b538
    IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930();   // 0x140462930
    void* __fastcall FactoryMemset_14119ffd0(void*, s32, size_t); // 0x14119ffd0

    extern ScriptHolder* g_pScript_14d4ea680;                 // 0x14d4ea680
    extern const ScriptNumeric::Value* g_pTarget_141729a48;   // 0x141729a48
    extern const ScriptNumeric::Value g_Key_142348b20;        // 0x142348b20
    void PushString_141061b50(ScriptNumeric::VM*, const char*, s32); // 0x141061b50
    void Call_141055f90(ScriptHolder*, s32, bool);            // 0x141055f90

    extern void* g_KeyMgr_1695075e8;                          // 0x1695075e8
    bool CheckKey_140c197b0(const char* name, u32* outId);    // 0x140c197b0
    void QueryKey_140c18ea0(void* mgr, const char* name, u32 id, s32* outVal); // 0x140c18ea0
    void Sq_RaiseError_141055b50(void* cb, SQVM* vm);         // 0x141055b50

    u8* __fastcall SrvEntCtor_140db6410(u8* p);               // 0x140db6410
    bool __fastcall SrvEntInit_140ce4cd0(u8* p, void* name);  // 0x140ce4cd0
    void __fastcall SrvEntDtor_140db7dc0(u8* p);              // 0x140db7dc0

    void* __fastcall GetScriptInst_140b5eb70(void* ent);      // 0x140b5eb70
    void Script_CallEvent_141055bf0(void* vm, void* cb, ScriptArg* args, s32 argc, void* ctx, void* out); // 0x141055bf0

    extern u8 g_HashBase_16723fb30[];                         // 0x16723fb30
    void sub_140fb39c0(void* obj, u32 key, u32 size, u64* out); // 0x140fb39c0

    void* sub_1401b5a00();                                    // 0x1401b5a00
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap); // 0x1411abf48
    extern char g_buf_16a3370f0[0x400];                       // 0x16a3370f0

    void Fn_140223880(void* p);                               // 0x140223880
    extern const char g_vtbl_1414d92f8[];                     // 0x1414d92f8
    void Fn_140bbf470(void* p);                               // 0x140bbf470

    bool SQ_Helper_140c7d0a0(const char* a, const char* b);   // 0x140c7d0a0
    void sq_pushbool_141061cd0(SQVM* vm, s32 val);            // 0x141061cd0

    extern SlotInfo* g_pSlotTable_165e4b850;                  // 0x165e4b850
    extern char g_spaces_16a315c50[0x80];                     // 0x16a315c50
}

static FORCEINLINE void PopScriptVal(ScriptNumeric::VM* vm)
{
    using namespace ScriptNumeric;
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushScriptVal(ScriptNumeric::VM* vm, const ScriptNumeric::Value* src)
{
    using namespace ScriptNumeric;
    Value source = *src;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
}

static FORCEINLINE void PushScriptGlobal(ScriptNumeric::VM* vm, const ScriptNumeric::Value& src)
{
    using namespace ScriptNumeric;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (src.type & 0x08000000)
        ++src.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}

static FORCEINLINE void SqPushObj(SQVM* vm, const SqObj& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    SqObj* dst = &vm->m_pStack[top];
    if (dst->type & 0x08000000u)
    {
        SqRefObj* ref = dst->pRef;
        *dst = obj;
        if (--ref->m_nRefCount == 0)
            ref->vtbl->Release(ref);
    }
    else
    {
        *dst = obj;
    }
}

static FORCEINLINE s32 SqEpilogue(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (ss->m_nError == 0)
        return ret;
    Sq_RaiseError_141055b50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void* FindHashEntry(u64 key)
{
    HashSlot* table = reinterpret_cast<HashSlot*>(g_HashBase_16723fb30 + 0x1000);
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

static FORCEINLINE int VsnPrintf(char* buf, size_t maxLen, const char* fmt, va_list ap)
{
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    int n = sub_1411abf48(*opts | 1, buf, maxLen, fmt, nullptr, ap);
    return (n < 0) ? -1 : n;
}

} // namespace AgW2iSrvTwinsA

using namespace AgW2iSrvTwinsA;

extern "C" {

// @decomp va=0x140e51c10 size=355 status=cleaned symbol=Script_CallWithStr_140E51C10
DECOMP_NOINLINE void Script_CallWithStr_140E51C10(const char* str)
{
    ScriptNumeric::VM* vm = g_pScript_14d4ea680->vm;
    PushScriptVal(vm, g_pTarget_141729a48);
    PushScriptGlobal(vm, g_Key_142348b20);
    PushString_141061b50(vm, str, -1);
    Call_141055f90(g_pScript_14d4ea680, 2, false);
    PopScriptVal(vm);
}

// @decomp va=0x140c89d40 size=222 status=cleaned symbol=SqQueryKeyInt_140C89D40
DECOMP_NOINLINE s32 SqQueryKeyInt_140C89D40(SQVM* vm)
{
    const char* name = static_cast<const char*>(vm->m_pStackBase[1].pVal) + 0x40;
    u32 id;
    s32 val;
    if (!CheckKey_140c197b0(name, &id))
    {
        val = 0;
    }
    else
    {
        s32 out = 0;
        QueryKey_140c18ea0(g_KeyMgr_1695075e8, name, id, &out);
        val = out;
    }
    SqObj obj;
    obj.type = 0x5000002u;
    obj.flags = 0;
    obj.pVal = nullptr;
    obj.nVal = val;
    SqPushObj(vm, obj);
    return SqEpilogue(vm, 1);
}

// @decomp va=0x140e5aea0 size=198 status=cleaned symbol=CEntityFactory_140E5AEA0
DECOMP_NOINLINE void* CEntityFactory_140E5AEA0(void*, void* name)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    u8* raw = static_cast<u8*>(g_pMemAlloc_14d40b538->Alloc(0x7ef0));
    FactoryMemset_14119ffd0(raw, 0, 0x7ef0);
    u8* ent = raw ? SrvEntCtor_140db6410(raw) : nullptr;
    if (!SrvEntInit_140ce4cd0(ent, name))
    {
        if (ent)
        {
            SrvEntDtor_140db7dc0(ent);
            if (!g_pMemAlloc_14d40b538)
                g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538->Free(ent);
            return nullptr;
        }
    }
    if (!ent)
    {
        _ReadWriteBarrier();
        return nullptr;
    }
    return ent + 0x40;
}

// @decomp va=0x140c3bd00 size=131 status=cleaned symbol=Script_DispatchPair_140C3BD00
DECOMP_NOINLINE void Script_DispatchPair_140C3BD00(u8* self, u8* other)
{
    if (*reinterpret_cast<s32*>(self + 0xcb8) != 0x1000001)
    {
        void* otherInst = GetScriptInst_140b5eb70(other);
        void* selfInst = GetScriptInst_140b5eb70(self);
        ScriptArg args[2];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[0].object = selfInst;
        args[1].object = otherInst;
        Script_CallEvent_141055bf0(g_pScript_14d4ea680, self + 0xcb8, args, 2, nullptr, nullptr);
    }
}

// @decomp va=0x140c8df20 size=126 status=cleaned symbol=HashLookup_140C8DF20
DECOMP_NOINLINE u64 HashLookup_140C8DF20(u64 self, u64 key, u32 subKey)
{
    sub_140fb39c0(FindHashEntry(key), subKey, 8u, &self);
    return self;
}

// @decomp va=0x140e38e30 size=124 status=cleaned symbol=FormatMsg_140E38E30
DECOMP_NOINLINE const char* FormatMsg_140E38E30(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = VsnPrintf(g_buf_16a3370f0, sizeof(g_buf_16a3370f0), fmt, args);
    va_end(args);
    if (static_cast<u32>(n) > 0x3FFu)
        g_buf_16a3370f0[0x3FF] = '\0';
    return g_buf_16a3370f0;
}

// @decomp va=0x140c680d0 size=79 status=cleaned symbol=Player_CheckSlotMode_140C680D0
DECOMP_NOINLINE bool Player_CheckSlotMode_140C680D0(PlayerEnt* self)
{
    if (self && self->vtbl->CheckActive(self))
    {
        s32 mode = g_pSlotTable_165e4b850[self->m_nSlot].m_nMode;
        if (static_cast<u32>(mode - 9) <= 1)
            return true;
    }
    return false;
}

// @decomp va=0x140c68590 size=50 status=cleaned symbol=FillSpaces_140C68590
DECOMP_NOINLINE char* FillSpaces_140C68590(s32 count)
{
    s32 n = count * 2;
    s32 i = 0;
    for (; i < n && i < 127; ++i)
        g_spaces_16a315c50[i] = ' ';
    g_spaces_16a315c50[i] = '\0';
    return g_spaces_16a315c50;
}

// @decomp va=0x140c8db80 size=113 status=cleaned symbol=UtlList_RemoveAll_140C8DB80
DECOMP_NOINLINE void UtlList_RemoveAll_140C8DB80(UtlList8* self)
{
    if (self->m_nMaxAlloc == 0xffff)
        return;
    u16 i = self->m_nHead;
    while (i != 0xffff)
    {
        u16 next = self->m_pMem[i].next;
        UtlListNode8& elem = self->m_pMem[i];
        elem.prev = i;
        elem.next = (next == 0xffff) ? self->m_nFirstFree : next;
        i = next;
    }
    if (self->m_nHead != 0xffff)
        self->m_nFirstFree = self->m_nHead;
    self->m_nHead = 0xffff;
    self->m_nTail = 0xffff;
    self->m_nCount = 0;
}

} // extern "C"
} // namespace ag_u7

// --- Merged from sv_world_ops_35.cpp ---
namespace ag_u8 {
// Server and world exact VM-context, team entity array, and entity handle vector script helpers.

namespace AgW2jSrvTwinsA
{

struct SqRefVtbl
{
    void* pad00;
    void (*Release)(void* self);
};

struct SqRefObj
{
    SqRefVtbl* vtbl;
    u32 m_nRefCount;
};

struct SqObj
{
    u32 type;
    u32 flags;
    union
    {
        s32 nVal;
        float fVal;
        void* pVal;
        SqRefObj* pRef;
    };
};
static_assert(sizeof(SqObj) == 0x10, "SqObj size");

struct SqSharedState
{
    u8 pad00[0x4428];
    void* m_pErrorCb;
    u8 pad4430[0x08];
    s32 m_nError;
};

struct SQVM
{
    u8 pad00[0x58];
    SqObj* m_pStackBase;      // +0x58
    SqSharedState* m_pShared; // +0x60
    u8 pad68[0x10];
    u32 m_nTop;               // +0x78
    u8 pad7C[0x0C];
    SqObj* m_pStack;          // +0x88
};

struct RootVM
{
    u8 pad00[0x38];
    s32 idx38;
};

struct ServerEntSQ
{
    u8 pad00[0x499];
    u8 m_b499;                // +0x499
    u8 pad49A[0xFA];
    s32 m_nTeam594;           // +0x594
    u8 pad598[0x6F0];
    u32* m_arrC88;            // +0xC88
    u8 padC90[0x10];
    s32 m_countCA0;           // +0xCA0
};

struct EntHandleEntry
{
    ServerEntSQ* pEnt;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

extern "C"
{
    extern RootVM* g_pServerVM_14d4ea680;
    extern RootVM* g_pClientVM_14d4d9700;
    extern u32 g_MainThreadId_1641e443c;
    extern s32 g_VMThreadSlot_14d4ee8b8[];
    extern u8 g_Flags_14d4ea6cc[];
    extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

    void PushBool_141061CD0(SQVM*, u32);
    void HandleErr_141055B50(void*, SQVM*);

    void SQ_NewArray_141062040(SQVM* vm, s32 initialSize);
    void SQ_ArrayAppend_1410621F0(SQVM* vm, s32 idx);
    bool ServerTeamMatch_140bb6920(s32 filterTeam, s32 entTeam);
    SqObj* GetEntScriptObj_140b5eb70(ServerEntSQ* ent);
    extern ServerEntSQ** g_ServerEnts_1657894a8;
    extern s32 g_ServerEntCount_1657894c0;
    extern EntHandleEntry g_EntList_14241f1a8[];
}

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM** base = reinterpret_cast<RootVM**>(g_VMThreadSlot_14d4ee8b8);
        RootVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SqSharedState* ss = vm->m_pShared;
    if (!ss->m_nError)
        return ret;
    HandleErr_141055B50(ss->m_pErrorCb, vm);
    return -1;
}

static FORCEINLINE void PushObj(SQVM* vm, const SqObj& obj)
{
    u32 isRef = obj.type & 0x08000000u;
    SqRefObj* ref = static_cast<const volatile SqObj&>(obj).pRef;
    if (isRef)
        ++ref->m_nRefCount;
    u32 top = vm->m_nTop++;
    SqObj* dst = &vm->m_pStack[top];
    if (isRef)
        ++ref->m_nRefCount;
    if (dst->type & 0x08000000u)
    {
        SqRefObj* old = dst->pRef;
        *dst = obj;
        if (--old->m_nRefCount == 0)
            old->vtbl->Release(old);
    }
    else
    {
        *dst = obj;
    }
    if (isRef && --ref->m_nRefCount == 0)
        ref->vtbl->Release(ref);
}

static FORCEINLINE ServerEntSQ* LookupServerEnt(const u32& h)
{
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntList_14241f1a8[h & 0xFFFFu];
        if (e->serial == (h >> 16))
            return e->pEnt;
    }
    return nullptr;
}

} // namespace AgW2jSrvTwinsA

using namespace AgW2jSrvTwinsA;

// @decomp va=0x140c83fa0 size=155 status=cleaned symbol=SQ_GetVMFlag_140C83FA0
extern "C" DECOMP_NOINLINE s32 SQ_GetVMFlag_140C83FA0(SQVM* vm)
{
    PushBool_141061CD0(vm, g_Flags_14d4ea6cc[GetCurrentRoot()->idx38]);
    return Finish(vm, 1);
}

// @decomp va=0x140c5c720 size=339 status=cleaned symbol=SQ_PushEntitiesByTeam_140C5C720
extern "C" DECOMP_NOINLINE s32 SQ_PushEntitiesByTeam_140C5C720(SQVM* vm, s32 team, bool useFilter)
{
    SQ_NewArray_141062040(vm, 0);
    ServerEntSQ** arr = (g_ServerEntCount_1657894c0 > 0) ? g_ServerEnts_1657894a8 : nullptr;
    for (s32 i = 0; i < g_ServerEntCount_1657894c0; ++i)
    {
        ServerEntSQ* ent = arr[i];
        if (!ent->m_b499)
        {
            s32 t = ent->m_nTeam594;
            bool match;
            if (useFilter)
                match = ServerTeamMatch_140bb6920(team, t);
            else if (team == -1)
                match = true;
            else if (team == -2)
                match = (t != 1);
            else
                match = (team == t);
            if (match)
            {
                SqObj* p = GetEntScriptObj_140b5eb70(ent);
                if (p)
                {
                    SqObj obj = *p;
                    PushObj(vm, obj);
                    SQ_ArrayAppend_1410621F0(vm, -2);
                }
            }
        }
    }
    return 1;
}

// @decomp va=0x140e27de0 size=321 status=cleaned symbol=SQ_PushEntHandleVec_140E27DE0
extern "C" DECOMP_NOINLINE s32 SQ_PushEntHandleVec_140E27DE0(ServerEntSQ* self, SQVM* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (s32 i = 0; i < self->m_countCA0; ++i)
    {
        ServerEntSQ* ent = LookupServerEnt(self->m_arrC88[i]);
        if (ent)
        {
            SqObj* p = GetEntScriptObj_140b5eb70(ent);
            if (p)
            {
                SqObj obj = *p;
                PushObj(vm, obj);
                SQ_ArrayAppend_1410621F0(vm, -2);
            }
        }
    }
    return 1;
}
} // namespace ag_u8

// --- Merged from sv_world_ops_36.cpp ---
namespace ag_u9 {
// Server and world exact spawner lookup, ammo/setting queries, temp formatter, and entity ctor.

namespace AgW2jSrvTwinsB
{
using namespace ScriptBinding;

struct SettingEntry
{
    u8 pad00[0xA00];
    s32 valA00;
    u8 padA04[0x1E10 - 0xA04];
};
static_assert(sizeof(SettingEntry) == 0x1E10, "SettingEntry size");

struct ConVar { u8 pad00[0x6C]; s32 value; };
struct Net { u8 p[0x28]; u32 flags; };
struct Ent { void** vtbl; u8 p[0x320]; Net n[1]; };

extern "C"
{
    void NewArray_141062040(VM*, int);
    Value* GetInstance_140B5EB70(u8*);
    void Append_1410621F0(VM*, int);
    void Push_141065150(VM*, Value);
    void TypeName_14109AED0(VM*, Value*, Value*);
    int ScriptError_1410833A0(VM*, const char*, ...);
    void Error_1408DDB70(const char*, ...);
    s32 LookupSetting_140F82F80(const char* name);

    extern u8* g_Spawners_165D2D670[];
    extern s64 g_SpawnerCount_165DAD670;
    extern SettingEntry* g_Settings_165E4B850;
    extern ConVar* g_ConVar_14239D888;

    u64* PrintfOptions_1401B5A00();
    int Vsnprintf_1411ABF48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);

    void BaseCtor_140CE3770(void*, int);
    extern void* g_vtbl_14154DA00;
    void SetNetFlags_140B72A90(Net*, u32);
    void EnableFlagE_140B75090(Net*);
    void PostFlagInit_140B74D70(Net*);
}

static FORCEINLINE void ExpectString(VM* vm, int index, const char*& out, Value& name)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    out = arg.stringObject + 0x40;
}

} // namespace AgW2jSrvTwinsB

using namespace AgW2jSrvTwinsB;

// @decomp va=0x140e5d280 size=393 status=cleaned symbol=GetSpawnerArrayByScriptName_140E5D280
extern "C" DECOMP_NOINLINE int GetSpawnerArrayByScriptName_140E5D280(VM* vm)
{
    const char* name = nullptr;
    Value typeName;
    ExpectString(vm, 1, name, typeName);
    NewArray_141062040(vm, 0);
    if (name && *name)
    {
        for (int i = 0; i < g_SpawnerCount_165DAD670; ++i)
        {
            u8* entity = g_Spawners_165D2D670[i];
            if (byte(*reinterpret_cast<unsigned*>(entity + 0xd8) >> 6) & 1)
                continue;
            const char* scriptName = reinterpret_cast<const char*>(entity + 0x248);
            if (!*scriptName || strcmp(scriptName, name))
                continue;
            if (Value* inst = GetInstance_140B5EB70(entity))
            {
                Push_141065150(vm, *inst);
                Append_1410621F0(vm, -2);
            }
        }
    }
    else
    {
        Error_1408DDB70("GetSpawnerArrayByScriptName(): No script name given.\n");
    }
    return Finish(vm, 1);
}

// @decomp va=0x140e79ac0 size=219 status=cleaned symbol=AmmoPool_GetCount_140E79AC0
extern "C" DECOMP_NOINLINE int AmmoPool_GetCount_140E79AC0(VM* vm)
{
    u8* entity;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&entity)))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) >= 8)
    {
        Error_1408DDB70("AmmoPool_GetCount: Invalid ammo pool type %d", index);
        value = 0;
    }
    else
        value = reinterpret_cast<int*>(entity + 0x6b28)[index];
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140e645c0 size=218 status=cleaned symbol=SQ_GetSettingInt_140E645C0
extern "C" DECOMP_NOINLINE int SQ_GetSettingInt_140E645C0(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    s32 idx = LookupSetting_140F82F80(name);
    s32 val;
    if (idx < 0)
    {
        Error_1408DDB70("Invalid setting '%s'", name);
        val = 0;
    }
    else
        val = g_Settings_165E4B850[idx].valA00;
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = val;
    return Push(vm, result);
}

// @decomp va=0x140c929b0 size=128 status=cleaned symbol=FormatTempServerMsg_140C929B0
extern "C" DECOMP_NOINLINE void FormatTempServerMsg_140C929B0(const char* format, ...)
{
    if (g_ConVar_14239D888->value != 0)
    {
        const char* message = format;
        va_list args;
        va_start(args, format);
        char buffer[4096];
        const auto savedArgs = args;
        const u64 options = *PrintfOptions_1401B5A00() | 1;
        Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
        va_end(args);
    }
}

// @decomp va=0x140e0d910 size=90 status=cleaned symbol=CEntityE0D910_Ctor_140E0D910
extern "C" DECOMP_NOINLINE Ent* CEntityE0D910_Ctor_140E0D910(Ent* self)
{
    BaseCtor_140CE3770(self, 0);
    self->vtbl = &g_vtbl_14154DA00;
    u8* nf = reinterpret_cast<u8*>(self) + 0x328;
    SetNetFlags_140B72A90(reinterpret_cast<Net*>(nf), *reinterpret_cast<u32*>(nf + 0x28) | 0x4000u);
    EnableFlagE_140B75090(reinterpret_cast<Net*>(nf));
    PostFlagInit_140B74D70(reinterpret_cast<Net*>(nf));
    return self;
}
} // namespace ag_u9

// --- Merged from sv_world_ops_37.cpp ---
namespace ag_u10 {
// Server CUtlVector insertion, entity link append, and multi-vector destructor twins.

namespace AgW2jSrvTwinsC
{

struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* p) = 0;
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateMemAlloc_140462930();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMemory
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + static_cast<s64>(ElemSize)) / static_cast<s64>(ElemSize);
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num);
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVector
{
    UtlMemory<ElemSize> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = static_cast<s64>(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
        m_Size += num;
    }

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = static_cast<s64>(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE void Shift(s32 index, s32 n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

struct LinkPair
{
    void* key;
    u8* entity;
};

struct LinkOwner
{
    u8 pad_00[0x10];
    UtlVector<16> links;
};

struct VecSlot
{
    BufferCleanup::Buffer storage;
    s32 count;
    u32 pad1C;
    u64 extra20;

    FORCEINLINE ~VecSlot()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
static_assert(sizeof(VecSlot) == 0x28, "VecSlot size");

struct MultiVecObj
{
    u64 pad00[2];
    VecSlot slots[7];
};
static_assert(sizeof(MultiVecObj) == 0x128, "MultiVecObj size");

extern "C" void DeleteMem_14117FCF0(void*, size_t);

} // namespace AgW2jSrvTwinsC

using namespace AgW2jSrvTwinsC;

// @decomp va=0x140c8f810 symbol=Vector_InsertBlock40_140C8F810 status=cleaned name=Vector_InsertBlock40_140C8F810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Vector_InsertBlock40_140C8F810(UtlVector<40>* __restrict self, s32 index, s32 n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

// @decomp va=0x140d37c60 symbol=EntityLinkVec_AddToTail_140D37C60 status=cleaned name=EntityLinkVec_AddToTail_140D37C60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntityLinkVec_AddToTail_140D37C60(LinkOwner* self, void* key, u8* ent)
{
    *reinterpret_cast<u32*>(ent + 0x230) |= 0x40u;
    s32 index = self->links.AddToTailNoInit();
    LinkPair* p = reinterpret_cast<LinkPair*>(self->links.m_Memory.m_pMemory) + index;
    p->entity = ent;
    p->key = key;
}

// @decomp va=0x140ca0580 symbol=DeleteMultiVec_140CA0580 status=cleaned name=DeleteMultiVec_140CA0580 subsys=server_and_world
extern "C" DECOMP_NOINLINE MultiVecObj* DeleteMultiVec_140CA0580(MultiVecObj* self)
{
    self->~MultiVecObj();
    DeleteMem_14117FCF0(self, 0x120);
    return self;
}
} // namespace ag_u10

// --- Merged from sv_world_ops_38.cpp ---
namespace ag_u11 {
// Server entity child query and tracked-entity destructor unlink twins.

namespace AgW2jSrvTwinsD
{

struct EntHandleEntry
{
    void* entity;
    u32 serial;
    byte reserved[36];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");
extern "C" EntHandleEntry g_Entities_14241F1A8[];

struct ChildEnt;
struct ChildHandle
{
    unsigned value;

    ChildEnt* Get() const
    {
        if (value == ~0u)
            return nullptr;
        EntHandleEntry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        ChildEnt* e = entry.serial == (value >> 16) ? static_cast<ChildEnt*>(entry.entity) : nullptr;
        _ReadWriteBarrier();
        return e;
    }
};

struct ChildEnt
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(ChildEnt*);
    }* methods;
    byte pad[0x314 - 8];
    ChildHandle child, sibling;
};

struct TrackedEnt
{
    void** vtbl;
};

extern "C" void* g_Vtbl_14154AB40[];
extern "C" TrackedEnt** g_Tracked_165D2CC10;
extern "C" int g_TrackedCount_165D2CC28;
extern "C" void BaseEntDtor_140CE49C0(TrackedEnt*);

struct Vec3 { float x, y, z; };
extern "C" void Warning_1408DDB70(const char*);
extern "C" Vec3* TransformPos_140C1C060(Vec3*, void*, Vec3*, void*);

} // namespace AgW2jSrvTwinsD

using namespace AgW2jSrvTwinsD;

// @decomp va=0x140d04300 symbol=HasPlayerChild_140D04300 status=cleaned name=HasPlayerChild_140D04300 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasPlayerChild_140D04300(ChildEnt* entity)
{
    if (entity->methods->IsPlayer(entity))
        return true;
    for (ChildEnt* child = entity->child.Get(); child; child = child->sibling.Get())
    {
        if (HasPlayerChild_140D04300(child))
            return true;
    }
    return false;
}

// @decomp va=0x140e0ddb0 symbol=UnlinkEntDtor_140E0DDB0 status=cleaned name=UnlinkEntDtor_140E0DDB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkEntDtor_140E0DDB0(TrackedEnt* self)
{
    self->vtbl = g_Vtbl_14154AB40;
    int index = -1;
    for (int i = 0; i < g_TrackedCount_165D2CC28; ++i)
    {
        if (g_Tracked_165D2CC10[i] == self)
        {
            index = i;
            break;
        }
    }
    if (index != -1 && g_TrackedCount_165D2CC28 > 0)
    {
        if (index != g_TrackedCount_165D2CC28 - 1)
            g_Tracked_165D2CC10[index] = g_Tracked_165D2CC10[g_TrackedCount_165D2CC28 - 1];
        --g_TrackedCount_165D2CC28;
    }
    BaseEntDtor_140CE49C0(self);
}

// @decomp va=0x140c1f8e0 symbol=ScriptMover_GetPos_140C1F8E0 status=cleaned name=ScriptMover_GetPos_140C1F8E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vec3* ScriptMover_GetPos_140C1F8E0(u8* self, Vec3* outPos)
{
    if (!self[0x15CC])
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
    u32 h = *reinterpret_cast<u32*>(self + 0x13C4);
    auto resolve = [](u32 handle) -> void* {
        if (handle != 0xFFFFFFFFu)
        {
            EntHandleEntry& e = g_Entities_14241F1A8[static_cast<u16>(handle)];
            if (e.serial == (handle >> 16))
                return e.entity;
        }
        return nullptr;
    };
    if (resolve(h))
    {
        TransformPos_140C1C060(outPos, resolve(h), reinterpret_cast<Vec3*>(self + 0x13C8), nullptr);
        return outPos;
    }
    *outPos = *reinterpret_cast<Vec3*>(self + 0x13C8);
    return outPos;
}
} // namespace ag_u11

// --- Merged from sv_world_ops_39.cpp ---
namespace ag_u12 {
// Server Squirrel handle predicate binding.

namespace AgW2KSrvSqB2Exact
{
using namespace ScriptBinding;

struct ServerEntSlot
{
    u8* entity;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(ServerEntSlot) == 0x30, "ServerEntSlot size");

extern "C" ServerEntSlot g_serverSlots_14241F1A8[];

struct EntHandle
{
    u32 v;

    FORCEINLINE u8* Get() const
    {
        if (v == 0xffffffffu)
            return nullptr;
        ServerEntSlot& slot = g_serverSlots_14241F1A8[u16(v)];
        if (slot.serial == (v >> 16))
            return slot.entity;
        return nullptr;
    }
};

// @decomp va=0x140d17540 size=143 status=cleaned symbol=SQ_HasEntHandle3C4_140D17540 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_HasEntHandle3C4_140D17540(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* ent = static_cast<u8*>(receiver);
    bool valid = reinterpret_cast<EntHandle*>(ent + 0x3c4)->Get() != nullptr;
    SQ_PushBool_141061CD0(vm, valid);
    return Finish(vm, 1);
}
} // namespace AgW2KSrvSqB2Exact
} // namespace ag_u12

// --- Merged from sv_world_ops_4.cpp ---
namespace ag_u13 {
// CleanupEntities: clears flagged entity slots, flushes deferred queues, and invokes critical-section cleanup callbacks.

namespace ClearListD67BC0
{
struct Entity
{
    byte pad00[0x230];
    u32 m_iEFlags; // +0x230
};

struct Slot
{
    Entity* m_pEntity; // +0x00
    byte pad08[0x18];
};

struct Manager
{
    byte pad00[0x10];
    Slot* m_pSlots;    // +0x10
    byte pad18[0x20];
    s32 m_nSlots;      // +0x38
};

struct QueueObj
{
    void** vtbl;
};

struct GlobalMgr
{
    void* p0; // +0x00
    void* p8; // +0x08
};

extern "C" GlobalMgr* g_pGlobalMgr_14172C018;
extern "C" void* g_CritSec_165789460;
extern "C" QueueObj** g_ppCleanup_165C55750;
extern "C" s32 g_nCleanupCount_165C55768;
extern "C" void (*__imp_EnterCriticalSection_1412969C0)(void*);
extern "C" void (*__imp_LeaveCriticalSection_1412969B0)(void*);
extern "C" void FlushQueues_140D7A070();
extern "C" void CleanupMgr_140F62C00();

using RunFn = void (*)(QueueObj*);
} // namespace ClearListD67BC0

// @decomp va=0x140d67bc0 symbol=CleanupEntities_140D67BC0 status=cleaned name=sub_140d67bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CleanupEntities_140D67BC0(ClearListD67BC0::Manager* self)
{
    using namespace ClearListD67BC0;
    for (s32 i = 0; i < self->m_nSlots; ++i)
    {
        Entity* ent = self->m_pSlots[i].m_pEntity;
        if (ent && (ent->m_iEFlags & 1))
            self->m_pSlots[i].m_pEntity = nullptr;
    }
    FlushQueues_140D7A070();
    if (g_pGlobalMgr_14172C018 && g_pGlobalMgr_14172C018->p0 && g_pGlobalMgr_14172C018->p8)
        CleanupMgr_140F62C00();

    __imp_EnterCriticalSection_1412969C0(&g_CritSec_165789460);
    for (s32 i = 0; i < g_nCleanupCount_165C55768; ++i)
    {
        QueueObj* obj = g_ppCleanup_165C55750[i];
        reinterpret_cast<RunFn>(obj->vtbl[0])(obj);
    }
    g_nCleanupCount_165C55768 = 0;
    __imp_LeaveCriticalSection_1412969B0(&g_CritSec_165789460);
}
} // namespace ag_u13

// --- Merged from sv_world_ops_40.cpp ---
namespace ag_u14 {
// Server-side Squirrel entity vector query bindings.

namespace AgW2KSrvSqVec
{
using namespace ScriptBinding;

struct Vec3 { float x, y, z; };
extern "C" Vec3 g_origin_167215060;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool CheckEntity_140BF45D0(u8* ent);
extern "C" const char g_szWarnA_14145A640[];
extern "C" const char g_szWarnB_14145A690[];
extern "C" const char g_szWarnC_14145A858[];
extern "C" const char g_szWarnD_14145A5F0[];

static FORCEINLINE void PushVec3(VM* vm, const Vec3& point)
{
    struct VectorValue { u32 tag; float x, y, z; };
    VectorValue value = { 0x40000, point.x, point.y, point.z };
    PushValue(vm, reinterpret_cast<const Value&>(value));
}

static FORCEINLINE Vec3 LookupVecA(u8* receiver)
{
    if (!CheckEntity_140BF45D0(receiver))
    {
        Warning_1408DDB70(g_szWarnA_14145A640);
        return g_origin_167215060;
    }
    if (!CheckEntity_140BF45D0(receiver) || receiver[0x6efc] != 0)
    {
        Warning_1408DDB70(g_szWarnB_14145A690);
        return g_origin_167215060;
    }
    return *reinterpret_cast<Vec3*>(receiver + 0x6f0c);
}

static FORCEINLINE Vec3 LookupVecB(u8* receiver)
{
    if (!CheckEntity_140BF45D0(receiver))
    {
        Warning_1408DDB70(g_szWarnC_14145A858);
        return g_origin_167215060;
    }
    if (!CheckEntity_140BF45D0(receiver) || receiver[0x6efc] == 0)
    {
        Warning_1408DDB70(g_szWarnD_14145A5F0);
        return g_origin_167215060;
    }
    return *reinterpret_cast<Vec3*>(receiver + 0x6f00);
}

// @decomp va=0x140e71ac0 size=289 status=cleaned symbol=SQ_GetEntVecA_140E71AC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEntVecA_140E71AC0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushVec3(vm, LookupVecA(static_cast<u8*>(receiver)));
    return Finish(vm, 1);
}

// @decomp va=0x140e721b0 size=289 status=cleaned symbol=SQ_GetEntVecB_140E721B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetEntVecB_140E721B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushVec3(vm, LookupVecB(static_cast<u8*>(receiver)));
    return Finish(vm, 1);
}
} // namespace AgW2KSrvSqVec
} // namespace ag_u14

// --- Merged from sv_world_ops_41.cpp ---
namespace ag_u15 {
// Server-side entity release, teleport target assignment, and entity constructor.

namespace AgW2KSrvTwins
{
// -----------------------------------------------------------------------------
// ReleaseEntity_140E07E30 (0x140e07e30)
// -----------------------------------------------------------------------------
struct EntVec
{
    u8** entries;
    u8 pad[0x10];
    s32 count;

    FORCEINLINE s32 Find(u8* ent) const
    {
        for (s32 i = 0; i < count; ++i)
        {
            if (entries[i] == ent)
                return i;
        }
        return -1;
    }
};

extern "C" EntVec g_Entities_1427B6ED8;
extern "C" void* g_vtbl_1415653C8;
extern "C" void Move_14119E100(void* dst, const void* src, size_t bytes);
extern "C" void DestroySub_140D0D0C0(void* p);
extern "C" void BaseDtor_140CE49C0(void* p);

// @decomp va=0x140e07e30 size=168 status=cleaned symbol=ReleaseEntity_140E07E30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseEntity_140E07E30(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_vtbl_1415653C8;
    EntVec& entities = g_Entities_1427B6ED8;
    s32 index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(u8*));
        --entities.count;
    }
    *reinterpret_cast<s32*>(self + 0xb4c) = -1;
    DestroySub_140D0D0C0(self + 0xb10);
    BaseDtor_140CE49C0(self);
}

// -----------------------------------------------------------------------------
// SetTeleportTarget_140D69820 (0x140d69820)
// -----------------------------------------------------------------------------
extern "C" const char* GetString_140C947A0(const void* param);
extern "C" const char* InternString_14047BDA0(void* pool, const char* str);
extern "C" u8 g_StringPool_1657893A8[];

struct TargetEnt
{
    u8 pad[0xb30];
    const char* target;
};

// @decomp va=0x140d69820 size=68 status=cleaned symbol=SetTeleportTarget_140D69820 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeleportTarget_140D69820(TargetEnt* self, const u8* input)
{
    const char* name = GetString_140C947A0(input + 0x10);
    if (name && *name)
    {
        const char* interned = InternString_14047BDA0(g_StringPool_1657893A8, name);
        self->target = (interned && *interned) ? interned : nullptr;
    }
    else
    {
        self->target = nullptr;
    }
}

// -----------------------------------------------------------------------------
// ServerEnt_Ctor_140D8F1B0 (0x140d8f1b0)
// -----------------------------------------------------------------------------
struct OutputField
{
    void* vtbl;
    volatile s32 m_nVal;
    u8 pad[0x0c];
    volatile s32 m_nHandle;
    volatile s32 m_nType;
};

struct EntCtorObj
{
    void* vtbl;
    u8 pad08[0x634];
    u8 m_b63C;
    u8 pad63D[0x4d3];
    void* m_subVtbl;
    u8 padB18[0x30];
    float m_flB48;
};

extern "C" void* BaseCtor_140D03E00(EntCtorObj* self);
extern "C" void* g_vtbl_14154F508;
extern "C" void* g_vtbl_1414DA970;

// @decomp va=0x140d8f1b0 size=88 status=cleaned symbol=ServerEnt_Ctor_140D8F1B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE EntCtorObj* ServerEnt_Ctor_140D8F1B0(EntCtorObj* self)
{
    BaseCtor_140D03E00(self);
    self->vtbl = &g_vtbl_14154F508;
    OutputField* out = reinterpret_cast<OutputField*>(&self->m_subVtbl);
    out->m_nVal = 0;
    out->m_nHandle = -1;
    out->m_nType = 0;
    out->vtbl = &g_vtbl_1414DA970;
    self->m_b63C = 1;
    self->m_flB48 = -1.0f;
    return self;
}
} // namespace AgW2KSrvTwins
} // namespace ag_u15

// --- Merged from sv_world_ops_42.cpp ---
namespace ag_u16 {
// Source Engine: Server grapple attached animation helper.

namespace
{
struct GrapplePlayer_f9c
{
    struct Vtbl
    {
        void* pad[93];
        bool (*IsPlayer)(GrapplePlayer_f9c*);
    }* methods;
    byte pad[0x58 - 8];
    short edictIndex;
    byte pad1[0x633c - 0x5a];
    unsigned hProxy;
    byte pad2[0x6780 - 0x6340];
    bool grappleAttached;
    byte pad3[0x67b8 - 0x6781];
    bool grappleActive;
    byte pad4[0x6914 - 0x67b9];
    int currentAnim;
    bool animPlaying;
};

struct GrappleProxy_f9c
{
    byte pad[0x68];
    const char* modelName;
};

struct GrappleEntInfo_f9c
{
    GrappleProxy_f9c* entity;
    unsigned serial;
    byte pad[36];
};

struct GrappleGlobals_f9c
{
    byte pad[0x78];
    short* edictFlags;
};

extern "C" GrappleEntInfo_f9c g_ServerEntList_14241F1A8[];
extern "C" GrappleGlobals_f9c* g_Globals_14D4EC368;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int LookupSequence_140B48740(GrappleProxy_f9c*, const char*);
extern "C" void PlayGrappleSeq_140F9C840(GrapplePlayer_f9c*, int, int);
} // namespace

// @decomp va=0x140f9cb50 symbol=PlayGrappleAttachedAnimation_140F9CB50 status=cleaned name=sub_140f9cb50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayGrappleAttachedAnimation_140F9CB50(GrapplePlayer_f9c* player, const char* name)
{
    if (!player || !player->methods->IsPlayer(player))
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Given entity is not a player\n");
    if (!name || !*name)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): No animation given\n");
    u32 h = player->hProxy;
    GrappleProxy_f9c* proxy = (h != ~0u && g_ServerEntList_14241F1A8[u16(h)].serial == (h >> 16))
        ? g_ServerEntList_14241F1A8[u16(h)].entity
        : nullptr;
    if (!proxy)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): No predicted first person proxy on player\n");
    int sequence = LookupSequence_140B48740(proxy, name);
    if (sequence <= -1)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Animation sequence '%s' not found on model '%s'\n", name, proxy->modelName);
    if (player->currentAnim && player->currentAnim != 5)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player is already playing an animation\n");
    if (!player->grappleActive)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player's grapple is not active\n");
    if (!player->grappleAttached)
        return Warning_1408DDB70("PlayGrappleAttachedAnimation(): Player's grapple is not attached\n");
    PlayGrappleSeq_140F9C840(player, sequence, -1);
    if (player->edictIndex != -1)
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + 32 + player->edictIndex, 0x200);
    player->animPlaying = true;
}
} // namespace ag_u16

// --- Merged from sv_world_ops_43.cpp ---
namespace ag_u17 {
// Source Engine: Server weapon entity-list lookup helper.

struct EntInfoSrv_w6csl { void* ent; s32 serial; u8 pad[0x24]; };
struct EntV_w6csl { void (**vtable)(); };
struct ListSrv_w6csl { u8 pad[0x1348]; s32 count; u32 handles[1]; };

extern "C" {
    extern EntInfoSrv_w6csl g_SrvEntList_241f1a8[];
}

// @decomp va=0x140fbbcb0 symbol=SrvList_FindEnt_fbbcb0 status=cleaned name=sub_140fbbcb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SrvList_FindEnt_fbbcb0(ListSrv_w6csl* self, EntV_w6csl* ent)
{
    typedef EntV_w6csl* (*Fn)(EntV_w6csl*);
    EntV_w6csl* root = reinterpret_cast<Fn>(ent->vtable[0x480 / 8])(ent);
    if (root)
        ent = root;
    for (s32 i = 0; i < self->count; ++i)
    {
        u32 h = self->handles[i];
        EntV_w6csl* cur = (h != ~0u && g_SrvEntList_241f1a8[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
            ? static_cast<EntV_w6csl*>(g_SrvEntList_241f1a8[static_cast<u16>(h)].ent)
            : nullptr;
        if (cur == ent)
            return i;
    }
    return -1;
}
} // namespace ag_u17

// --- Merged from sv_world_ops_5.cpp ---
namespace ag_u18 {
// UpdateEnemyWithinRadiusEnumerator::EnumElement: filters enemy candidates by team/mask/distance and reports hits.

namespace EnemyRadiusEnum
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x58c];
    u32 m_iTeamNum; // +0x594
    byte pad598[0x550];
    u64 m_iMaskAE8; // +0xae8
};

struct Enumerator
{
    byte pad00[0x08];
    BaseEntity* m_pOwner;   // +0x08
    float m_flRadiusSq;     // +0x10
    u32 m_iTeam;            // +0x14
    const Vector* m_pOrigin; // +0x18
};

extern "C" bool IsEnemyTeam_140BB6920(u32 teamA, u32 teamB);
extern "C" const Vector* GetCenter_140B38600(BaseEntity* ent);
extern "C" void ReportEnemy_140E94180(BaseEntity* owner, BaseEntity* enemy, const Vector* pos, u32 flags, void* unused);

using Bool1Fn = bool (*)(BaseEntity*, bool);
using Bool0Fn = bool (*)(BaseEntity*);
} // namespace EnemyRadiusEnum

// @decomp va=0x140cb5b10 symbol=UpdateEnemyWithinRadiusEnumerator_EnumElement_140CB5B10 status=cleaned name=UpdateEnemyWithinRadiusEnumerator::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateEnemyWithinRadiusEnumerator_EnumElement_140CB5B10(EnemyRadiusEnum::Enumerator* self, EnemyRadiusEnum::BaseEntity* ent)
{
    using namespace EnemyRadiusEnum;
    if (!IsEnemyTeam_140BB6920(self->m_iTeam, ent->m_iTeamNum))
        return true;

    if (reinterpret_cast<Bool1Fn>(ent->vtbl[0x6d0 / 8])(ent, true))
        return true;

    if (reinterpret_cast<Bool0Fn>(ent->vtbl[0x6e8 / 8])(ent))
        return true;

    if (!(ent->m_iMaskAE8 & self->m_pOwner->m_iMaskAE8))
        return true;

    const Vector* pos = GetCenter_140B38600(ent);
    const Vector* org = self->m_pOrigin;
    float dx = pos->x - org->x;
    float dy = pos->y - org->y;
    float dz = pos->z - org->z;
    if (dy * dy + dx * dx + dz * dz <= self->m_flRadiusSq)
        ReportEnemy_140E94180(self->m_pOwner, ent, pos, 7, nullptr);
    return true;
}
} // namespace ag_u18

// --- Merged from sv_world_ops_6.cpp ---
namespace ag_u19 {
// EntityShouldCollideMask: evaluates entity solid/model-type/effect flags against a trace contents mask.

namespace EntC41160
{
struct ModelInfo
{
    void** vtbl;
};

struct BaseEntity
{
    byte pad00[0xd8];
    u32 m_fFlags;       // +0xd8
    byte padDC[0x02];
    s16 m_nModelIndex;  // +0xde
    byte padE0[0x150];
    u32 m_iEFlags;      // +0x230
    byte pad234[0xd4];
    u8 m_MoveType;      // +0x308
    byte pad309[0x4b];
    u8 m_nSolid;        // +0x354
};

extern "C" ModelInfo* g_pModelInfo_14D4EC360;

using GetModelFn = void* (*)(ModelInfo*, s32);
using GetModelTypeFn = s32 (*)(ModelInfo*, void*);
using IsBrushFn = bool (*)(ModelInfo*, void*);
} // namespace EntC41160

// @decomp va=0x140c41160 symbol=EntityShouldCollideMask_140C41160 status=cleaned name=sub_140c41160 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool EntityShouldCollideMask_140C41160(EntC41160::BaseEntity* ent, u32 mask)
{
    using namespace EntC41160;
    if (!ent)
        return true;
    if (u8(ent->m_fFlags >> 18) & 1)
        return false;
    u8 solid = ent->m_nSolid;
    if (solid == 5)
        return true;

    s32 modelIdx = ent->m_nModelIndex;
    void* model = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
        g_pModelInfo_14D4EC360, modelIdx);
    s32 modelType = reinterpret_cast<GetModelTypeFn>(g_pModelInfo_14D4EC360->vtbl[0x60 / 8])(
        g_pModelInfo_14D4EC360, model);
    if (modelType == 1 || solid == 1 || solid == 6 || (u8(ent->m_iEFlags >> 8) & 1) || (mask & 0x02000000u))
    {
        if ((mask & 0x60080802u) ||
            reinterpret_cast<IsBrushFn>(g_pModelInfo_14D4EC360->vtbl[0x78 / 8])(g_pModelInfo_14D4EC360, model))
        {
            if ((mask & 0x4000u) || ent->m_MoveType != 8)
                return true;
        }
    }
    return false;
}
} // namespace ag_u19
