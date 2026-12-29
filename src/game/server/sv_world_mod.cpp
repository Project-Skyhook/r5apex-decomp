// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

// --- Merged from sc1_collect_entities.cpp ---
namespace src_m0 {
namespace ScriptEntCollect2
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_list_1427D1440;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = [&]() -> Value* { u64 _ea; _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &_ea); return _ea ? GetInstance_140B5EB70(reinterpret_cast<u8*>(_ea)) : nullptr; }();
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
} // namespace ScriptEntCollect2

using namespace ScriptEntCollect2;

// @decomp va=0x140c802c0 symbol=SQ_CollectEntities_140C802C0 status=cleaned name=sub_140c802c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectEntities_140C802C0(VM* vm)
{
    NewArray_141062040(vm, 0);
    u8** items = g_list_1427D1440.count != 0 ? g_list_1427D1440.items : nullptr;
    for (int i = 0; i < g_list_1427D1440.count; ++i)
    {
        u8* entity = items[i];
        if (entity[0x499] == 0)
        {
            if (entity)
                Append(vm, entity);
        }
    }
    return Finish(vm, 1);
}
} // namespace src_m0

// --- Merged from sc1_handle_vec_add.cpp ---
namespace src_m1 {
namespace ServerHandleVecAdd
{
struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <typename T>
struct CUtlMemory
{
    T* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVector
{
    CUtlMemory<T> m_Memory;
    s32 m_Size;

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow(need);
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

struct EntHandleHolder { u8 pad00[8]; s32 m_hEnt; };

extern "C" CUtlVector<s32> g_ServerHandleVec_165C55A70;
} // namespace ServerHandleVecAdd

using namespace ServerHandleVecAdd;

// @decomp va=0x140d69ab0 symbol=ServerHandleVec_AddToTail_140D69AB0 status=cleaned name=CMessageEntity::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerHandleVec_AddToTail_140D69AB0(EntHandleHolder* ent)
{
    s32 h = ent ? ent->m_hEnt : -1;
    g_ServerHandleVec_165C55A70.AddToTail(h);
}
} // namespace src_m1

// --- Merged from sc1_player_settings.cpp ---
namespace src_m2 {
// Server Squirrel bindings for reading player setting float and int values.
namespace PlayerSettingsQuery
{
using namespace ScriptBinding;

struct PlayerObj
{
    u8 pad00[0x5f08];
    void* m_pSettings;
    void** m_ppHandle;
};

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, PlayerObj**);
extern "C" float GetPlayerSettingFloat_1408EB730(void*, void*, const char*);
extern "C" int GetPlayerSettingInt_1408EB6A0(void*, void*, const char*);
} // namespace PlayerSettingsQuery

using namespace PlayerSettingsQuery;

// @decomp va=0x140e75310 symbol=SQ_GetPlayerSettingFloat_140E75310 status=cleaned name=sub_140e75310 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetPlayerSettingFloat_140E75310(VM* vm)
{
    PlayerObj* ent;
    if (!SQ_GetNetEntity_1410586E0(vm, &ent))
        return -1;
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    Value out;
    std::memset(&out.object, 0, sizeof(out.object));
    out.tag = 0x5000004;
    out.number = GetPlayerSettingFloat_1408EB730(ent->m_pSettings, *ent->m_ppHandle, name);
    return Push(vm, out);
}

// @decomp va=0x140e753e0 symbol=SQ_GetPlayerSettingInt_140E753E0 status=cleaned name=sub_140e753e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetPlayerSettingInt_140E753E0(VM* vm)
{
    PlayerObj* ent;
    if (!SQ_GetNetEntity_1410586E0(vm, &ent))
        return -1;
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    Value out;
    std::memset(&out.object, 0, sizeof(out.object));
    out.tag = 0x5000002;
    out.integer = GetPlayerSettingInt_1408EB6A0(ent->m_pSettings, *ent->m_ppHandle, name);
    return Push(vm, out);
}
} // namespace src_m2

// --- Merged from sc1_searchpath_register.cpp ---
namespace src_m3 {
namespace SearchPathAdd
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(need);
        m_Size += num;
    }
};

extern "C" TailVector<8> g_SearchPaths_165C561A8;
} // namespace SearchPathAdd

using namespace SearchPathAdd;

// @decomp va=0x140d75750 symbol=CSearchPath_Register_140D75750 status=cleaned name=CSearchPath::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSearchPath_Register_140D75750(u8* self)
{
    int index = g_SearchPaths_165C561A8.m_Size;
    g_SearchPaths_165C561A8.AddMultipleToTail(1);
    reinterpret_cast<void**>(g_SearchPaths_165C561A8.m_Memory.m_pMemory)[index] = self;
    *reinterpret_cast<s32*>(self + 0xb1c) = index;
    *reinterpret_cast<s32*>(self + 0xb18) = 0;
}
} // namespace src_m3

// --- Merged from sc2_sv_is_touching.cpp ---
namespace src_m4 {
// Server script helper checking whether an entity is touching another entity.

namespace ServerIsTouching
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" bool GetReceiver_1410586E0(VM*, u8**);
extern "C" int Touching_140C7C040(u8*, const u32*);
}
using namespace ServerIsTouching;

// @decomp va=0x140e66b00 symbol=SQ_IsTouching_140E66B00 status=cleaned name=sub_140e66b00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsTouching_140E66B00(VM* vm)
{
    u8* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    bool touching;
    if (!entity)
    {
        ReportError_1408DDB70("IsTouching: invalid entity");
        touching = false;
    }
    else
    {
        const u32 handle = *reinterpret_cast<const volatile u32*>(static_cast<u8*>(entity) + 8);
        const u32 copy = handle;
        touching = Touching_140C7C040(receiver + 0xc88, &copy) != -1;
    }
    PushBool_141061CD0(vm, touching);
    return Finish(vm, 1);
}
} // namespace src_m4

// --- Merged from sc2_sv_linked_cond.cpp ---
namespace src_m5 {
// Server script binding: checks whether a linked entity satisfies a predicate.

namespace ServerLinkedPredicate
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};
struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};
struct EntityEntry
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};
extern "C" EntityEntry g_entities_14241F1A8[65536];
extern "C" bool GetEntity_1410586E0(VM* vm, u8** entity);
extern "C" void* Query_140FD89F0(void* entity);
extern "C" void PushBool_141061CD0(VM* vm, int value);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);
}
using namespace ServerLinkedPredicate;

// @decomp va=0x140e711b0 symbol=SQ_HasLinkedCondition_140E711B0 status=cleaned name=sub_140e711b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HasLinkedCondition_140E711B0(VM* vm)
{
    u8* owner;
    if (!GetEntity_1410586E0(vm, &owner))
        return -1;
    const u32 handle = *reinterpret_cast<const u32*>(owner + 0x67d4);
    bool result;
    if (handle != 0xffffffffu && g_entities_14241F1A8[static_cast<u16>(handle)].serial == (handle >> 16) && g_entities_14241F1A8[static_cast<u16>(handle)].entity)
        result = Query_140FD89F0(g_entities_14241F1A8[static_cast<u16>(handle)].entity) != nullptr;
    else
        result = false;
    PushBool_141061CD0(vm, result);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    PopPendingError_141055B50(shared->errorHandler, vm);
    return -1;
}
} // namespace src_m5

// --- Merged from sc3_sync_edict_value.cpp ---
namespace src_m6 {
// Server script binding: syncs replicated entity int from edict query.

namespace Sc3SyncEdict
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};

struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;
extern "C" bool GetEntity_1410586E0(VM* vm, u8** entity);
extern "C" int QueryValue_140C61570(int edictMinus1);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}
}
using namespace Sc3SyncEdict;

// @decomp va=0x140e6ec10 symbol=SQ_SyncEdictValue_140E6EC10 status=cleaned name=sub_140e6ec10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SyncEdictValue_140E6EC10(VM* vm)
{
    u8* receiver;
    if (!GetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    int val = QueryValue_140C61570(*reinterpret_cast<short*>(entity + 0x58) - 1);
    int* field = reinterpret_cast<int*>(entity + 0x6350);
    if (*field != val)
    {
        NetworkStateChanged(reinterpret_cast<u8*>(field) - 0x6350);
        *field = val;
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    PopPendingError_141055B50(shared->errorHandler, vm);
    return -1;
}
} // namespace src_m6

// --- Merged from sc5_weapon_object_caps.cpp ---
namespace src_m7 {
// Server weapon entity ObjectCaps override and parent capability inheritance.

namespace ServerWeaponObjectCaps
{
struct Entity
{
    void** methods;
    u8 pad[0xde - 8];
    s16 model;
    u8 pad2[0x310 - 0xe0];
    u32 parent;
    u8 pad3[0x5b4 - 0x314];
    u32 flags;
    u8 gap[0x624 - 0x5b8];
    int toggle;
    u8 gap2[0x11f0 - 0x628];
    u32 owner;
};
struct Models { void** methods; };
struct Entry { Entity* entity; u32 serial; u8 pad[36]; };
extern "C" Models* models_14D4EC360;
extern "C" Entry entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = entries_14241F1A8[(u16)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

static FORCEINLINE u32 ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(Models*, int);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = u32 (*)(Entity*);

    int modelIndex = self->model;
    u32 caps = 0;
    if (self->toggle)
        caps |= 1;
    void* model = reinterpret_cast<GetModel>(models_14D4EC360->methods[1])(models_14D4EC360, modelIndex);
    bool brush = model && reinterpret_cast<ModelType>(models_14D4EC360->methods[12])(models_14D4EC360, model) == 1;
    if (!brush)
        caps |= 0x80;

    Entity* parent = Resolve(self->parent);
    if (parent && !reinterpret_cast<Check>(self->methods[93])(self))
    {
        u32 inherited = reinterpret_cast<GetCaps>(parent->methods[32])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[93])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}
using namespace ServerWeaponObjectCaps;

// @decomp va=0x140ffeda0 symbol=CWeaponX_ObjectCaps_140FFEDA0 status=cleaned name=CWeaponX::vfunc_32 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CWeaponX_ObjectCaps_140FFEDA0(Entity* self)
{
    u32 caps = ObjectCaps(self);
    if (!Resolve(self->owner) && !(static_cast<u8>(self->flags >> 1) & 1))
        caps |= 1;
    return caps | 0x20u;
}
} // namespace src_m7

// --- Merged from sr10_can_target_npc.cpp ---
namespace src_m8 {
extern "C" bool sub_140BB6A40(s32 teamB, s32 teamA);
extern "C" u8 g_Global_165E4B850[];

// @decomp va=0x140fa4a20 symbol=Sub_140FA4A20 status=cleaned name=sub_140fa4a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Sub_140FA4A20(u8* self, u8* other)
{
    if (!other)
        return false;
    if (!self)
        return false;
    if (other[0x499])
        return false;
    if ((*reinterpret_cast<u64*>(self + 0xAE8) & *reinterpret_cast<u64*>(other + 0xAE8)) == 0)
        return false;
    s32 teamA = *reinterpret_cast<s32*>(self + 0x594);
    if (teamA < 2)
        return false;
    s32 teamB = *reinterpret_cast<s32*>(other + 0x594);
    if (teamB < 2)
        return false;
    if (sub_140BB6A40(teamB, teamA))
        return false;

    typedef bool(__fastcall* IsNPCFn)(u8*);
    void** vtbl = *reinterpret_cast<void***>(other);
    if (reinterpret_cast<IsNPCFn>(vtbl[0x230 / sizeof(void*)])(other))
    {
        u8* npc = reinterpret_cast<IsNPCFn>((*reinterpret_cast<void***>(other))[0x230 / sizeof(void*)])(other) ? other : nullptr;
        s64 typeIdx = *reinterpret_cast<s32*>(npc + 0x5B40);
        u8* base = *reinterpret_cast<u8**>(g_Global_165E4B850);
        if (!base[typeIdx * 0x1E10 + 0x18E2])
            return false;
    }
    return true;
}
} // namespace src_m8

// --- Merged from sr10_deathbox_set_owner_name.cpp ---
namespace src_m9 {
extern "C" void sub_1401F9C10(char* dst, const char* src, u64 size);
extern "C" u8 g_Global_14D4EC368[];

// @decomp va=0x140dfb870 symbol=CDeathBoxProp_SetCustomOwnerName_140DFB870 status=cleaned name=CDeathBoxProp::SetCustomOwnerName subsys=server_and_world
extern "C" DECOMP_NOINLINE void CDeathBoxProp_SetCustomOwnerName_140DFB870(u8* self, const char* name)
{
    s16 netIndex = *reinterpret_cast<s16*>(self + 0x58);
    char* customOwnerName = reinterpret_cast<char*>(self + 0x1330);
    if (netIndex != -1)
    {
        u8* globals = *reinterpret_cast<u8**>(g_Global_14D4EC368);
        volatile short* flags = reinterpret_cast<volatile short*>(*reinterpret_cast<u8**>(globals + 0x78) + 2LL * netIndex + 0x40);
        _InterlockedOr16(flags, 0x200);
    }
    sub_1401F9C10(customOwnerName, name, 64);
}
} // namespace src_m9

// --- Merged from sr11_server_batch1.cpp ---
namespace src_m10 {
// Server world, animation, and team helper functions.

extern "C" u8* g_Global_14D4EC360;
extern "C" u64 g_Global_142364EA0[];
extern "C" u8* g_Global_142319848;
extern "C" f32 g_Global_16A321F78[];

extern "C" void CBaseAnimating_LockStudioHdr(void* self);
extern "C" s32 sub_140B41320(void* hdr, const char* name);
extern "C" s32 SQVM_ScriptError(const char* fmt, ...);
extern "C" s32 sub_140BFB9C0(void* self, s32 layer, s32 act, f32 blendIn, f32 blendOut, f32 speed, bool loop);
extern "C" bool sub_140BB6920(u32 a, u32 b);
extern "C" bool sub_140C966A0(void* out, void* a1, s32 id);

static FORCEINLINE bool IsTeamBitSet(u64* bits, u32 team)
{
    if (team > 0x7Fu)
        return false;
    return (bits[team >> 6] >> (team & 0x3F)) & 1;
}

// @decomp va=0x140c967f0 symbol=Func_140C967F0 status=cleaned name=sub_140c967f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140C967F0(u8* a1, s32 a2)
{
    a1[112] = 0;
    s32 v2 = 383;
    s32 v4 = 387;
    switch (a2)
    {
    case 10:
        v2 = 401;
        v4 = 405;
        break;
    case 11:
        v2 = 392;
        v4 = 396;
        break;
    case 20:
        break;
    default:
        return;
    }
    if (sub_140C966A0(a1 + 116, a1, v4) && sub_140C966A0(a1 + 136, a1, v2))
        a1[112] = 1;
}

// @decomp va=0x140dd83b0 symbol=CPlayer_Anim_PlayGesture status=cleaned name=CPlayer::Anim_PlayGesture subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPlayer_Anim_PlayGesture(u8* self, const char* activityName, f32 a3, f32 a4, f32 a5)
{
    if (!*reinterpret_cast<void**>(self + 0xFD8))
    {
        s32 idx = *reinterpret_cast<s16*>(self + 0xDE);
        u8* p = g_Global_14D4EC360;
        void* mdl = (*reinterpret_cast<void* (**)(void*, s32)>(*reinterpret_cast<u8**>(p) + 8))(p, idx);
        if (mdl)
            CBaseAnimating_LockStudioHdr(self);
    }
    void** studioHdr = *reinterpret_cast<void***>(self + 0xFD8);
    s32 activity;
    if (studioHdr && studioHdr[1])
    {
        activity = sub_140B41320(studioHdr, activityName);
        if (activity == -1)
            return SQVM_ScriptError("Invalid activity: %s", activityName);
    }
    else
    {
        activity = 0;
    }
    return sub_140BFB9C0(self, 8, activity, a3, a4, a5, true);
}

// @decomp va=0x140bb6a40 symbol=IsFriendlyTeam_Impl status=cleaned name=IsFriendlyTeam_Impl subsys=particles
extern "C" DECOMP_NOINLINE bool IsFriendlyTeam_Impl(u32 teamA, u32 teamB)
{
    if (!sub_140BB6920(teamA, teamB))
    {
        if (IsTeamBitSet(&g_Global_142364EA0[4101], teamA) && IsTeamBitSet(&g_Global_142364EA0[4101], teamB))
            return true;
        if (teamA == teamB)
            return teamA != 0 || *reinterpret_cast<s32*>(g_Global_142319848 + 108) != 0;
        if (teamA > 1 && teamB > 1)
            return true;
    }
    return false;
}

// @decomp va=0x140d02800 symbol=Func_140D02800 status=cleaned name=sub_140d02800 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32* Func_140D02800(u8* a1)
{
    u8* v1 = *reinterpret_cast<u8**>(a1 + 952);
    if (v1)
    {
        Vector vec;
        (*reinterpret_cast<void (**)(void*, s32, Vector*)>(*reinterpret_cast<u8**>(v1) + 328))(v1, 0, &vec);
        g_Global_16A321F78[2] = vec.x;
        g_Global_16A321F78[0] = vec.y;
        g_Global_16A321F78[1] = vec.z;
        return g_Global_16A321F78;
    }
    else
    {
        Vector vec = *reinterpret_cast<Vector*>(a1 + 1000);
        g_Global_16A321F78[1] = vec.y;
        g_Global_16A321F78[2] = vec.z;
        g_Global_16A321F78[0] = vec.x;
        return g_Global_16A321F78;
    }
}
} // namespace src_m10

// --- Merged from sr1_trigger_slip_activate.cpp ---
namespace src_m11 {
// CTriggerSlip::Activate implementation.

extern "C" u8* sub_140B62720(u32 linkHandle);
extern "C" void sub_140B72A90(void* colProp, u32 solidFlags);
extern "C" void sub_140CFA810(void* self);
extern "C" void sub_140D00790(void* ent);
extern "C" void sub_140D649B0(void* self);
extern "C" void sub_140E271F0(void* self);

extern "C" u8 g_Global_14D4EBF4D[];
extern "C" u8 g_Global_14D4EC368[];
extern "C" u8 g_Global_163FEA524[];

struct CDirtyTable_TS
{
    u8 _pad0[0x40];
    s16 flags[1];
};

struct CGlobalVars_TS
{
    u8 _pad0[0x78];
    CDirtyTable_TS* m_pDirty;
};

struct CCollisionProperty_TS
{
    u8 _pad0[0x28];
    u32 m_usSolidFlags; // 0x28 (40)
};

struct CTriggerSlip_Act
{
    u8 _pad0[0x58];
    s16 m_nEdictIndex;         // 0x58
    u8 _pad5A[0x6E];
    u32 m_fEffects;            // 0xC8
    u8 _padCC[0x164];
    u32 m_iEFlags;             // 0x230
    u8 _pad234[0xF4];
    CCollisionProperty_TS m_Collision; // 0x328 (808)
    u8 _pad354[0xFC];
    Vector m_vecAbsOrigin;     // 0x450
    u8 _pad45C[0x158];
    u32 m_spawnflags;          // 0x5B4
    u8 _pad5B8[0x508];
    u32 m_firstChildEntityLink;// 0xAC0
    u8 _padAC4[0x1E4];
    u8 m_bClientSidePredicted; // 0xCA8
    u8 _padCA9[0x37];
    Vector m_vecSlipDir;       // 0xCE0
};

static FORCEINLINE void MarkDirty_TS(CTriggerSlip_Act* self)
{
    s16 edictIdx = self->m_nEdictIndex;
    if (edictIdx != -1)
    {
        CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
        _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
    }
}

// @decomp va=0x140e313b0 symbol=CTriggerSlip_Activate status=cleaned name=CTriggerSlip::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerSlip_Activate(CTriggerSlip_Act* self)
{
    sub_140CFA810(self);
    sub_140E271F0(self);

    if (self->m_bClientSidePredicted != 1)
    {
        MarkDirty_TS(self);
        self->m_bClientSidePredicted = 1;
    }

    if (self->m_fEffects & 0x20)
    {
        u32 nextEffects = self->m_fEffects & ~0x20u;
        if (self->m_fEffects != nextEffects)
        {
            MarkDirty_TS(self);
            self->m_fEffects = nextEffects;
        }
    }

    CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
    _InterlockedAnd16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[self->m_nEdictIndex]), static_cast<short>(0xFFBF));

    sub_140D649B0(self);
    CCollisionProperty_TS* col = &self->m_Collision;
    sub_140B72A90(col, col->m_usSolidFlags | 0x80000u);

    if (*g_Global_14D4EBF4D && self->m_spawnflags != 4097)
    {
        MarkDirty_TS(self);
        self->m_spawnflags = 4097;
    }

    u32 childLink = self->m_firstChildEntityLink;
    if (childLink != 0x3FFFu)
    {
        u8* target = sub_140B62720(childLink);
        if (target)
        {
            if (static_cast<u8>(self->m_iEFlags >> 11) & 1)
                sub_140D00790(self);
            if (static_cast<u8>(*reinterpret_cast<const u32*>(target + 560) >> 11) & 1)
                sub_140D00790(target);

            float dx = *reinterpret_cast<const float*>(target + 1104) - self->m_vecAbsOrigin.x;
            float dy = *reinterpret_cast<const float*>(target + 1108) - self->m_vecAbsOrigin.y;
            float dz = *reinterpret_cast<const float*>(target + 1112) - self->m_vecAbsOrigin.z;
            float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((dx * dx) + (dy * dy) + (dz * dz))))), _mm_set1_ps(*reinterpret_cast<const float*>(g_Global_163FEA524))));
            s16 edictIdx = self->m_nEdictIndex;
            dx *= inv;
            dy *= inv;
            dz *= inv;

            if (edictIdx != -1)
            {
                CGlobalVars_TS* gpGlobals = *reinterpret_cast<CGlobalVars_TS**>(g_Global_14D4EC368);
                _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
            }
            self->m_vecSlipDir.x = dx;
            self->m_vecSlipDir.y = dy;
            self->m_vecSlipDir.z = dz;
        }
    }
}
} // namespace src_m11

// --- Merged from sr3_player_skydive_stop_following.cpp ---
namespace src_m12 {
struct CEntInfo
{
    class CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0C[0x24];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

struct CHandle
{
    u32 m_Index;

    FORCEINLINE CBaseEntity* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        const CEntInfo& info = g_EntInfoList_14241F1A8[m_Index & 0xFFFFu];
        if (info.m_SerialNumber != (m_Index >> 16))
            return nullptr;
        return info.m_pEntity;
    }
};

class CBaseEntity
{
public:
    u8 pad_00[0x58];
    s16 m_nEdictIndex;            // 0x58
    u8 pad_5A[0x1D6];
    u32 m_iEFlags;                // 0x230
    u8 pad_234[0xC4];
    s32 m_field_2F8;              // 0x2F8
    s32 m_field_2FC;              // 0x2FC
    u8 pad_300[0x10];
    CHandle m_hMoveParent;        // 0x310
    u8 pad_314[0x13C];
    Vector m_vecAbsOrigin;        // 0x450

    FORCEINLINE bool IsPlayer()
    {
        using Fn = bool (*)(CBaseEntity*);
        return (*reinterpret_cast<Fn**>(this))[744 / 8](this);
    }

    FORCEINLINE void MarkNetworkDirty()
    {
        s16* pIdx = &m_nEdictIndex;
        if (*pIdx != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[*pIdx], 0x200);
    }

    template <typename T>
    FORCEINLINE void SetNetworked(T& field, T value)
    {
        T* pField = &field;
        MarkNetworkDirty();
        *pField = value;
    }
};

class CPlayer : public CBaseEntity
{
public:
    u8 pad_45C[0x7B60 - 0x45C];
    s32 m_freefallState;                // 0x7B60
    u8 pad_7B64[0x14];
    float m_skydiveDiveAngle;           // 0x7B78
    u8 pad_7B7C[0x04];
    float m_skydiveSpeed;               // 0x7B80
    float m_skydiveStrafeAngle;         // 0x7B84
    u8 pad_7B88[0x10];
    float m_skydivePlayerPitch;         // 0x7B98
    float m_skydivePlayerYaw;           // 0x7B9C
    bool m_skydiveFollowing;            // 0x7BA0
    u8 pad_7BA1[0x03];
    float m_skydiveUnfollowVelocity[3]; // 0x7BA4
};

extern "C" void AngleVectors_14042C150(const QAngle* angles, Vector* forward);
extern "C" void Sub_140B468C0(CPlayer* self);
extern "C" void Sub_140BE1E40(CPlayer* self);
extern "C" void CPlayer_DuckImmediate_140BFA0D0(CPlayer* self);
extern "C" void PutEntityInSafeSpot_140C6FF30(CPlayer* self, u32 a2, u32 a3, const Vector* start, const Vector* end);
extern "C" void SetParent_140CE6680(CPlayer* self, CBaseEntity* parent, s32 attachment, s32 a4);
extern "C" void CalcAbsolutePosition_140D00790(CBaseEntity* ent);

// @decomp va=0x140bfe3e0 symbol=CPlayer_Skydive_StopFollowing_140BFE3E0 status=cleaned name=CPlayer::Skydive_StopFollowing subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_Skydive_StopFollowing_140BFE3E0(CPlayer* self)
{
    if (!self->m_freefallState || !self->m_skydiveFollowing)
        return;

    Sub_140B468C0(self);

    CPlayer* parent = static_cast<CPlayer*>(self->m_hMoveParent.Get());
    if (!parent || !parent->IsPlayer())
        parent = nullptr;

    if (parent)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(parent->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(parent);

        CPlayer_DuckImmediate_140BFA0D0(self);
        Sub_140BE1E40(self);
        PutEntityInSafeSpot_140C6FF30(self, 0, 0, &parent->m_vecAbsOrigin, &self->m_vecAbsOrigin);

        self->MarkNetworkDirty();
        self->m_skydiveDiveAngle = parent->m_skydiveDiveAngle;

        self->MarkNetworkDirty();
        self->m_skydiveSpeed = parent->m_skydiveSpeed;

        self->MarkNetworkDirty();
        self->m_skydiveStrafeAngle = parent->m_skydiveStrafeAngle;

        self->MarkNetworkDirty();
        self->m_skydivePlayerPitch = parent->m_skydivePlayerPitch;

        self->MarkNetworkDirty();
        self->m_skydivePlayerYaw = parent->m_skydivePlayerYaw;
    }
    else
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);

        CPlayer_DuckImmediate_140BFA0D0(self);
        Sub_140BE1E40(self);
        PutEntityInSafeSpot_140C6FF30(self, 0, 0, &self->m_vecAbsOrigin, &self->m_vecAbsOrigin);
    }

    SetParent_140CE6680(self, nullptr, 0, self->m_field_2F8 ? 0 : self->m_field_2FC);

    self->SetNetworked(self->m_skydiveFollowing, false);

    Vector dir;
    QAngle angles;
    angles.x = self->m_skydivePlayerPitch;
    angles.y = self->m_skydivePlayerYaw;
    angles.z = 0.0f;

    AngleVectors_14042C150(&angles, &dir);

    float speed = self->m_skydiveSpeed;
    float vx = dir.x * speed;
    float vy = dir.y * speed;
    float vz = dir.z * speed;

    self->MarkNetworkDirty();
    self->m_skydiveUnfollowVelocity[0] = vx;
    self->m_skydiveUnfollowVelocity[1] = vy;
    self->m_skydiveUnfollowVelocity[2] = vz;
}
} // namespace src_m12

// --- Merged from sr5_find_nearest_team_player.cpp ---
namespace src_m13 {
extern "C" void sub_140D00790(void* ent);

extern "C" u8 g_Global_14D4EC368[];

struct CEntList_FN
{
    u8 _pad00[0x3C040];
    u8* m_pPlayers[128];
};

struct CGlobalVars_FN
{
    u8 _pad00[0x34];
    s32 maxClients;       // 0x34
    u8 _pad38[0x40];
    CEntList_FN* m_pList; // 0x78
};

struct CPlayer_FN
{
    u8 _pad00[0x230];
    u32 m_iEFlags;         // 0x230
    u8 _pad234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 _pad45C[0x138];
    s32 m_iTeamNum;        // 0x594
    u8 _pad598[0x5D68];
    s32 m_lifeState;       // 0x6300
};

// @decomp va=0x140e37320 symbol=FindNearestTeamPlayer status=cleaned name=sub_140e37320 subsys=server_and_world
extern "C" DECOMP_NOINLINE CPlayer_FN* FindNearestTeamPlayer(const Vector* pos, s32 team)
{
    CGlobalVars_FN* gpGlobals = *reinterpret_cast<CGlobalVars_FN**>(g_Global_14D4EC368);
    CPlayer_FN* best = nullptr;
    float bestDist = 999999.0f;
    CPlayer_FN* first = nullptr;
    s32 count = gpGlobals->maxClients;
    if (count < 1 || ((first = reinterpret_cast<CPlayer_FN*>(gpGlobals->m_pList->m_pPlayers[1])) != nullptr && first->m_lifeState != 2))
        best = first;

    for (s32 i = 1; i <= gpGlobals->maxClients; ++i)
    {
        if (i <= 0 || i > gpGlobals->maxClients || static_cast<s16>(i) == -1)
            continue;

        CPlayer_FN* ent = reinterpret_cast<CPlayer_FN*>(gpGlobals->m_pList->m_pPlayers[static_cast<s16>(i)]);
        if (!ent || ent->m_lifeState == 2 || ent->m_iTeamNum != team)
            continue;

        if (static_cast<u8>(ent->m_iEFlags >> 11) & 1)
        {
            sub_140D00790(ent);
            gpGlobals = *reinterpret_cast<CGlobalVars_FN**>(g_Global_14D4EC368);
        }

        float dx = ent->m_vecAbsOrigin.x - pos->x;
        float dy = ent->m_vecAbsOrigin.y - pos->y;
        float dz = ent->m_vecAbsOrigin.z - pos->z;
        float distSq = (dy * dy + dx * dx) + dz * dz;
        if (bestDist > distSq)
        {
            best = ent;
            bestDist = distSq;
        }
    }

    return best;
}
} // namespace src_m13

// --- Merged from sr5_message_ent_think.cpp ---
namespace src_m14 {
extern "C" void sub_140B5CEC0(void* self, float nextThink, s32 context);
extern "C" void sub_140BE1970(void* player, Vector* outEyePos, u8 flag);
extern "C" void sub_140D00790(void* self);

extern "C" u8 g_Global_14D4EC368[];

struct CWorldState_Msg
{
    u8 _pad00[0x3C048];
    u8* m_pLocalPlayer;
};

struct CGlobalVars_Msg
{
    u8 _pad00[0x10];
    float curtime;
    u8 _pad14[0x20];
    s32 maxClients;
    u8 _pad38[0x40];
    CWorldState_Msg* m_pWorld;
};

struct CMessageEntity_View
{
    u8 _pad00[0x230];
    u32 m_iEFlags;       // 0x230
    u8 _pad234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 _pad45C[0x6B4];
    s32 m_nRadius;       // 0xB10
    u8 _padB14[0x0C];
    u8 m_bInRange;       // 0xB20
};

// @decomp va=0x140d69cf0 symbol=CMessageEntity_Think status=cleaned name=CMessageEntity::vfunc_44 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMessageEntity_Think(CMessageEntity_View* self)
{
    CGlobalVars_Msg* gpGlobals = *reinterpret_cast<CGlobalVars_Msg**>(g_Global_14D4EC368);
    sub_140B5CEC0(self, gpGlobals->curtime + 0.1f, 0);

    gpGlobals = *reinterpret_cast<CGlobalVars_Msg**>(g_Global_14D4EC368);
    if (gpGlobals->maxClients < 1)
        return;

    u8* player = gpGlobals->m_pWorld->m_pLocalPlayer;
    if (!player)
        return;

    if (*reinterpret_cast<const s32*>(player + 0x6300) == 2 || (*reinterpret_cast<const u32*>(player + 0x234) & 0x8000u) != 0)
        return;

    Vector eyePos;
    sub_140BE1970(player, &eyePos, 1);

    if (static_cast<u8>(self->m_iEFlags >> 11) & 1)
        sub_140D00790(self);

    float dx = eyePos.x - self->m_vecAbsOrigin.x;
    float dy = eyePos.y - self->m_vecAbsOrigin.y;
    float dz = eyePos.z - self->m_vecAbsOrigin.z;
    float sum = (dy * dy + dx * dx) + dz * dz;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
    self->m_bInRange = !(dist > static_cast<float>(self->m_nRadius));
}
} // namespace src_m14

// --- Merged from sr5_trigger_wind_activate.cpp ---
namespace src_m15 {
extern "C" s32 sub_140B5CCB0(void* self, const char* name);
extern "C" s32 sub_140B5CD50(void* self, const char* name);
extern "C" void sub_140B5D0B0(void* self, u8 hasThink);

extern "C" u8 g_Global_140E30920[];
extern "C" u8 g_Global_14D4EC368[];

struct CGlobalVars_TW
{
    u8 _pad00[0x10];
    float curtime;          // 0x10
    u8 _pad14[0x30];
    float interval_per_tick; // 0x44
};

struct ThinkFunc_TW
{
    void* pfnThink;
    u8 _pad08[0x10];
    s32 nNextThinkTick; // 0x18
    u8 _pad1C[0x04];
};

struct CTriggerWind_TW
{
    void** vtbl;
    u8 _pad08[0x90];
    ThinkFunc_TW* m_aThinkFunctions; // 0x98
    u8 _padA0[0x318];
    void* m_pPhysics;                // 0x3B8
    u8 _pad3C0[0x750];
    u8 m_bFlag;                      // 0xB10
};

#pragma float_control(precise, on, push)
// @decomp va=0x140e30820 symbol=CTriggerWind_Activate status=cleaned name=CTriggerWind::vfunc_275 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerWind_Activate(CTriggerWind_TW* self)
{
    if (self->m_bFlag)
    {
        typedef void(__fastcall* RemoveFn)(CTriggerWind_TW*, u8*);
        reinterpret_cast<RemoveFn>(self->vtbl[0x8A0 / sizeof(void*)])(self, &self->m_bFlag);
        self->m_bFlag = 0;
        _ReadWriteBarrier();

        void* phys = self->m_pPhysics;
        if (phys)
        {
            typedef void(__fastcall* WakeFn)(void*, u8);
            void** pvtbl = *reinterpret_cast<void***>(phys);
            reinterpret_cast<WakeFn>(pvtbl[0x48 / sizeof(void*)])(phys, 1);
        }
    }

    CGlobalVars_TW* gpGlobals = *reinterpret_cast<CGlobalVars_TW**>(g_Global_14D4EC368);
    float thinkTime = gpGlobals->curtime + 0.1f;

    s32 ctxIdx = sub_140B5CCB0(self, "WindThinkContext");
    if (ctxIdx == -1)
    {
        ctxIdx = sub_140B5CD50(self, "WindThinkContext");
        gpGlobals = *reinterpret_cast<CGlobalVars_TW**>(g_Global_14D4EC368);
    }

    self->m_aThinkFunctions[ctxIdx].pfnThink = g_Global_140E30920;
    if (thinkTime != 0.0f)
    {
        s32 tick;
        if (thinkTime == -1.0f)
            tick = -1;
        else
            tick = static_cast<s32>((thinkTime / gpGlobals->interval_per_tick) + 0.5f);
        self->m_aThinkFunctions[ctxIdx].nNextThinkTick = tick;
        sub_140B5D0B0(self, tick != -1);
    }
}
#pragma float_control(pop)
} // namespace src_m15

// --- Merged from sr5_update_scaled_timer_think.cpp ---
namespace src_m16 {
extern "C" void sub_140B59DB0(void* self, u32 flags);
extern "C" void sub_140B5CEC0(void* self, float nextThink, s32 context);
extern "C" float sub_141201D94(float x, float y);

extern "C" u8 g_Global_14D4EC368[];

struct CDirtyTable_C321
{
    u8 _pad00[0x40];
    s16 flags[1];
};

struct CGlobalVars_C321
{
    u8 _pad00[0x10];
    float curtime;        // 0x10
    u8 _pad14[0x64];
    CDirtyTable_C321* m_pDirty; // 0x78
};

struct CEntity_C321
{
    u8 _pad00[0x58];
    s16 m_nEdictIndex;    // 0x58
    u8 _pad5A[0x55A];
    u32 m_spawnflags;     // 0x5B4
    u8 _pad5B8[0x560];
    float m_flRate;       // 0xB18
    float m_flTime;       // 0xB1C
    u8 _padB20[0x24];
    float m_flLastUpdate; // 0xB44
    float m_flMaxTime;    // 0xB48
};

#pragma float_control(precise, on, push)
// @decomp va=0x140c321b0 symbol=UpdateScaledTimerThink status=cleaned name=sub_140c321b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateScaledTimerThink(CEntity_C321* self)
{
    CGlobalVars_C321* gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
    float cur = self->m_flTime;
    float next = (gpGlobals->curtime - self->m_flLastUpdate) * self->m_flRate + cur;
    if (cur != next)
    {
        s16 edictIdx = self->m_nEdictIndex;
        if (edictIdx != -1)
        {
            _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
            gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
        }
        self->m_flTime = next;
        cur = next;
    }

    float maxTime = self->m_flMaxTime;
    if (cur > maxTime)
    {
        if (self->m_spawnflags & 2)
        {
            sub_140B59DB0(self, 0x20);
            sub_140B5CEC0(self, -1.0f, 0);
            gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
        }
        else if (maxTime > 0.0f)
        {
            float wrapped = sub_141201D94(cur, maxTime);
            if (cur != wrapped)
            {
                s16 edictIdx = self->m_nEdictIndex;
                if (edictIdx != -1)
                {
                    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
                    gpGlobals = *reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368);
                }
                self->m_flTime = wrapped;
            }
        }
    }

    sub_140B5CEC0(self, gpGlobals->curtime, 0);
    self->m_flLastUpdate = (*reinterpret_cast<CGlobalVars_C321**>(g_Global_14D4EC368))->curtime;
}
#pragma float_control(pop)
} // namespace src_m16

// --- Merged from sr6_beam_draw_debug_overlays.cpp ---
namespace src_m17 {
extern "C" s32 V_snprintf_14047CBE0(char* dst, s64 size, const char* fmt, ...);
extern "C" void CBaseEntity_AddDebugOverlayText_140CE53E0(void* self, s32 line, const char* text, float duration, s32 r, s32 g, s32 b, s32 a);
extern "C" s32 CBaseEntity_DrawDebugTextOverlays_140CE5C70(void* self);
extern "C" void CBaseEntity_CalcAbsolutePosition_140D00790(void* self);

// @decomp va=0x140b6f9d0 symbol=CBeam_DrawDebugTextOverlays_140B6F9D0 status=cleaned name=CBeam::vfunc_35 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBeam_DrawDebugTextOverlays_140B6F9D0(u8* self)
{
    s32 textOffset = CBaseEntity_DrawDebugTextOverlays_140CE5C70(self);
    if (self[0x5E0] & 1)
    {
        u32 flags = *reinterpret_cast<u32*>(self + 0x230);
        if (u8(flags >> 11) & 1)
        {
            CBaseEntity_CalcAbsolutePosition_140D00790(self);
            flags = *reinterpret_cast<u32*>(self + 0x230);
        }
        if (u8(flags >> 11) & 1)
        {
            CBaseEntity_CalcAbsolutePosition_140D00790(self);
            flags = *reinterpret_cast<u32*>(self + 0x230);
        }
        if (u8(flags >> 11) & 1)
            CBaseEntity_CalcAbsolutePosition_140D00790(self);

        char buffer[512];
        V_snprintf_14047CBE0(
            buffer,
            sizeof(buffer),
            "start: (%.2f,%.2f,%.2f)",
            *reinterpret_cast<float*>(self + 0x450),
            *reinterpret_cast<float*>(self + 0x454),
            *reinterpret_cast<float*>(self + 0x458));
        CBaseEntity_AddDebugOverlayText_140CE53E0(self, textOffset, buffer, 0.0f, 255, 255, 255, 255);
        ++textOffset;

        V_snprintf_14047CBE0(
            buffer,
            sizeof(buffer),
            "end  : (%.2f,%.2f,%.2f)",
            *reinterpret_cast<float*>(self + 0xBA8),
            *reinterpret_cast<float*>(self + 0xBAC),
            *reinterpret_cast<float*>(self + 0xBB0));
        CBaseEntity_AddDebugOverlayText_140CE53E0(self, textOffset, buffer, 0.0f, 255, 255, 255, 255);
        ++textOffset;
    }
    return textOffset;
}
} // namespace src_m17

// --- Merged from sr6_player_is_playing_slot_activity.cpp ---
namespace src_m18 {
class CStudioHdr;
class CPlayer;

extern "C" CStudioHdr* GetModelPtr_140B38A40(CPlayer* self);
extern "C" s32 GetSequenceActivity_140B41C30(CStudioHdr* studio, s32 sequence, s32 a3);

static FORCEINLINE s32 ResolveActivity(CPlayer* self, s32 sequence)
{
    if (sequence == -1)
        return -1;
    if (!GetModelPtr_140B38A40(self))
        return -1;
    return GetSequenceActivity_140B41C30(GetModelPtr_140B38A40(self), sequence, 0);
}

// @decomp va=0x140bfa270 symbol=CPlayer_IsPlayingSlotActivity_140BFA270 status=cleaned name=CPlayer::vfunc_324 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_IsPlayingSlotActivity_140BFA270(CPlayer* self, s32 index)
{
    u8* base = reinterpret_cast<u8*>(self);
    s64 slot = index;
    s32 sequence = *reinterpret_cast<s32*>(base + 4 * slot + 0x13E8);
    s32 activity = ResolveActivity(self, sequence);

    switch (activity)
    {
    case 802:
    case 803:
    case 804:
    case 806:
    case 807:
    case 809:
    case 810:
        if (!base[slot + 0x13B6])
            return false;
        return *reinterpret_cast<float*>(base + 4 * slot + 0x140C) < 1.0f;
    default:
        return false;
    }
}
} // namespace src_m18

// --- Merged from sr6_script_send_hud_message.cpp ---
namespace src_m19 {
struct SQObject
{
    u32 _type;
    u32 _pad;
    u64 _val;
};

struct SQVMContext
{
    u8 pad_00[17448];
    void* m_pErrorHandler; // 0x4428
    u8 pad_4430[8];
    s32 m_bHasError;       // 0x4438
};

struct SQVM
{
    u8 pad_00[88];
    SQObject* m_pStack;    // 0x58
    SQVMContext* m_pCtx;   // 0x60
};

class CBaseEntity
{
public:
    FORCEINLINE bool IsPlayer()
    {
        using Fn = bool (*)(CBaseEntity*);
        return (*reinterpret_cast<Fn**>(this))[744 / 8](this);
    }
};

extern "C" void SQVM_ScriptError_1408DDB70(const char* fmt, ...);
extern "C" s32 SendHudMessageInternal_140E45D90(SQVM* v, CBaseEntity* ent, u32 startArg);
extern "C" void SQVM_HandleError_141055B50(void* handler, SQVM* v);
extern "C" CBaseEntity* SQVM_GetEntityFromObj_141056980(SQVM* v, SQObject* obj, void* entClass);

extern "C" u8 g_Global_1423A29D0[];

// @decomp va=0x140e5e070 symbol=Script_SendHudMessage_140E5E070 status=cleaned name=Script_SendHudMessage subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Script_SendHudMessage_140E5E070(SQVM* v)
{
    SQObject* args = v->m_pStack;
    CBaseEntity* ent;
    s32 ret;

    if (args[1]._type != 0x1000001u)
    {
        SQObject param = args[1];
        ent = SQVM_GetEntityFromObj_141056980(v, &param, g_Global_1423A29D0);
        if (!ent)
        {
            SQVM_ScriptError_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
            ret = 0;
            goto check_error;
        }
        if (!ent->IsPlayer())
        {
            SQVM_ScriptError_1408DDB70("Target ent must be a player.");
            ret = 0;
            goto check_error;
        }
        if (!ent->IsPlayer())
            ent = nullptr;
    }
    else
    {
        ent = nullptr;
    }
    ret = SendHudMessageInternal_140E45D90(v, ent, 3u);

check_error:
    SQVMContext* vmCtx = v->m_pCtx;
    if (vmCtx->m_bHasError)
    {
        SQVM_HandleError_141055B50(vmCtx->m_pErrorHandler, v);
        return -1;
    }
    return static_cast<u32>(ret);
}
} // namespace src_m19

// --- Merged from sr6_weaponx_add_mod.cpp ---
namespace src_m20 {
struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" s32 SQVM_ScriptError_1408DDB70(const char* fmt, ...);
extern "C" void Weapon_ApplyModBodygroups_140B69A90(void* vm, void* weapon, u64 weaponInfo, void* a4);
extern "C" bool WeaponInfo_FindMod_140C77910(const char* modName, u64 weaponInfo, s32* outIndex);
extern "C" void* CWeaponX_GetWeaponViewmodel_140FFC8E0(void* self);
extern "C" bool Sub_14101B6B0(void* self);
extern "C" void Sub_14101B780(void* self);

// @decomp va=0x14101b830 symbol=CWeaponX_AddMod_14101B830 status=cleaned name=CWeaponX::AddMod subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_AddMod_14101B830(u8* self, const char* modName)
{
    if (modName && *modName)
    {
        u64 weaponInfo = *reinterpret_cast<u64*>(self + 0x15A8);
        s32 modIndex;
        if (!WeaponInfo_FindMod_140C77910(modName, weaponInfo, &modIndex))
            return;

        s32 oldBitfield = *reinterpret_cast<s32*>(self + 0x157C);
        s32 bitsWithMod = oldBitfield | static_cast<s32>(1u << modIndex);
        s32 combinedBits = bitsWithMod | *reinterpret_cast<s32*>(self + 0x1574);
        if (oldBitfield != combinedBits)
        {
            s16 slotA = *reinterpret_cast<s16*>(self + 0x58);
            if (slotA != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slotA], 0x200);
            *reinterpret_cast<s32*>(self + 0x157C) = combinedBits;
        }

        if (!Sub_14101B6B0(self))
        {
            SQVM_ScriptError_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", reinterpret_cast<const char*>(self + 5552));
            return;
        }

        if (*reinterpret_cast<s32*>(self + 0x1578) != bitsWithMod)
        {
            s16 slotB = *reinterpret_cast<s16*>(self + 0x58);
            if (slotB != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slotB], 0x200);
            *reinterpret_cast<s32*>(self + 0x1578) = bitsWithMod;
        }
        void* viewmodel = CWeaponX_GetWeaponViewmodel_140FFC8E0(self);
        Weapon_ApplyModBodygroups_140B69A90(viewmodel, self, weaponInfo, self + 6112);
        Sub_14101B780(self);
    }
    else
    {
        SQVM_ScriptError_1408DDB70("Null string for modname");
    }
}
} // namespace src_m20

// --- Merged from sr7_vehicle_add_passenger.cpp ---
namespace src_m21 {
// CPlayerVehicle::VehicleAddPassenger implementation.

extern "C" int sub_1408DDB70(const char* fmt, ...);
extern "C" bool sub_140C448D0(void* vehicle, void* player);
extern "C" void sub_140E3D070(void* vehicle);
extern "C" void sub_140E3D4E0(void* vehicle, void* player);

extern "C" u8 g_Global_14241F1A8[];

struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u32 _pad;
    u8 _rest[0x30 - 0x10];
};

struct EHandle
{
    u32 m_Index;

    FORCEINLINE void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfo* pInfo = &reinterpret_cast<CEntInfo*>(g_Global_14241F1A8)[m_Index & 0xFFFF];
        if (pInfo->m_SerialNumber != (m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

struct CBaseEntity_PVVtbl
{
    u8 _pad0[0x2E8];
    bool (*IsPlayer)(void* self); // 0x2E8 (744)
};

struct CBaseEntity_PV
{
    CBaseEntity_PVVtbl* vtbl;
};

struct CPlayerVehicle_Add
{
    u8 _pad0[0x120C];
    u8 m_vehicleActivated; // 0x120C
};

// @decomp va=0x140e3e8c0 symbol=CPlayerVehicle_VehicleAddPassenger status=cleaned name=CPlayerVehicle::VehicleAddPassenger subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_VehicleAddPassenger(CPlayerVehicle_Add* self, CBaseEntity_PV* passenger)
{
    if (!passenger->vtbl->IsPlayer(passenger))
    {
        sub_1408DDB70("Cannot add non-player entity as a passenger to a drop pod!");
        return;
    }

    CBaseEntity_PV* player = passenger->vtbl->IsPlayer(passenger) ? passenger : nullptr;
    if (sub_140C448D0(self, player))
    {
        sub_1408DDB70("Cannot add a player that is already in a vehicle to the same vehicle!");
        return;
    }

    EHandle* vehicleHandle = reinterpret_cast<EHandle*>(reinterpret_cast<u8*>(player) + 24864);
    if (vehicleHandle->Get())
    {
        sub_1408DDB70("Cannot set a player that already has a vehicle to be a passenger in another vehicle! Remove from that first vehicle first!");
        return;
    }

    sub_140E3D4E0(self, player);
    if (!self->m_vehicleActivated)
        sub_140E3D070(self);
}
} // namespace src_m21

// --- Merged from sr8_debug_sphere_think.cpp ---
namespace src_m22 {
struct CConVar
{
    u8 pad_00[0x68];
    float m_flValue;
    s32 m_nValue;
};

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
};

extern "C" CConVar* g_pDebug_142334788;
extern "C" CConVar* g_pInterval_142334828;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(void* ent);
extern "C" void DebugDrawSphere_140B77D90(const float* pos, float radius, s32 r, s32 g, s32 b, bool noDepth, float duration);
extern "C" void sub_140F82730(void* ent, const float* pos, const float* ang);
extern "C" void SetNextThink_140B5CEC0(void* ent, float thinkTime, const char* context);

// @decomp va=0x140f802d0 symbol=Func_140F802D0 status=cleaned name=sub_140f802d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140F802D0(u8* ent)
{
    if (u8(*reinterpret_cast<u32*>(ent + 560) >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);
    if (u8(*reinterpret_cast<u32*>(ent + 560) >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);

    if (g_pDebug_142334788->m_nValue)
    {
        DebugDrawSphere_140B77D90(reinterpret_cast<const float*>(ent + 1104), *reinterpret_cast<const float*>(ent + 2840), 0, 255, 255, false, 0.1f);
        DebugDrawSphere_140B77D90(reinterpret_cast<const float*>(ent + 1104), 2.0f, 0, 255, 255, false, 0.1f);
    }

    sub_140F82730(ent, reinterpret_cast<const float*>(ent + 1104), reinterpret_cast<const float*>(ent + 1116));
    SetNextThink_140B5CEC0(ent, g_pInterval_142334828->m_flValue + gpGlobals_14D4EC368->m_flCurTime, nullptr);
}
} // namespace src_m22

// --- Merged from sr8_firstpersonproxy_update.cpp ---
namespace src_m23 {
struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x64];
    DirtyTable* m_pDirtyTbl;
};

extern "C" u8** g_pEnts_1423A2F20;
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8 g_bDeferred_168590DFF;
extern "C" volatile long g_nDeferredCount_16951B2A0;
extern "C" s32 g_DeferredList_16951B2C0[];
extern "C" void sub_140C2F740(void* proxy);
extern "C" void sub_140C2F1F0(void* proxy, s32 seq, s32 a3);
extern "C" void sub_140C2F830(void* proxy, float curTime, s32 a3);

// @decomp va=0x140ccb820 symbol=Func_140CCB820 status=cleaned name=sub_140ccb820 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Func_140CCB820(s32 index)
{
    u8* ent = g_pEnts_1423A2F20[index];
    u8* proxy = ent + 2912;
    if (ent[3768])
    {
        sub_140C2F740(proxy);
        return;
    }

    if (u8(*reinterpret_cast<u32*>(ent + 200) >> 15) & 1)
    {
        sub_140C2F740(proxy);
        u32 flags = *reinterpret_cast<u32*>(ent + 200);
        if (flags & 0x8000)
        {
            u32 newFlags = flags & ~0x8000u;
            if (flags != newFlags)
            {
                s16 slot = *reinterpret_cast<s16*>(ent + 88);
                if (slot != -1)
                    _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slot], 0x200);
                *reinterpret_cast<u32*>(ent + 200) = newFlags;
            }
        }
    }
    else
    {
        sub_140C2F1F0(proxy, *reinterpret_cast<s32*>(ent + 4064), *reinterpret_cast<s32*>(ent + 3492));
    }

    if (g_bDeferred_168590DFF)
    {
        if (*reinterpret_cast<u32*>(ent + 3264) > 0)
        {
            long pos = _InterlockedExchangeAdd(&g_nDeferredCount_16951B2A0, 1);
            g_DeferredList_16951B2C0[pos] = index;
        }
        else
        {
            sub_140C2F830(proxy, gpGlobals_14D4EC368->m_flCurTime, *reinterpret_cast<s32*>(ent + 3492));
        }
    }
}
} // namespace src_m23
