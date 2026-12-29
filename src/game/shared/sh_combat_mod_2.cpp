// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <cstring>
#include <new>
#include "tier1/utl_buffer_purge.h"
#include <string.h>
#include "vscript/script_numeric.h"
#include <float.h>

// --- Merged from zqwc_debug_box.cpp ---
namespace src_m0 {
// Weapons and combat: renders a debug box range overlay.

namespace
{
struct Vector { float x, y, z; };
struct Context
{
    unsigned char pad[0x50];
    float time;
};
struct Color { unsigned char r, g, b, a; };
struct BoxRange
{
    unsigned char pad[0x78];
    Vector mins, maxs;
    int index;
};
struct Matrix { float m[3][4]; };
extern "C" void GetTransform_140B18150(Context*, int, float, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void DrawBox_1403371E0(const Matrix*, const Vector*, const Vector*, Color, bool);
}

// @decomp va=0x140ab34c0 symbol=DrawBoxRange_140AB34C0 status=cleaned name=DrawBoxRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawBoxRange_140AB34C0(const BoxRange* range, Context* context)
{
    Matrix transform;
    Vector angles;
    GetTransform_140B18150(context, range->index, context->time, &transform);
    MatrixAngles_14042AAA0(&transform, &angles);
    Color color = { 192, 192, 0, 255 };
    Matrix oriented;
    AngleMatrix_14042CFC0((Vector*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&angles)), &oriented);
    oriented.m[0][3] = transform.m[0][3];
    oriented.m[1][3] = transform.m[1][3];
    oriented.m[2][3] = transform.m[2][3];
    DrawBox_1403371E0(&oriented, &range->mins, &range->maxs, color, false);
}
} // namespace src_m0

// --- Merged from zqwc_debug_spheres.cpp ---
namespace src_m1 {
// Shared weapons: draws debug spheres across a position range.

namespace
{
struct Vector { float x, y, z; };
struct Context
{
    unsigned char pad[0x50];
    float time;
};
struct SphereRange
{
    unsigned char pad[0x78];
    float outer, inner;
    unsigned char gap[0x18];
    int index;
};
struct Color { unsigned char r, g, b, a; };
extern "C" void GetPosition_140B17CA0(Context*, int, float, Vector*);
extern "C" void DrawSphere_140336AB0(const Vector*, float, int, int, Color, bool);
}

// @decomp va=0x140ab31c0 symbol=DrawSphereRange_140AB31C0 status=cleaned name=DrawSphereRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawSphereRange_140AB31C0(const SphereRange* range, Context* context)
{
    Vector position;
    GetPosition_140B17CA0(context, range->index, context->time, &position);
    DrawSphere_140336AB0(&position, range->outer, 16, 8, Color{ 192, 192, 0, 255 }, false);
    DrawSphere_140336AB0(&position, range->inner, 16, 8, Color{ 128, 128, 0, 255 }, false);
}
} // namespace src_m1

// --- Merged from zqwc_distance_sort.cpp ---
namespace src_m2 {
// Weapons and combat: sorts records by distance using a bounded introsort.

namespace WeaponDistanceSort
{
struct Entity;
struct DistanceOrder;
struct Order { DistanceOrder* compare; };
using Iterator = Entity**;
struct Partition
{
    Iterator low, high;
};

extern "C" __declspec(noalias) Partition* Split_140FE62C0(Partition*, Iterator, Iterator, Order);
extern "C" void Insert_140FE72E0(Iterator, Iterator, Order);
extern "C" void Sift_140FE8A10(Iterator, s64, s64, Entity*&, Order);

static FORCEINLINE void PopHeap(Iterator first, Iterator end, Order order)
{
    if (end - first >= 2)
    {
        Iterator tail = end - 1;
        Entity* item = *tail;
        *tail = *first;
        Sift_140FE8A10(first, 0, tail - first, item, order);
    }
}

static FORCEINLINE void HeapSort(Iterator first, Iterator end, Order order)
{
    s64 count = end - first;
    for (s64 root = count >> 1; root > 0;)
    {
        --root;
        Entity* item = first[root];
        Sift_140FE8A10(first, root, count, item, order);
    }
    for (; end - first >= 2; --end)
        PopHeap(first, end, order);
}

// @decomp va=0x140fe4120 symbol=SortByDistance_140FE4120 status=cleaned name=SortByDistance subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortByDistance_140FE4120(Iterator first, Iterator end, s64 budget, Order order)
{
    s64 count;
    while ((count = end - first) > 32 && budget > 0)
    {
        Partition split;
        Split_140FE62C0(&split, first, end, order);
        budget = (budget >> 1) + (budget >> 2);
        if (split.low - first < end - split.high)
        {
            SortByDistance_140FE4120(first, split.low, budget, order);
            first = split.high;
        }
        else
        {
            SortByDistance_140FE4120(split.high, end, budget, order);
            end = split.low;
        }
    }
    if (count > 32)
        HeapSort(first, end, order);
    else if (count >= 2)
        Insert_140FE72E0(first, end, order);
}
}
} // namespace src_m2

// --- Merged from zqwc_entity_calls.cpp ---
namespace src_m3 {
// Shared weapons: script bindings applying a float parameter to an entity.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void ApplyEntity_140A54FA0(void*, void*, float);
extern "C" void ApplyEntity_140A55800(void*, void*, float);

// @decomp va=0x140a65ab0 symbol=ScriptApplyEntity_140A65AB0 status=cleaned name=ScriptApplyEntity_A65AB0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140A65AB0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    ApplyEntity_140A54FA0(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x140a65780 symbol=ScriptApplyEntity_140A65780 status=cleaned name=ScriptApplyEntity_A65780 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyEntity_140A65780(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_141F30CF0);
    ApplyEntity_140A55800(receiver, entity, value);
    return Finish(vm, 0);
}
} // namespace src_m3

// --- Merged from zqwc_instance_test.cpp ---
namespace src_m4 {
// Shared weapons: script binding testing entity instances with a float argument.

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_1423A29D0;
extern "C" bool TestInstancePair_140FA2300(void*, void*, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}
}

// @decomp va=0x140fe3290 symbol=ScriptTestInstancesWithFloat_140FE3290 status=cleaned name=ScriptTestInstancesWithFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTestInstancesWithFloat_140FE3290(VM* vm)
{
    float value = ReadFloat(vm->args[3]);
    Value argument = vm->args[2];
    void* second = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    argument = vm->args[1];
    void* first = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    SQ_PushBool_141061CD0(vm, TestInstancePair_140FA2300(first, second, value));
    return Finish(vm, 1);
}
} // namespace src_m4

// --- Merged from zqwc_keyfield.cpp ---
namespace src_m5 {
// Weapons and combat: client and server implementations for weapon info key field.

namespace WeaponScriptResult
{
struct Shared
{
    byte pad[0x4050];
    byte objects[0x3d8];
    void* handler;
    byte reserved[8];
    int error;
};
struct VM
{
    byte reserved[0x58];
    byte* stack;
    Shared* shared;
};
struct alignas(8) Value
{
    union { u32* data; const char* text; float number; int integer; };
    int length;
    u16 flags;
    u16 type;
    ~Value() {}
};
extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void PushValue_141059A60(VM*, Value*);
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE int PushResult(VM* vm, const Value& arg)
{
    alignas(16) Value value;
    _mm_store_ps(reinterpret_cast<float*>(&value), _mm_loadu_ps(reinterpret_cast<const float*>(&arg)));
    PushValue_141059A60(vm, &value);
    if (value.type == 0x23)
    {
        u32* data = value.data;
        if (data && (value.flags & 2))
        {
            if (*data & 0x8000000)
                Unlink_140B34440(vm->shared->objects, data);
            _ReadWriteBarrier();
            if (value.flags & 1)
                Free_14117FCF0(data, 8);
        }
    }
    int count = 1;
    if (vm->shared->error)
    {
        HandleError_141055B50(vm->shared->handler, vm);
        count = -1;
    }
    return count;
}
}
using namespace WeaponScriptResult;


namespace WeaponScriptResult
{
struct KeyValues
{
    byte pad[0x28];
    signed char type;
};
struct WeaponInfo
{
    byte pad[0x4578];
    KeyValues* keys;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);

static FORCEINLINE Value ReadField(Value& result, WeaponInfo* info, const char* key)
{
    result.flags = 0;
    result.type = 0;
    result.data = nullptr;
    KeyValues* kv = FindKey_1404744E0(info->keys, key, false);
    if (kv)
    {
        switch (kv->type)
        {
        case 1:
            result.type = 0x22;
            result.text = GetString_140474AE0(kv, nullptr, "");
            break;
        case 2:
            result.type = 5;
            result.integer = GetInt_1404748F0(kv, nullptr, 0);
            break;
        case 3:
            result.type = 1;
            result.number = GetFloat_140474A20(kv, nullptr, 0.0f);
            break;
        }
    }
    return result;
}
}

// @decomp va=0x140fe2ea0 symbol=WeaponInfo_KeyField_140FE2EA0 status=cleaned name=WeaponInfo_KeyField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponInfo_KeyField_140FE2EA0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = *reinterpret_cast<const char**>(vm->stack + 0x18) + 0x40;
    auto info = *reinterpret_cast<WeaponInfo**>(static_cast<byte*>(receiver) + 0x1228);
    Value output;
    return PushResult(vm, ReadField(output, info, key));
}

// @decomp va=0x1410263b0 symbol=WeaponInfo_KeyField_1410263B0 status=cleaned name=WeaponInfo_KeyField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponInfo_KeyField_1410263B0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = *reinterpret_cast<const char**>(vm->stack + 0x18) + 0x40;
    auto info = *reinterpret_cast<WeaponInfo**>(static_cast<byte*>(receiver) + 0x15a8);
    Value output;
    return PushResult(vm, ReadField(output, info, key));
}
} // namespace src_m5

// --- Merged from zqwc_missile_predict.cpp ---
namespace src_m6 {
// Weapons and combat: predicts server CMissile velocity over a future time delta.

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" __declspec(noalias) Vector* GetMissileVelocity_140FCAEC0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetGuidedVelocity_140FCB0D0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetFlightVelocity_140FC9270(byte*, Vector*, float);
extern "C" __declspec(noalias) Vector* GetProjectileVelocity_140FAB9A0(byte*, Vector*, float, float);
extern "C" byte* g_Gravity_14231ED78;

static FORCEINLINE Vector Velocity(byte* self)
{
    if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        UpdateVelocity_140D00F10(self);
    return *reinterpret_cast<Vector*>(self + 0x3dc);
}

// @decomp va=0x140fc99e0 symbol=PredictMissileVelocity_140FC99E0 status=cleaned name=CMissile::vfunc_310 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* PredictMissileVelocity_140FC99E0(byte* self, Vector* result, float time, float delta)
{
    Vector saved, tmp[2];
    Vector& temp = tmp[0];
    Vector& other = tmp[1];
    if (*reinterpret_cast<void**>(self + 0x23b0))
    {
        saved = Velocity(self);
        SetVelocity_140D01D90(self, *GetFlightVelocity_140FC9270(self, &temp, delta));
        {
            Vector* __restrict v = GetProjectileVelocity_140FAB9A0(self, &temp, time, delta);
            result->x = v->x;
            float y = v->y, z = v->z;
            result->y = y;
            result->z = z;
        }
        SetVelocity_140D01D90(self, saved);
    }
    else if (self[0x24f0])
    {
        saved = Velocity(self);
        SetVelocity_140D01D90(self, *GetFlightVelocity_140FC9270(self, &temp, delta));
        time -= *reinterpret_cast<float*>(self + 0x23c8);
        const Vector& v = self[0x24f1] ? *GetGuidedVelocity_140FCB0D0(self, &temp, time, delta)
                               : *GetMissileVelocity_140FCAEC0(self, &other, time, delta);
        float x = v.x, y = _mm_cvtss_f32(_mm_set_ss(v.y)), z = v.z;
        volatile Vector* out = result;
        out->x = x;
        out->y = y;
        out->z = z;
        SetVelocity_140D01D90(self, saved);
    }
    else
    {
        Vector* __restrict v = GetFlightVelocity_140FC9270(self, &other, delta);
        result->x = v->x;
        float y = v->y, z = v->z;
        result->y = y;
        result->z = z;
    }
    if (self[0x308] == 5 || self[0x308] == 7)
    {
        using Gravity = float (*)(byte*);
        float gravity = (*reinterpret_cast<Gravity**>(self))[0x4f8 / 8](self);
        float z = result->z;
        _ReadWriteBarrier();
        result->z = z - gravity * *reinterpret_cast<float*>(g_Gravity_14231ED78 + 0x68) * delta;
    }
    return result;
}
} // namespace src_m6

// --- Merged from zqwc_model_value.cpp ---
namespace src_m7 {
// Shared weapons: looks up a weapon model and updates a value field.

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[170];
        byte* (*GetPlayer)(Entity*);
    }* methods;
};
struct Entry { Entity* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" byte* FindWeaponModel_140678300(byte*, byte*);
extern "C" void SetModelValue_14062B350(byte*, int);
}

// @decomp va=0x140a5c4c0 symbol=WeaponSetModelValue_140A5C4C0 status=cleaned name=WeaponSetModelValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponSetModelValue_140A5C4C0(byte* weapon, int value)
{
    int& setting = *reinterpret_cast<int*>(weapon + 0x2ab0);
    setting = value;
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    if (handle == ~0u)
        return;
    const Entry& entry = g_Entries_141F33F58[u16(handle)];
    if (entry.serial != handle >> 16 || !entry.entity)
        return;
    byte* player = entry.entity->methods->GetPlayer(entry.entity);
    if (player)
        if (byte* model = FindWeaponModel_140678300(player, weapon))
            SetModelValue_14062B350(model, setting);
}
} // namespace src_m7

// --- Merged from zqwc_owner_state.cpp ---
namespace src_m8 {
// Shared weapons: queries weapon state through the owning entity.

namespace
{
struct Weapon
{
    byte reserved[0xc8];
    unsigned flags;
    byte padding[0x11f0 - 0xcc];
    unsigned owner;
};

struct Entity
{
    struct Methods
    {
        void* reserved[218];
        bool (*QueryState)(Entity*, bool);

    }* methods;
};

struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" bool QueryEntityState_140B5A030(Weapon*, bool);
}

// @decomp va=0x140f93930 symbol=QueryWeaponState_140F93930 status=cleaned name=QueryWeaponState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool QueryWeaponState_140F93930(Weapon* model, bool allowLead)
{
    if (byte(model->flags >> 11) & 1)
        return false;
    unsigned handle = model->owner;
    if (handle != 0xffffffff)
    {
        const Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
        {
            Entity* owner = entry.entity;
            if (owner)
                return owner->methods->QueryState(owner, allowLead);
        }
    }
    return QueryEntityState_140B5A030(model, allowLead);
}
} // namespace src_m8

// --- Merged from zqwc_physics_record.cpp ---
namespace src_m9 {
// Physics record vector growth and insertion.


namespace PhysicsRecords
{

struct Vec3
{
    f32 x, y, z;
};

struct PhysicsRecord
{
    u32 first;
    Vec3 second;
    u32 third;
    Vec3 fourth;

    FORCEINLINE PhysicsRecord& operator=(const PhysicsRecord& source)
    {
        first = source.first;
        second = source.second;
        third = source.third;
        fourth = source.fourth;
        return *this;
    }
};
static_assert(sizeof(PhysicsRecord) == 32, "Physics record size");

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void* UtlRealloc_140461330(void* p, size_t sz);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
        s64 nAllocationRequested = num;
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
        {
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc_140461330(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, UseDirectRealloc> m_Memory; // +0x00
    s32 m_Size;                                           // +0x18

    FORCEINLINE s32 AddToTailRecord(const PhysicsRecord* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        PhysicsRecord* data = reinterpret_cast<PhysicsRecord*>(m_Memory.m_pMemory);
        m_Size++;
        data[elem] = *src;
        return elem;
    }
};

}
using namespace PhysicsRecords;

// @decomp va=0x140aa6dd0 symbol=AppendPhysicsRecord_140AA6DD0 status=cleaned name=AppendPhysicsRecord subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 AppendPhysicsRecord_140AA6DD0(CUtlVectorSized<32, true>* self, const PhysicsRecord* src) { return self->AddToTailRecord(src); }
} // namespace src_m9

// --- Merged from zqwc_physics_vector.cpp ---
namespace src_m10 {
// Physics pointer vector growth and insertion.


namespace WeaponPhysics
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

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" void* UtlRealloc_140461330(void* p, size_t sz);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
        s64 nAllocationRequested = num;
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
        {
            if (UseDirectRealloc)
                m_pMemory = (u8*)UtlRealloc_140461330(m_pMemory, m_nAllocationCount * ElemSize);
            else
                m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, bool UseDirectRealloc = false>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, UseDirectRealloc> m_Memory; // +0x00
    s32 m_Size;                                           // +0x18

    FORCEINLINE s32 AddToTailPtrRef(void* const* __restrict src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        void** data = reinterpret_cast<void**>(m_Memory.m_pMemory);
        m_Size++;
        data[elem] = *src;
        return elem;
    }
};

}
using namespace WeaponPhysics;

// @decomp va=0x140aa6ba0 symbol=AppendPhysicsPointer_140AA6BA0 status=cleaned name=AppendPhysicsPointer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 AppendPhysicsPointer_140AA6BA0(CUtlVectorSized<8, true>* self, void* const* __restrict src) { return self->AddToTailPtrRef(src); }
} // namespace src_m10

// --- Merged from zqwc_projectile_ctor.cpp ---
namespace src_m11 {
// Client projectile initialization and registration.

namespace ClientProjectileSpawn
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1328 - 0x30];
    volatile int index;
};
struct CombatEntityVector
{
    CombatEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" CombatEntityVector g_CombatEntities_14233FEF8;
extern "C" byte g_Methods_1414ABAF8[], g_Render_1414B0DF0[], g_Network_1414A9900[];
extern "C" byte g_Think_1414AFF30[], g_Unknown_1414B1938[];
extern "C" void InitBase_1405EB5A0(CombatEntity*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(CombatEntityVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<CombatEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(CombatEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(CombatEntity*);
        list.entries = static_cast<CombatEntity**>(Memory()->Alloc(bytes));
    }
}

struct Clock
{
    virtual void Reserved() = 0;
    virtual int Tick() = 0;
};
struct Collision
{
    byte pad[0x28];
    int flags;
};
struct DistanceEntry { float distance; byte pad[12]; };

extern "C" float* g_Time_14171F448;
extern "C" Clock* g_Clock_14D415020;
extern "C" DistanceEntry g_Distances_1643F2B64[];
extern "C" void NotifyFlags_1407F12F0(Collision*);

template<typename T>
static FORCEINLINE T& Field(CombatEntity* self, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

// @decomp va=0x1409e3b30 symbol=InitCombatEntity_1409E3B30 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_1409E3B30(CombatEntity* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414ABAF8;
    self->renderable = g_Render_1414B0DF0;
    self->networkable = g_Network_1414A9900;
    self->thinkable = g_Think_1414AFF30;
    self->unknown = g_Unknown_1414B1938;
    self->index = -1;
    Field<u16>(self, 0x1528) = 0xffff;
    Field<void*>(self, 0x2508) = &Field<byte>(self, 0x2528);
    Field<volatile u64>(self, 0x2520) = 0;
    Field<volatile s64>(self, 0x2510) = 16;
    Field<volatile s64>(self, 0x2518) = -1;
    Field<volatile u64>(self, 0x2568) = 0;
    Field<volatile u64>(self, 0x2598) = 0x11cb22cb33cb4402ull;
    float* time = g_Time_14171F448;
    Field<volatile int>(self, 0x27dc) = 0;
    Field<volatile int>(self, 0x3b4) = 11;
    Field<volatile int>(self, 0x3b8) = 0x800;
    Field<volatile float>(self, 0x25d4) = -1.f;
    Field<volatile float>(self, 0x2788) = -1.f;
    float now = time[4];
    Field<int>(self, 0x1314) = 0;
    Field<float>(self, 0x24d0) = now;
    Field<float>(self, 0x1324) = now;
    Collision& collision = Field<Collision>(self, 0x458);
    int after = collision.flags | 0x1000;
    if (after != collision.flags)
    {
        int changed = collision.flags ^ after;
        collision.flags = after;
        if (changed & 0x80)
            NotifyFlags_1407F12F0(&collision);
    }
    CombatEntityVector& list = g_CombatEntities_14233FEF8;
    int index = list.count;
    s64 extra = s64(index + 1) - list.capacity;
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    Field<int>(self, 0x24e8) = g_Clock_14D415020->Tick();
    Field<bool>(self, 0x2504) = true;
    Field<float>(self, 0x804) = 1000000.f;
    g_Distances_1643F2B64[Field<u16>(self, 0x742)].distance = 1000000.f;
    return self;
}
}
} // namespace src_m11

// --- Merged from zqwc_projectile_velocity.cpp ---
namespace src_m12 {
// Shared weapons: computes projectile velocity with gravity adjustments.

namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
struct Projectile
{
    struct Methods
    {
        void* pad[159];
        float (*GetGravity)(Projectile*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x308 - 0x234];
    byte moveType;
    byte pad3[0x3dc - 0x309];
    Vector velocity;
    byte pad4[0x168c - 0x3e8];
    float drag;
    byte pad5[0x2388 - 0x1690];
    bool useDrag;
    byte pad6[0x23b0 - 0x2389];
    void* trajectory;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140D00F10(Projectile*);
extern "C" Vector* GetVelocity_140FAB9A0(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x140fab530 symbol=ProjectileVelocity_140FAB530 status=cleaned name=ProjectileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_140FAB530(Projectile* self, Vector* __restrict result, float time, float dt)
{
    if (byte(self->flags >> 12) & 1)
        UpdateVelocity_140D00F10(self);
    new (result) Vector(self->velocity);
    if (self->trajectory)
    {
        Vector tmp;
        *result = *GetVelocity_140FAB9A0(self, &tmp, time, dt);
    }
    if (self->moveType == 5 || self->moveType == 7)
    {
        float drag = self->useDrag ? self->drag : 0.0f;
        Vector velocity = *result;
        Vector delta, displacement;
        ComputeMotion_14084D0C0(velocity, self->methods->GetGravity(self) * g_Gravity_14231ED78->value,
            drag, dt, &delta, &displacement);
        result->x += delta.x;
        result->y += delta.y;
        result->z += delta.z;
    }
    return result;
}
} // namespace src_m12

// --- Merged from zqwc_purge_records.cpp ---
namespace src_m13 {
// Shared combat: purges combat record storage.

namespace
{
struct CombatRecords
{
    BufferCleanup::Buffer memory;
    unsigned char pad[0xe0 - sizeof(BufferCleanup::Buffer)];
    long long count;
};
}

// @decomp va=0x140fdfb60 symbol=PurgeCombatRecords_140FDFB60 status=cleaned name=PurgeCombatRecords subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PurgeCombatRecords_140FDFB60(CombatRecords* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
} // namespace src_m13

// --- Merged from zqwc_refresh_mods.cpp ---
namespace src_m14 {
// Shared weapons: resets and reapplies active weapon modifiers.

extern "C" int* g_Globals_14171F448;
extern "C" void ResetMods_140A4D770(byte*);
extern "C" bool ApplyMods_1408E6440(u32, void*, byte*, bool, bool, int);
extern "C" void Rebuild_140A584F0(byte*);

// @decomp va=0x140a58780 symbol=RefreshWeaponMods_140A58780 status=cleaned name=RefreshWeaponMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RefreshWeaponMods_140A58780(byte* weapon)
{
    ResetMods_140A4D770(weapon);
    void* info = *reinterpret_cast<void**>(weapon + 0x16b8);
    int mode = g_Globals_14171F448[0x3c / 4];
    bool changed = ApplyMods_1408E6440(*reinterpret_cast<u32*>(weapon + 0x168c),
        info, weapon + 0x1870, mode == 3, mode == 2, 0);
    if (changed)
        Rebuild_140A584F0(weapon);
    return changed;
}
} // namespace src_m14

// --- Merged from zqwc_remote_begin.cpp ---
namespace src_m15 {
// Weapons and combat: begins remote script function registration and resets checksum state.

namespace
{
extern "C" int g_Registration_1656057D8;
extern "C" u32 g_Checksum_1656057E0;
extern "C" u64 g_Entries_1656DD268;
extern "C" const byte g_Version_141492618[];
extern "C" const u32 g_CrcTable_141314540[256];
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 1;
    u32 crc = ~u32(0);
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}

}

// @decomp va=0x14098f980 symbol=Remote_Begin_14098F980 status=cleaned name=Script_Remote_BeginRegisteringFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Remote_Begin_14098F980()
{
    if (g_Registration_1656057D8)
    {
        Warning_1408DDB70("Already called this function.");
        return;
    }
    g_Registration_1656057D8 = 1;
    *static_cast<volatile u32*>(&g_Checksum_1656057E0) = ~0u;
    g_Entries_1656DD268 = 0;
    g_Checksum_1656057E0 = HashKey(g_Version_141492618);
}
} // namespace src_m15

// --- Merged from zqwc_restore_functions.cpp ---
namespace src_m16 {
namespace RemoteFunctions
{
struct Reader
{
    struct Methods
    {
        void* slots[12];
        void (*ReadShort)(Reader*,u16*,int,void*);
        void* more[2];
        void (*ReadInt)(Reader*,unsigned*,int,void*);
        void* extra[2];
        void (*ReadBytes)(Reader*,char*,int,void*);
    }* methods;
};
struct Bucket
{
    const char** entries;
    byte pad[16];
    int count;
};
extern "C" char g_Buffer_1427B28E0[];
extern "C" unsigned g_Size_1427B68E0;
extern "C" u16 g_Count_1427B68E8;
extern "C" Bucket* g_Buckets_1427B68F0;
extern "C" unsigned g_BucketCount_1427B6908;
extern "C" bool (*g_Equal_1427B6910)(const char**,const char**);
extern "C" unsigned (*g_Hash_1427B6918)(const char**);
extern "C" bool g_UseMask_1427B6920;
extern "C" unsigned g_Mask_1427B6924;
extern "C" unsigned g_State_1427B6928;
extern "C" unsigned g_Version_1427B692C;
extern "C" size_t g_Total_1427B6930;
extern "C" void Grow_1401EE690(Bucket*,int);
extern "C" void Error_140464C60(const char*,...);

// @decomp va=0x140e43920 symbol=RestoreFunctions_140E43920 status=cleaned name=RestoreFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RestoreFunctions_140E43920(const char* name,Reader* reader)
{
    reader->methods->ReadInt(reader,&g_Size_1427B68E0,1,nullptr);
    reader->methods->ReadShort(reader,&g_Count_1427B68E8,1,nullptr);
    if (g_Size_1427B68E0>0x4000)
        Error_140464C60("Couldn't restore remote functions: size %d too long (save game is corrupt)\n",g_Size_1427B68E0);
    else
    {
        reader->methods->ReadBytes(reader,g_Buffer_1427B28E0,g_Size_1427B68E0,nullptr);
        const char* ptr = g_Buffer_1427B28E0;
        for (int i=0; i<g_Count_1427B68E8; ++i)
        {
            name = ptr+4;
            unsigned hash = g_Hash_1427B6918(&name);
            ptrdiff_t index = (int)( g_UseMask_1427B6920 ? hash&g_Mask_1427B6924 : hash%g_BucketCount_1427B6908);
            Bucket& bucket = g_Buckets_1427B68F0[index];
            int count = bucket.count;
            int slot = 0;
            for (; slot<count; ++slot)
                if (g_Equal_1427B6910(&bucket.entries[slot],&name))
                    break;
            if (slot==count)
            {
                Bucket& dest = g_Buckets_1427B68F0[index];
                int n = dest.count;
                Grow_1401EE690(&dest,1);
                dest.entries[n] = name;
            }
            name += strlen(name)+1;
            byte size = byte(ptr[3]);
            ptr = name;
            if (size!=255)
                ptr += size;
        }
    }
    g_Total_1427B6930 = g_Count_1427B68E8;
    reader->methods->ReadInt(reader,&g_Version_1427B692C,1,nullptr);
    g_State_1427B6928 = 4;
}
}
} // namespace src_m16

// --- Merged from zqwc_script_menu.cpp ---
namespace src_m17 {
// Weapons and combat: constructs and initializes a ScriptMenu panel.


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 5 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Panel
{
    struct Methods
    {
        void* slots[0x130 / 8];
        void (*Show)(Panel*, bool);
    }* methods;
};
struct ScriptMenu
{
    struct Methods
    {
        void* slots[0x8a0 / 8];
        void (*SetMovable)(ScriptMenu*, bool);
        void (*SetSizeable)(ScriptMenu*, bool);
        void (*SetCloseButton)(ScriptMenu*, bool);
        void* reserved;
        void (*SetTitleBar)(ScriptMenu*, bool);
    }* methods;
    byte pad[0x104 - 8];
    int scheme;
    byte flags;
    byte pad2[0x348 - 0x109];
    Panel* panels[5];
    byte pad3[0x39c - 0x370];
    byte options;
    byte pad4[0x3b8 - 0x39d];
    s64 invalid1;
    s64 reserved;
    s64 invalid2;
    byte pad5;
    bool active;
    volatile int state;
    void (*callback)();
    void* data;
    u64 size, count;
    int index, selected;
    void* extra;
};
struct Surface
{
    struct Methods
    {
        void* slots[0xd0 / 8];
        int (*GetScheme)(Surface*);
    }* methods;
};
extern "C" void Frame_Init_1404A3B70(ScriptMenu*, void*, const char*, bool, bool);
extern "C" void Keyboard_1402A1790();
extern "C" void Callback_140A23D60();
extern "C" void Invalidate_1404CDFD0(ScriptMenu*, bool);
extern "C" void Layout_1404A4D60(ScriptMenu*);
static bool g_Keyboard_1696F11D3;
extern "C" Surface* g_Surface_14D4DCFE8;
extern "C" ScriptMenu::Methods g_Methods_1414B2A70;
extern "C" const char* ClassName_140A23D50();
static bool g_MessagesRegistered_1696F11D1;
static bool g_AnimationsRegistered_1696F11D0;
static bool g_VariablesRegistered_1696F11D2;
}

// @decomp va=0x140a23da0 symbol=ScriptMenu_Init_140A23DA0 status=cleaned name=ScriptMenu_Init subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE ScriptMenu* ScriptMenu_Init_140A23DA0(ScriptMenu* self, void* parent, const char* name)
{
    Frame_Init_1404A3B70(self, parent, name, true, false);
    self->methods = &g_Methods_1414B2A70;
    if (!g_MessagesRegistered_1696F11D1)
    {
        g_MessagesRegistered_1696F11D1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Frame");
    }

    if (!g_AnimationsRegistered_1696F11D0)
    {
        g_AnimationsRegistered_1696F11D0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Frame");
    }

    if (!g_VariablesRegistered_1696F11D2)
    {
        g_VariablesRegistered_1696F11D2 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Frame");
    }

    Install(g_Keyboard_1696F11D3, "ScriptMenu", "TextboxConsoleKeyboard", Keyboard_1402A1790, "panel");
    Surface* surface = g_Surface_14D4DCFE8;
    self->active = false;
    self->callback = nullptr;
    self->data = nullptr;
    self->size = 0;
    self->count = 0;
    self->index = 0xffff;
    self->selected = -1;
    self->extra = nullptr;
    int scheme = surface->methods->GetScheme(surface);
    if (scheme != self->scheme)
    {
        self->scheme = scheme;
        _ReadWriteBarrier();
    }
    Invalidate_1404CDFD0(self, true);
    self->flags |= 8;
    self->options &= ~0x20;
    self->methods->SetMovable(self, false);
    self->methods->SetSizeable(self, false);
    self->methods->SetCloseButton(self, false);
    self->methods->SetTitleBar(self, false);
    Panel* panel = self->panels[3];
    self->options &= ~2;
    panel->methods->Show(panel, false);
    self->panels[0]->methods->Show(self->panels[0], false);
    self->panels[1]->methods->Show(self->panels[1], false);
    self->panels[4]->methods->Show(self->panels[4], false);
    self->panels[2]->methods->Show(self->panels[2], false);
    self->options &= ~1;
    Layout_1404A4D60(self);
    self->invalid1 = -1;
    self->invalid2 = -1;
    if (!self->callback)
        self->callback = Callback_140A23D60;
    self->state = 0;
    return self;
}
} // namespace src_m17

// --- Merged from zqwc_script_state.cpp ---
namespace src_m18 {
// Shared weapons: script binding applying a typed pair value.

using namespace ScriptBinding;

extern "C" SQTypeTag g_typeTag_1423A29D0;
extern "C" void ApplyPair_140FA4890(void*, void*);

// @decomp va=0x140fe3200 symbol=ScriptApplyPair_140FE3200 status=cleaned name=ScriptApplyPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyPair_140FE3200(VM* vm)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, &g_typeTag_1423A29D0);
    arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, &g_typeTag_1423A29D0);
    ApplyPair_140FA4890(instance, other);
    return Finish(vm, 0);
}
} // namespace src_m18

// --- Merged from zqwc_selected_names.cpp ---
namespace src_m19 {
// Shared weapons: pushes selected weapon mod names as a Squirrel array.

namespace
{
using ScriptNumeric::VM;

struct NameIndex
{
    s16 index;
    byte reserved[6];
};
struct NameTable
{
    byte prefix[0x2450];
    NameIndex names[(0x4550 - 0x2450) / sizeof(NameIndex)];
    u32 count;
};
struct NameSelection
{
    byte prefix[0x120c];
    u32 selected;
    byte reserved[0x1228 - 0x1210];
    NameTable* table;
};
extern "C" const char** g_modNames_165C4D1B8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Append_1410621F0(VM*, int);
}

// @decomp va=0x140fabf80 symbol=PushSelectedNames_140FABF80 status=cleaned name=PushSelectedNames subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int PushSelectedNames_140FABF80(NameSelection* selection, VM* vm)
{
    NewArray_141062040(vm, 0);
    NameTable* table = selection->table;
    if (table)
    {
        for (size_t i = 0; i < table->count; ++i)
        {
            NameTable* next = table;
            if (selection->selected & (1u << i))
            {
                PushString_141061A50(vm, g_modNames_165C4D1B8[table->names[i].index], -1);
                Append_1410621F0(vm, -2);
                next = selection->table;
            }
            table = next;
        }
    }
    return 1;
}
} // namespace src_m19

// --- Merged from zqwc_team_filter.cpp ---
namespace src_m20 {
// Weapons and combat: trace filter callback that rejects entities by team affiliation.

namespace
{
struct Filter
{
    byte reserved[0x10];
    void* context;
    byte* owner;
    int group;
    byte gap[4];
    byte* skip1;
    byte* skip2;
};
struct TeamList
{
    byte** teams;
    byte gap[16];
    int count;
};
struct EntityList
{
    struct Methods { void* pad[5]; byte* (*Get)(EntityList*, const u32&); }* methods;
};
struct Definition { byte pad[0xf90]; int type; byte tail[0x1ac8 - 0xf94]; };
using Test = bool(*)(byte*);
using ToEntity = byte*(*)(byte*);
}
extern "C" TeamList g_Teams_16447CB18;
extern "C" EntityList g_Entities_1421B3FA8;
extern "C" Definition* g_Definitions_16570C5C0;
extern "C" bool StandardFilter_1408ADFF0(byte*, void*, byte*, int, int);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte* Team(byte* entity)
{
    for (int i = 0; i < g_Teams_16447CB18.count; ++i)
        if (Field<int>(g_Teams_16447CB18.teams[i], 0xa14) == Field<int>(entity, 0x3f0))
            return g_Teams_16447CB18.teams[i];
    return nullptr;
}

static FORCEINLINE bool Check(byte* entity, int offset)
{
    return Field<Test*>(entity, 0)[offset / 8](entity);
}

// @decomp va=0x1409d0f40 symbol=TeamTraceFilter_1409D0F40 status=cleaned name=TeamTraceFilter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TeamTraceFilter_1409D0F40(Filter* self, byte* handle, int mask)
{
    if (!StandardFilter_1408ADFF0(handle, self->context, self->owner, mask, self->group))
        return false;
    if (handle == self->skip1 || handle == self->skip2)
        return false;
    u32 id = Field<u32>(handle, 8);
    byte* instance = g_Entities_1421B3FA8.methods->Get(&g_Entities_1421B3FA8, id);
    byte* entity = instance ? Field<ToEntity*>(instance, 0)[0x30 / 8](instance) : nullptr;
    byte* targetTeam = Team(entity);
    byte* ownerTeam = Team(self->owner);
    if (targetTeam != ownerTeam)
        return true;
    if (Field<int>(entity, 0x4dc) & 0x800)
        return false;
    if (Check(entity, 0x598))
    {
        int type = g_Definitions_16570C5C0[Field<int>(entity, 0x1a34)].type;
        if (type == 11 || type == 19)
            return true;
    }
    else if (!Check(entity, 0x4b8))
        return true;
    return Check(entity, 0x4c0) && !Check(self->owner, 0x4c0);
}
} // namespace src_m20

// --- Merged from zqwc_track_targets.cpp ---
namespace src_m21 {
// Shared weapons: SmartAmmo script bindings for setting and tracking targets.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void ApplyEntity_140FB9370(void*, void*, float);
extern "C" void ApplyEntity_140FBB260(void*, void*, float);

extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x141025be0 symbol=ScriptSetTarget_141025BE0 status=cleaned name=ScriptSetTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptSetTarget_141025BE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("SmartAmmo_Script_SetTarget: invalid target");
    else
        ApplyEntity_140FB9370(receiver, entity, value);
    return Finish(vm, 0);
}

// @decomp va=0x141025890 symbol=ScriptTrackEntity_141025890 status=cleaned name=ScriptTrackEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTrackEntity_141025890(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& second = vm->args[2];
    float value = second.type == 0x05000004 ? second.number : float(second.integer);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    if (!entity)
        Error_1408DDB70("SmartAmmo_TrackEntity(): no entity given.\n");
    else
        ApplyEntity_140FBB260(receiver, entity, value);
    return Finish(vm, 0);
}
} // namespace src_m21

// --- Merged from zqwc_turret_ctor.cpp ---
namespace src_m22 {
// Turret: constructs a client turret entity and allocates its tracking slot.

namespace
{
struct Vector { float x, y, z; };
struct Entry
{
    byte* entity;
    u16 prev, next;
};

struct TurretList
{
    Entry* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, free, count, allocated, last;

    FORCEINLINE bool Contains(u16 i) const
    {
        if (i >= capacity || i > last)
            return false;
        return nodes[i].prev != i;
    }

    FORCEINLINE void Append(u16 i, byte* entity)
    {
        if (i == 0xffff)
            return;
        if (Contains(i))
        {
            Entry* old = &nodes[i];
            if (old->prev != 0xffff)
                nodes[old->prev].next = old->next;
            else
                head = old->next;
            if (old->next != 0xffff)
                nodes[old->next].prev = old->prev;
            else
                tail = old->prev;
            old->prev = old->next = i;
            --count;
        }

        Entry* node = &nodes[i];
        node->next = 0xffff;
        u16 prev = tail;
        node->prev = tail;
        tail = i;
        if (prev == 0xffff)
            head = i;
        else
            nodes[prev].next = i;
        ++count;
        nodes[i].entity = entity;
    }
};

extern "C" TurretList g_Turrets_14233F328;
extern "C" u16 AllocateEntry_140A1E290(TurretList*);
extern "C" void BaseCtor_140602440(byte*);
extern "C" const Vector g_Default_167215070;
extern "C" byte g_VTable_1414B1000[], g_VTable_1414B1ED0[], g_VTable_1414AFE18[], g_VTable_1414ACE88[], g_VTable_1414AB2F8[];

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

// @decomp va=0x1409f9750 symbol=TurretCtor_1409F9750 status=cleaned name=TurretCtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* TurretCtor_1409F9750(byte* self)
{
    BaseCtor_140602440(self);
    Field<byte*>(self, 0) = g_VTable_1414B1000;
    Field<byte*>(self, 0x10) = g_VTable_1414B1ED0;
    Field<byte*>(self, 0x18) = g_VTable_1414AFE18;
    Field<byte*>(self, 0x20) = g_VTable_1414ACE88;
    Field<byte*>(self, 0x28) = g_VTable_1414AB2F8;
    Field<u64>(self, 0x1880) = 0;
    Field<int>(self, 0x1888) = 0;
    Field<u64>(self, 0x188c) = ~0ull;
    Field<u64>(self, 0x1894) = ~0ull;
    Field<int>(self, 0x189c) = 0;
    Field<Vector>(self, 0x18a0) = g_Default_167215070;
    self[0x780] = 1;
    Field<float>(self, 0x18ac) = FLT_MAX;
    Field<float>(self, 0x18b0) = FLT_MAX;
    self[0xff0] = 1;
    g_Turrets_14233F328.Append(AllocateEntry_140A1E290(&g_Turrets_14233F328), self);
    return self;
}
} // namespace src_m22

// --- Merged from zqwc_turret_settings.cpp ---
namespace src_m23 {
// Turret: client and server implementations for read turret settings.

namespace TurretKeyValues
{
struct KeyValues
{
    byte pad[3];
    byte nameLow;
    byte pad2[0x26];
    u16 nameHigh;
};

struct SymbolTable
{
    struct Methods
    {
        void* reserved[4];
        const char* (*Name)(SymbolTable*, int);
    }* methods;
};
struct Settings
{
    char name[80], yawPoseParameter[80], pitchPoseParameter[80];
    int makeSolid;
    float mouseSensitivityModifierX, mouseSensitivityModifierY;
    float joystickSensitivityModifierX, joystickSensitivityModifierY;
    int camera_fov;
    float camera_autoExposureMin, camera_autoExposureMax, camera_autoExposureRate;
    float camera_autoExposureCompensation;
    void* targetInfo;
    void* lcd;
    void* lcdStartup;
    float camera_lcdStartupTime;
};
extern "C" SymbolTable g_Symbols_141F105C0;
extern "C" char g_Key_16A3551E0[260];
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int ToUpper_1411BC5D8(int);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* String_140474AE0(KeyValues*, const char*, const char*);
extern "C" float Float_140474A20(KeyValues*, const char*, float);
extern "C" int Integer_1404748F0(KeyValues*, const char*, int);
extern "C" void* LoadUI_1405B9C50(const char*);
extern "C" void* LoadDisplay_1405B9BB0(const char*);

static FORCEINLINE KeyValues* Find(KeyValues* root, const char* name)
{
    g_Key_16A3551E0[0] = char(ToUpper_1411BC5D8(name[0]));
    Copy_1411BD6D0(g_Key_16A3551E0 + 1, name + 1, 259);
    g_Key_16A3551E0[259] = 0;
    return Find_1404744E0(root, g_Key_16A3551E0, false);
}

static FORCEINLINE void Read(KeyValues* root, const char* name, char (&dest)[80])
{
    if (KeyValues* key = Find(root, name))
    {
        const char* text = String_140474AE0(key, nullptr, "");
        Copy_1411BD6D0(dest, text, 80);
        dest[79] = 0;
    }
}
static FORCEINLINE void Read(KeyValues* root, const char* name, int& dest)
{
    if (KeyValues* key = Find(root, name))
        dest = Integer_1404748F0(key, nullptr, 0);
}
static FORCEINLINE void Read(KeyValues* root, const char* name, float& dest)
{
    if (KeyValues* key = Find(root, name))
        dest = Float_140474A20(key, nullptr, 0.f);
}

static FORCEINLINE void Load(Settings* settings, KeyValues* root)
{
    const char* name = root ? g_Symbols_141F105C0.methods->Name(&g_Symbols_141F105C0, (root->nameHigh << 8) | root->nameLow) : "";
    Copy_1411BD6D0(settings->name, name, 80);
    settings->name[79] = 0;
    Read(root, "yawPoseParameter", settings->yawPoseParameter);
    Read(root, "pitchPoseParameter", settings->pitchPoseParameter);
    Read(root, "makeSolid", settings->makeSolid);
    Read(root, "mouseSensitivityModifierX", settings->mouseSensitivityModifierX);
    Read(root, "mouseSensitivityModifierY", settings->mouseSensitivityModifierY);
    Read(root, "joystickSensitivityModifierX", settings->joystickSensitivityModifierX);
    Read(root, "joystickSensitivityModifierY", settings->joystickSensitivityModifierY);
    Read(root, "camera_fov", settings->camera_fov);
    Read(root, "camera_autoExposureMin", settings->camera_autoExposureMin);
    Read(root, "camera_autoExposureMax", settings->camera_autoExposureMax);
    Read(root, "camera_autoExposureRate", settings->camera_autoExposureRate);
    Read(root, "camera_autoExposureCompensation", settings->camera_autoExposureCompensation);
}

// @decomp va=0x1409fa0d0 symbol=ReadClientTurretSettings_1409FA0D0 status=cleaned name=ReadClientTurretSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadClientTurretSettings_1409FA0D0(Settings* settings, KeyValues* root)
{
    Load(settings, root);
    const char* info = String_140474AE0(root, "ui_targetinfo", "");
    settings->targetInfo = *info ? LoadUI_1405B9C50(info) : nullptr;
    const char* lcd = String_140474AE0(root, "camera_lcd", "");
    settings->lcd = !*lcd ? nullptr : LoadDisplay_1405B9BB0(lcd);
    const char* startup = String_140474AE0(root, "camera_lcdStartup", "");
    settings->lcdStartup = *startup ? LoadDisplay_1405B9BB0(startup) : nullptr;
    Read(root, "camera_lcdStartupTime", settings->camera_lcdStartupTime);
}

// @decomp va=0x140fbd980 symbol=ReadServerTurretSettings_140FBD980 status=cleaned name=ReadServerTurretSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadServerTurretSettings_140FBD980(Settings* settings, KeyValues* root)
{
    Load(settings, root);
}
}
} // namespace src_m23
