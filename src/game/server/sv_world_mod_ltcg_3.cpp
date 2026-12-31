// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "script_damage_info.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <new>

// --- Merged from zq2s_trace_ignore_list.cpp ---
namespace src_m0 {
namespace ScriptTraceList
{
using namespace ScriptBinding;
struct List
{
    void** data;
    u8 pad[0x98];
    s64 count;
};
struct Filter { u8 pad[0x28]; List ignored; };
extern "C" Value g_null_142348B20;
extern "C" SQTypeTag g_entityTag_1423A29D0;
extern "C" int Next_141065D70(VM*);
extern "C" void AddToTail_1408FE730(List*);
static FORCEINLINE void PushRef(VM* vm, const Value& value)
{
    u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot, value);
}
static FORCEINLINE void Pop(VM* vm, size_t count)
{
    do
    {
        u32 index = vm->top - 1;
        vm->top = index;
        Value& slot = vm->stack[index];
        u32 type = slot.type & 0x08000000u;
        slot.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
        {
            RefCounted* old = slot.object;
            slot.object = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.object = nullptr;
    } while (--count);
}
}
using namespace ScriptTraceList;

extern "C" __declspec(dllexport) void* KeepTraceCast(VM* vm, const Value* value, const SQTypeTag* tag)
{
    return CastType(vm, value, tag);
}

// @decomp va=0x140c48c30 symbol=AddIgnoredEntities_140C48C30 status=cleaned name=AddIgnoredEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AddIgnoredEntities_140C48C30(VM* vm, int index, Filter* filter)
{
    u32 top = vm->top;
    Value* stack = vm->stack;
    const Value& array = index >= 0 ? (vm->args - 1)[index] : stack[top + index];
    u64 address;
    _addcarry_u64(0, u64(top) * sizeof(Value), reinterpret_cast<u64>(stack), &address);
    Value& dest = *reinterpret_cast<Value*>(address);
    vm->top = top + 1;
    if (array.type & 0x08000000u)
        ++array.object->refs;
    ReplaceSlot(dest, array);
    PushRef(vm, g_null_142348B20);
    while (Next_141065D70(vm) >= 0)
    {
        Value arg = vm->stack[vm->top - 1];
        void* entity = CastType(vm, &arg, &g_entityTag_1423A29D0);
        if (!entity)
            return false;
        s64 pos = filter->ignored.count;
        AddToTail_1408FE730(&filter->ignored);
        filter->ignored.data[pos] = entity;
        Pop(vm, 2);
    }
    Pop(vm, 2);
    return true;
}
} // namespace src_m0

// --- Merged from zq2s_transform_local.cpp ---
namespace src_m1 {
namespace ParentTransform
{
struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float m[3][4]; };
struct Entry { byte* entity; u32 serial; byte reserved[36]; };

extern Entry slots_14241F1A8[];

// Conversion callee stubs for link-time register allocation.
static DECOMP_NOINLINE void QuaternionMatrix_14042E410(const Quaternion& src, Matrix& out)
{
    out.m[0][0] = src.x;
}
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const Matrix& src, Vector& out)
{
    out.x = src.m[0][0];
}

extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern void AngleQuaternion_14042EB10(const Vector&, Quaternion&);
extern Matrix* ParentToWorld_140D01240(byte*, Matrix*);
extern void CalcAbsPosition_140D00790(byte*);
extern void Invert_14042B730(const Matrix&, Matrix&);

static FORCEINLINE void Copy(Matrix& out, const Matrix& in)
{
    _mm_storeu_ps(out.m[0], _mm_loadu_ps(in.m[0]));
    _mm_storeu_ps(out.m[1], _mm_loadu_ps(in.m[1]));
    _mm_storeu_ps(out.m[2], _mm_loadu_ps(in.m[2]));
}

static FORCEINLINE void Transform(byte* entity, Matrix& temp)
{
    u32 parent = *reinterpret_cast<u32*>(entity + 0x310);
    if (parent != ~0u)
    {
        Entry* slots = slots_14241F1A8;
        u64 index;
        _addcarry_u64(0, u16(parent), 0, &index);
        Entry& e = slots[index];
        if (e.serial == (parent >> 16) && e.entity)
            return Copy(temp, *ParentToWorld_140D01240(entity, &temp));
    }
    if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    Copy(temp, *reinterpret_cast<Matrix*>(entity + 0x400));
}

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}
using namespace ParentTransform;

// @decomp va=0x140e395d0 symbol=TransformToLocal_140E395D0 status=cleaned name=TransformToLocal subsys=server_and_world
extern "C" DECOMP_NOINLINE void TransformToLocal_140E395D0(byte* entity, Vector& origin, Quaternion& rotation)
{
    if (!entity)
        return;
    Vector temp;
    Vector& __restrict angles = temp;
    Matrix output, parent, local;
    QuaternionMatrix_14042E410(rotation, output);
    MatrixAngles_14042AAA0(output, angles);
    u64 first;
    _addcarry_u64(0, u64(&angles), 0, &first);
    AngleMatrix_14042CFC0(*reinterpret_cast<Vector*>(first), local);
    local.m[0][3] = origin.x;
    local.m[1][3] = origin.y;
    local.m[2][3] = origin.z;
    Transform(entity, parent);
    Invert_14042B730(parent, output);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(output.m[0]);
    __m128 j = LoadRow(output.m[1]);
    __m128 k = LoadRow(output.m[2]);
    __m128 a = LoadRow(local.m[0]);
    __m128 b = LoadRow(local.m[1]);
    __m128 c = LoadRow(local.m[2]);
    _mm_storeu_ps(output.m[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(output.m[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(output.m[2], MultiplyRow(k, a, b, c, mask));
    origin.x = output.m[0][3];
    origin.y = output.m[1][3];
    origin.z = output.m[2][3];
    MatrixAngles_14042AAA0(output, angles);
    u64 second;
    _addcarry_u64(0, u64(&angles), 0, &second);
    AngleQuaternion_14042EB10(*reinterpret_cast<Vector*>(second), rotation);
}

extern "C" __declspec(dllexport) void KeepTransformMath(Quaternion& quat, Matrix& mat, Vector& angles)
{
    QuaternionMatrix_14042E410(quat, mat);
    MatrixAngles_14042AAA0(mat, angles);
    AngleMatrix_14042CFC0(angles, mat);
    AngleQuaternion_14042EB10(angles, quat);
}
} // namespace src_m1

// --- Merged from zq2s_transform_world.cpp ---
namespace src_m2 {
namespace WorldTransform
{
struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float m[3][4]; };
struct Entry { byte* entity; u32 serial; byte reserved[36]; };

extern Entry slots_14241F1A8[];

// Conversion callee stubs for link-time register allocation.
static DECOMP_NOINLINE void QuaternionMatrix_14042E410(const Quaternion& src, Matrix& out)
{
    out.m[0][0] = src.x;
}
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const Matrix& src, Vector& out)
{
    out.x = src.m[0][0];
}

extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern void AngleQuaternion_14042EB10(const Vector&, Quaternion&);
extern Matrix* ParentToWorld_140D01240(byte*, Matrix*);
extern void CalcAbsPosition_140D00790(byte*);

static FORCEINLINE void Copy(Matrix& out, const Matrix& in)
{
    _mm_storeu_ps(out.m[0], _mm_loadu_ps(in.m[0]));
    _mm_storeu_ps(out.m[1], _mm_loadu_ps(in.m[1]));
    _mm_storeu_ps(out.m[2], _mm_loadu_ps(in.m[2]));
}

static FORCEINLINE void Transform(byte* entity, Matrix& temp, Matrix& result)
{
    u32 parent = *reinterpret_cast<u32*>(entity + 0x310);
    if (parent != ~0u)
    {
        Entry* slots = slots_14241F1A8;
        u64 index;
        _addcarry_u64(0, u16(parent), 0, &index);
        Entry& e = slots[index];
        if (e.serial == (parent >> 16) && e.entity)
            return Copy(result, *ParentToWorld_140D01240(entity, &temp));
    }
    if (byte(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    Copy(result, *reinterpret_cast<Matrix*>(entity + 0x400));
}

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

}
using namespace WorldTransform;

// @decomp va=0x140e39390 symbol=TransformToWorld_140E39390 status=cleaned name=TransformToWorld subsys=server_and_world
extern "C" DECOMP_NOINLINE void TransformToWorld_140E39390(byte* entity, Vector& origin, Quaternion& rotation)
{
    if (!entity)
        return;
    Vector temp;
    Vector& __restrict angles = temp;
    Matrix output, parent, scratch;
    Matrix& local = output;
    QuaternionMatrix_14042E410(rotation, output);
    MatrixAngles_14042AAA0(output, angles);
    u64 first;
    _addcarry_u64(0, u64(&angles), 0, &first);
    AngleMatrix_14042CFC0(*reinterpret_cast<Vector*>(first), local);
    local.m[0][3] = origin.x;
    local.m[1][3] = origin.y;
    local.m[2][3] = origin.z;
    Transform(entity, scratch, parent);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(parent.m[0]);
    __m128 j = LoadRow(parent.m[1]);
    __m128 k = LoadRow(parent.m[2]);
    __m128 a = LoadRow(local.m[0]);
    __m128 b = LoadRow(local.m[1]);
    __m128 c = LoadRow(local.m[2]);
    _mm_storeu_ps(output.m[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(output.m[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(output.m[2], MultiplyRow(k, a, b, c, mask));
    origin.x = output.m[0][3];
    origin.y = output.m[1][3];
    origin.z = output.m[2][3];
    MatrixAngles_14042AAA0(output, angles);
    u64 second;
    _addcarry_u64(0, u64(&angles), 0, &second);
    AngleQuaternion_14042EB10(*reinterpret_cast<Vector*>(second), rotation);
}

extern "C" __declspec(dllexport) void KeepWorldTransformMath(Quaternion& quat, Matrix& mat, Vector& angles)
{
    QuaternionMatrix_14042E410(quat, mat);
    MatrixAngles_14042AAA0(mat, angles);
    AngleMatrix_14042CFC0(angles, mat);
    AngleQuaternion_14042EB10(angles, quat);
}
} // namespace src_m2

// --- Merged from zq2s_trigger_keys.cpp ---
namespace src_m3 {
namespace TriggerKeys
{

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern int ToInt_1411ADD80(const char*);
extern double ToDouble_1411B2F0C(const char*);
extern byte strings_1657893A8[];
extern const char* Intern_14047BDA0(void*, const char*);
extern bool ParseFilter_140E240E0(void*, void*, const char*, const char*);
static DECOMP_NOINLINE bool TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val, s32 unused5)
{
    (void)unused5;
    return ParseFilter_140E240E0(sub, pFlag, key, val);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool KeepTriggerFilter(void* s, void* f, const char* k, const char* v, s32 u5)
{
    return TriggerFilterKeyValue_140E240E0(s, f, k, v, u5);
}

extern bool BaseKeyValue_140B5B2E0(byte*, const char*, const char*);
}
using namespace TriggerKeys;

// @decomp va=0x140e27040 symbol=TriggerKeyValue_140E27040 status=cleaned name=TriggerKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TriggerKeyValue_140E27040(byte* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "triggerFilterUseNew"))
    {
        self[0xca9] = ToInt_1411ADD80(value) != 0;
    }
    else
    {
        using Setup = void (*)(byte*, byte*);
        (*reinterpret_cast<Setup**>(self))[284](self, self + 0xcb0);
        if (TriggerFilterKeyValue_140E240E0(self + 0xcb0, self + 0xcaa, key, value, 0))
            return true;

        if (!Compare_140466D30(key, "lip"))
        {
            *reinterpret_cast<float*>(self + 0xb1c) = float(ToDouble_1411B2F0C(value));
        }
        else if (!Compare_140466D30(key, "wait"))
        {
            *reinterpret_cast<float*>(self + 0xb18) = float(ToDouble_1411B2F0C(value));
        }
        else if (!Compare_140466D30(key, "master"))
        {
            const char* master = value && *value ? Intern_14047BDA0(strings_1657893A8, value) : nullptr;
            *reinterpret_cast<const char**>(self + 0xb88) = master && *master ? master : nullptr;
        }
        else if (!Compare_140466D30(key, "distance"))
        {
            *reinterpret_cast<float*>(self + 0xb14) = float(ToDouble_1411B2F0C(value));
        }
        else
            return BaseKeyValue_140B5B2E0(self, key, value);
    }
    return true;
}
} // namespace src_m3

// --- Merged from zq2s_weapon_data.cpp ---
namespace src_m4 {
namespace
{
struct WeaponData
{
    u16 index;
};

struct Key
{
    const char* name;
    WeaponData* data;
};

struct Node
{
    u16 left, right, parent, tag;
    Key key;

    FORCEINLINE explicit Node(u16 parentIndex) : parent(parentIndex)
    {
        left = 0xffff;
        right = 0xffff;
        tag = 0;
    }
};

extern "C"
{
    extern bool (*g_Less_142391230)(const Key*, const Key*);
    extern Node* g_Nodes_142391238;
    extern u16 g_Root_142391250, g_Count_142391252;

    WeaponData* AllocateWeaponData_140C72BC0();
    const char* CopyWeaponName_1401B3310(const char*);
    u16 AllocTreeNode_140C913A0();
    void BalanceTree_140C922B0(void*, u16);
}

static DECOMP_NOINLINE Node* TreeLinks_140C915A0(void*, u16 index)
{
    struct Sentinel
    {
        u16 left, right, parent, color;

        Sentinel()
        {
            _ReadWriteBarrier();
            left = 0xffff;
            right = 0xffff;
            parent = 0xffff;
            color = 1;
        }
    };
    static Sentinel nil;
    return index == 0xffff ? reinterpret_cast<Node*>(&nil) : &g_Nodes_142391238[index];
}

static DECOMP_NOINLINE void BalanceWeaponTree_140C922B0(void*, u16 index)
{
    BalanceTree_140C922B0(nullptr, index);
}
}

// @decomp va=0x140c72d90 symbol=FindOrAddWeaponData_140C72D90 status=cleaned name=FindOrAddWeaponData subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindOrAddWeaponData_140C72D90(const char* name)
{
    constexpr u16 invalid = 0xffff;
    Key key;
    if (name)
    {
        key.name = name;
        auto index = g_Root_142391250;
        if (index != invalid)
        {
            do
            {
                if (g_Less_142391230(&key, &g_Nodes_142391238[index].key))
                {
                    index = TreeLinks_140C915A0(nullptr, index)->left;
                    continue;
                }
                if (!g_Less_142391230(&g_Nodes_142391238[index].key, &key))
                    break;
                index = TreeLinks_140C915A0(nullptr, index)->right;
            } while (index != invalid);
            if (index != invalid)
                return index;
        }
    }

    auto* data = AllocateWeaponData_140C72BC0();
    key.name = CopyWeaponName_1401B3310(name);
    key.data = data;
    auto index = g_Root_142391250;
    u16 parent = invalid;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_142391230(&key, &g_Nodes_142391238[index].key))
        {
            left = true;
            index = TreeLinks_140C915A0(nullptr, index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_140C915A0(nullptr, index)->right;
        }
    }

    const u16 added = AllocTreeNode_140C913A0();
    new (&g_Nodes_142391238[added]) Node(parent);
    _ReadWriteBarrier();
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_142391238)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_142391250 = added;

    BalanceWeaponTree_140C922B0(nullptr, added);
    Node& stored = static_cast<Node* volatile&>(g_Nodes_142391238)[added];
    auto nameCopy = static_cast<volatile Key&>(key).name;
    ++g_Count_142391252;
    stored.key.name = nameCopy;
    stored.key.data = static_cast<volatile Key&>(key).data;
    data->index = added;
    return added;
}
} // namespace src_m4

// --- Merged from zqnt_breakkeys.cpp ---
namespace src_m5 {
namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);

static FORCEINLINE const char* Intern(const char* value)
{
    const char* text = value && *value ? Intern_14047BDA0(g_StringPool_1657893A8, value) : nullptr;
    return text && *text ? text : nullptr;
}

struct Breakable
{
    byte reserved[0xb18];
    unsigned material;
    byte pad[0xb40 - 0xb1c];
    const char* gibModel;
    const char* spawnObject;
    byte gap[16];
    const char* propData;
};
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" bool BaseKeyValue_140B5B2E0(Breakable*, const char*, const char*);
static const char* const g_SpawnObjects_14131B690[] =
{
    nullptr,
    "item_ammo_pistol",
    "item_ammo_pistol_large",
    "item_ammo_smg1",
    "item_ammo_smg1_large",
    "item_ammo_ar2",
    "item_ammo_ar2_large",
    "item_box_buckshot",
    "item_flare_round",
    "item_box_flare_rounds",
    "item_rpg_round",
    "unused (item_smg1_grenade) 13",
    "item_box_sniper_rounds",
    "unused (?) 15",
    "weapon_stunstick",
    "unused (weapon_ar1) 17",
    "weapon_ar2",
    "unused (?) 19",
    "weapon_rpg",
    "weapon_smg1",
    "unused (weapon_smg2) 22",
    "unused (weapon_slam) 23",
    "weapon_shotgun",
    "unused (weapon_molotov) 25",
    "item_dynamic_resupply"
};
static const char* const g_PropData_14131B790[] =
{
    nullptr,
    "Wooden.Tiny",
    "Wooden.Small",
    "Wooden.Medium",
    "Wooden.Large",
    "Wooden.Huge",
    "Metal.Small",
    "Metal.Medium",
    "Metal.Large",
    "Cardboard.Small",
    "Cardboard.Medium",
    "Cardboard.Large",
    "Stone.Small",
    "Stone.Medium",
    "Stone.Large",
    "Stone.Huge",
    "Glass.Small",
    "Plastic.Small",
    "Plastic.Medium",
    "Plastic.Large",
    "Pottery.Small",
    "Pottery.Medium",
    "Pottery.Large",
    "Pottery.Huge",
    "Glass.Window"
};
}

// @decomp va=0x140d4b230 symbol=BreakableKeyValue_140D4B230 status=cleaned name=BreakableKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool BreakableKeyValue_140D4B230(Breakable* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "material"))
    {
        unsigned material = ParseInt_1411ADD80(value);
        self->material = material <= 10 ? material : 1;
    }
    else if (!Compare_140466D30(key, "deadmodel") || !Compare_140466D30(key, "shards"))
        return true;
    else if (!Compare_140466D30(key, "gibmodel"))
        self->gibModel = Intern(value);
    else if (!Compare_140466D30(key, "spawnobject"))
    {
        unsigned id = ParseInt_1411ADD80(value);
        if (id > 0 && id < 25)
        {
            const char* name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_SpawnObjects_14131B690[id])));
            self->spawnObject = name && *name ? name : nullptr;
        }
    }
    else if (!Compare_140466D30(key, "propdata"))
    {
        unsigned id = ParseInt_1411ADD80(value);
        if (id > 0 && id < 25)
        {
            const char* name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_PropData_14131B790[id])));
            self->propData = name && *name ? name : nullptr;
        }
    }
    else if (Compare_140466D30(key, "lip"))
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
} // namespace src_m5

// --- Merged from zqnt_clearinv.cpp ---
namespace src_m6 {
namespace ClearInventory
{
struct Entity
{
    void** methods;
    byte head[0x58 - 8];
    short networkIndex;
    byte body[0x1688 - 0x5a];
    void** inventoryMethods;
    unsigned held[9];
    unsigned stowed[6];
    byte inventoryGap[12];
    byte slots[2];
    byte gap[0x17fc - 0x16da];
    int inventoryMode;
};
struct Slot { Entity* entity; unsigned serial; byte pad[36]; };
struct NetworkBits { byte pad[0x40]; short dirty[]; };
struct Network { byte pad[0x78]; NetworkBits* bits; };
extern "C" Slot slots_14241F1A8[];
extern "C" Network* network_14D4EC368;
extern "C" void ClearWeaponOwner_140E37010(void*);
extern "C" void ClearSlot_140CDFA00(Entity*, int);
extern "C" void ClearInventoryState_140CD5600(Entity*);
extern "C" void FinishInventoryClear_140CF7B80(Entity*);

static FORCEINLINE void ClearWeapon(Entity* entity, unsigned current, long long index, bool held)
{
    if (current != ~0u)
    {
        const Slot& slot = slots_14241F1A8[static_cast<unsigned short>(current)];
        unsigned slotSerial = slot.serial;
        unsigned serial = current >> 16;
        if (slotSerial == serial)
        {
            Entity* weapon = slot.entity;
            if (weapon)
            {
                unsigned checkedSerial;
                _addcarry_u32(0, 0, serial, &checkedSerial);
                if (slotSerial == checkedSerial)
                {
                    u64 checkedWeapon;
                    _addcarry_u64(0, 0, reinterpret_cast<u64>(weapon), &checkedWeapon);
                    if (checkedWeapon)
                        ClearWeaponOwner_140E37010(reinterpret_cast<byte*>(checkedWeapon) + 0x40);
                }
                auto& handle = (held ? entity->held : entity->stowed)[index];
                if (handle != ~0u)
                {
                    reinterpret_cast<void (*)(void*, unsigned*)>(entity->inventoryMethods[0])(&entity->inventoryMethods, &handle);
                    handle = ~0u;
                }
            }
        }
    }
}
}
using namespace ClearInventory;

// @decomp va=0x140cd5400 symbol=ClearInventory_140CD5400 status=cleaned name=ClearInventory::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearInventory_140CD5400(Entity* entity)
{
    size_t i = 0;
    unsigned char empty = 0xff;
    volatile unsigned char expected = empty;
    for (; i < 2; ++i)
    {
        reinterpret_cast<void (*)(Entity*, int, int)>(entity->methods[0xa40 / 8])(entity, static_cast<int>(i), 0);
        auto& slot = entity->slots[static_cast<int>(i)];
        if (slot != empty)
        {
            short index = entity->networkIndex;
            if (index != -1)
            {
                _InterlockedOr16(&network_14D4EC368->bits->dirty[index], 0x200);
                empty = expected;
            }
            slot = 0xff;
        }
    }
    for (long long i = 0; i < 9; ++i)
        ClearWeapon(entity, entity->held[static_cast<int>(i)], static_cast<int>(i), true);
    for (long long i = 0; i < 6; ++i)
        ClearWeapon(entity, entity->stowed[static_cast<int>(i)], static_cast<int>(i), false);
    reinterpret_cast<void (*)(Entity*, int)>(entity->methods[0x98 / 8])(entity, 0);
    if (entity->inventoryMode == 2)
        reinterpret_cast<void (*)(Entity*)>(entity->methods[0xbe0 / 8])(entity);
    else if (entity->inventoryMode == 3)
        reinterpret_cast<void (*)(Entity*)>(entity->methods[0xbe8 / 8])(entity);
    for (long long i = 0; i < 2; ++i)
        ClearSlot_140CDFA00(entity, static_cast<int>(i));
    ClearInventoryState_140CD5600(entity);
    FinishInventoryClear_140CF7B80(entity);
}
} // namespace src_m6

// --- Merged from zqnt_endtouch.cpp ---
namespace src_m7 {
namespace EndTouchSignals
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace EndTouchSignals;


namespace EndTouchSignals
{
struct Slot { Entity* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[value & 0xffff];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector
{
    Handle* data;
    s64 capacity, grow;
    int count;
    void Remove(int i);
};
struct Entity
{
    void** methods;
    Handle handle;
    byte pad[0xbe8 - 12];
    Output endTouch;
    byte gap[0x78];
    Vector touching;
    byte reserved[32];
    int callback;
};

struct Argument { void* object; unsigned unused, type; };
extern void* vm_14D4EA680;
extern int Find_140C7C040(Vector*, const Handle&);
extern void* Move_14119E100(void*, const void*, size_t);
extern void* GetInstance_140B5EB70(Entity*);
extern void Run_141055BF0(void*, void*, Argument*, int, void*, void*);

FORCEINLINE void Vector::Remove(int i)
{
    s64 tail = count - i - 1;
    if (tail > 0)
        Move_14119E100(data+i, data+(i+1), tail*sizeof(Handle));
    --count;
}

static DECOMP_NOINLINE void Call_1407A7F10(void* vm, void* hook, void*, void*, void* context, void* a, void* b)
{
    Argument args[2];
    args[0].object = a;
    args[0].type = 0x230000;
    args[1].object = b;
    args[1].type = 0x230000;
    Run_141055BF0(vm, hook, args, 2, context, nullptr);
}

__declspec(dllexport) void RunTouchCallback(void* vm, void* hook, void* context, void* a, void* b)
{
    Call_1407A7F10(vm, hook, nullptr, nullptr, context, a, b);
}
}

// @decomp va=0x140e27840 symbol=TriggerEndTouch_140E27840 status=cleaned name=TriggerEndTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerEndTouch_140E27840(Entity* self, Entity* other)
{
    if (Find_140C7C040(&self->touching, Handle{other ? other->handle.value : ~0u}) == -1)
        return;
    int pos = Find_140C7C040(&self->touching, Handle{other ? other->handle.value : ~0u});
    if (pos != -1)
        self->touching.Remove(pos);

    Variant value;
    Fire_140D0D140(&self->endTouch, value, other, self, 0.0f);
    using IsPlayer = bool (*)(Entity*);
    if (self->callback != 0x1000001 && reinterpret_cast<IsPlayer>(other->methods[114])(other))
        Call_1407A7F10(vm_14D4EA680, &self->callback, nullptr, nullptr, nullptr,
                       GetInstance_140B5EB70(self), GetInstance_140B5EB70(other));

    bool any = false;
    for (int i = self->touching.count - 1; i >= 0; --i)
    {
        unsigned value = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->touching.data[i].value));
        if (Handle{value}.Get())
            any = true;
        else
            self->touching.Remove(i);
    }
    if (!any)
    {
        using EndTouchAll = void (*)(Entity*, Entity*);
        reinterpret_cast<EndTouchAll>(self->methods[283])(self, other);
    }
}
} // namespace src_m7

namespace ScriptDamageBinding
{
using namespace ScriptBinding;
using namespace ScriptDamage;

extern "C" void SQ_PushString(VM*, const char*, int);

namespace
{
static FORCEINLINE const char* WeaponName(const DamageSource* source)
{
    if (source)
    {
        const u16 index = source->weaponIndex;
        if (index == Server_GetInvalidId_140C73030())
            return nullptr;
        const char* data = g_Weapons_142391238[index].data;
        if (data)
            return data + 6;
    }
    return nullptr;
}
}

// @decomp va=0x140bc4d50 symbol=SQ_GetDamageWeaponName status=cleaned name=SQ_GetDamageWeaponName subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_GetDamageWeaponName(VM* vm)
{
    Value arg = vm->args[1];
    const auto* tag = reinterpret_cast<const SQTypeTag*>(&g_ScriptDamageInfoType_142348D70);
    ScriptDamageInfo* info;
    if (arg.type == 0x1000001u ||
        !(info = static_cast<ScriptDamageInfo*>(CastType(vm, &arg, tag))))
    {
        DevWarning_1408DDB70("first parameter is not a ScriptDamageInfo object");
        SQ_PushString(vm, nullptr, -1);
    }
    else
    {
        SQ_PushString(vm, WeaponName(info->source), -1);
    }
    return Finish(vm, 1);
}
}
