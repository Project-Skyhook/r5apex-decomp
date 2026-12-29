// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"
#include <intrin.h>
#include "mathlib/vector.h"
#include <cstring>
#include <xmmintrin.h>

// --- Merged from wc1_append_indexed_pointer.cpp ---
namespace src_u0 {
// Source Engine game/shared: ScriptMenu::AppendIndexedPointer implementation.

namespace
{
struct PointerArray
{
    void** data;
    s64 capacity;
    s64 growth;
    s32 size;
};
struct Record
{
    byte reserved[0x28];
    PointerArray* pointers;
};
struct RecordIndex
{
    byte reserved[0x3e0];
    Record* records;
};

extern "C" void GrowPointerArray_14029F440(PointerArray*);
}

// @decomp va=0x140a24870 symbol=AppendIndexedPointer_140A24870 status=cleaned name=ScriptMenu::AppendIndexedPointer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AppendIndexedPointer_140A24870(RecordIndex* owner, u16 index, void* value)
{
    PointerArray* pointers = owner->records[index].pointers;
    s32 offset = pointers->size;
    GrowPointerArray_14029F440(pointers);
    pointers->data[offset] = value;
}
} // namespace src_u0

// --- Merged from wc1_find_indexed_pointers.cpp ---
namespace src_u1 {
// Source Engine game/shared: ScriptMenu::FindIndexedPointers implementation.

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;
struct PointerArray
{
    void** data;
    s64 capacity;
    s64 growth;
    s32 size;
};
struct String
{
    char* text;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Table
{
    byte reserved[0x3d8];
    Tree keys;
};
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void SetString_14047FA30(String*, const char*, size_t);
extern "C" u16 FindTreeString_140A24B80(Tree*, const String*);
}

// @decomp va=0x140a24a90 symbol=FindIndexedPointers_140A24A90 status=cleaned name=ScriptMenu::FindIndexedPointers subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int FindIndexedPointers_140A24A90(Table* table, const char* name, void*** result)
{
    String key;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key), _mm_setzero_si128());
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.growth), _mm_castps_si128(_mm_setzero_ps()));
    SetString_14047FA30(&key, name, name ? strlen(name) + 1 : 0);
    u16 index = FindTreeString_140A24B80(&table->keys, &key);
    int count = 0;
    if (index == 0xffffu)
        *result = nullptr;
    else
    {
        *result = (*reinterpret_cast<PointerArray**>(table->keys.m_pElements[index].m_pad + 0x20))->data;
        count = (*reinterpret_cast<PointerArray**>(table->keys.m_pElements[index].m_pad + 0x20))->size;
    }

    if (key.growth >= 0)
    {
        char* text = key.text;
        if (text)
        {
            Allocator* allocator = g_MemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_MemAlloc_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, text);
        }
    }
    return count;
}
} // namespace src_u1

// --- Merged from wc1_model_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: C_WeaponX::GetWeaponModel implementation.

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

struct Setting
{
    bool useWeapon;
    byte pad[255];
};
struct Data
{
    byte reserved[0x581d8];
    Setting settings[1];
};
struct Entity
{
    struct Methods
    {
        void* slots[19];
        int (*GetModel)(Entity*);
        void* slots2[131];
        bool (*IsPlayer)(Entity*);
        void* slots3[18];
        Entity* (*AsPlayer)(Entity*);
    }* methods;
    byte reserved[0x1300 - 8];
    unsigned owner;
    byte pad[0x1430 - 0x1304];
    int model;
    int config;
    byte pad2[0x16b8 - 0x1438];
    Data* data;
    byte pad3[0x2806 - 0x16c0];
    u16 flags;
    byte pad4[0x29c4 - 0x2808];
    int models[4];
    int defaultModel;
    byte pad5[0x3a92 - 0x29d8];
    bool firstPerson;
};
extern "C" bool IsThirdPerson_140674A50(Entity*);
extern "C" Entity* ViewModel_140678300(Entity*, Entity*);

static FORCEINLINE Entity* ViewModel(Entity* weapon)
{
    Entity* owner = Resolve(weapon->owner);
    Entity* player = owner ? owner->methods->AsPlayer(owner) : nullptr;
    if (player && player->methods->IsPlayer(player) && player->firstPerson && !IsThirdPerson_140674A50(player))
        return ViewModel_140678300(player, weapon);
    return nullptr;
}

static FORCEINLINE bool UseWeapon(Entity* weapon)
{
    return (weapon->config >= 0 && weapon->data->settings[weapon->config].useWeapon) || weapon->flags;
}
}

// @decomp va=0x140a357d0 symbol=GetWeaponModel_140A357D0 status=cleaned name=C_WeaponX::GetWeaponModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetWeaponModel_140A357D0(Entity* weapon)
{
    Entity* view = ViewModel(weapon);
    if (view)
        return view->methods->GetModel(view);
    if (UseWeapon(weapon))
        return weapon->models[weapon->model];
    return weapon->defaultModel;
}
} // namespace src_u2

// --- Merged from wc1_play_particle_effect_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: PlayWeaponParticleEffect implementation.

namespace
{
struct Weapon;
extern "C" __declspec(noalias) bool LookupWorldAttachment_140A00410(Weapon*, const char*, bool, int*);
extern "C" __declspec(noalias) bool LookupViewAttachment_140A00800(Weapon*, const char*, int*);
extern "C" bool PlayWeaponParticleEffectOnIdx_140A00B50(Weapon*, const char*, const char*, int, int, int, bool, bool, int);
}

// @decomp va=0x140a00a20 symbol=PlayWeaponParticleEffect_140A00A20 status=cleaned name=PlayWeaponParticleEffect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayWeaponParticleEffect_140A00A20(Weapon* weapon,
    const char* view, const char* world, const char* attachment, bool useOwner, bool persistent, int flags, int id)
{
    bool hasView = view && *view;
    bool hasWorld = world && *world;
    int worldIndex = -1;
    int viewIndex = -1;
    if (hasWorld && !LookupWorldAttachment_140A00410(weapon, attachment, useOwner, &worldIndex))
        world = nullptr;
    if (hasView && !LookupViewAttachment_140A00800(weapon, attachment, &viewIndex))
        view = nullptr;
    if (!world && !view)
        return false;
    return PlayWeaponParticleEffectOnIdx_140A00B50(weapon, view, world, viewIndex, worldIndex, flags, false, persistent, id);
}
} // namespace src_u3

// --- Merged from wc1_projectile_velocity_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: C_Projectile::ProjectileVelocity implementation.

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
        void* pad[206];
        float (*GetGravity)(Projectile*);
    }* methods;
    byte pad[0x140 - 8];
    Vector velocity;
    byte pad2[0x452 - 0x14c];
    byte moveType;
    byte pad3[0x1794 - 0x453];
    float drag;
    byte pad4[0x2490 - 0x1798];
    bool useDrag;
    byte pad5[0x24b8 - 0x2491];
    void* trajectory;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140620060(Projectile*);
extern "C" Vector* GetVelocity_1409E5110(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x1409e4bc0 symbol=ProjectileVelocity_1409E4BC0 status=cleaned name=C_Projectile::ProjectileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_1409E4BC0(Projectile* self, Vector* __restrict result, float time, float dt)
{
    UpdateVelocity_140620060(self);
    new (result) Vector(self->velocity);
    if (self->trajectory)
    {
        Vector tmp;
        *result = *GetVelocity_1409E5110(self, &tmp, time, dt);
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
} // namespace src_u4

// --- Merged from wc1_record_array.cpp ---
namespace src_u5 {
// Source Engine game/shared: ClearRecordArray implementation.

namespace
{
struct KeyValues;
struct Record
{
    byte reserved[0x1ac0];
    KeyValues* values;
};
struct RecordArray
{
    Record* data;
    s64 capacity;
    s64 growSize;
    s32 size;
};
struct KeyValuesAllocator;
struct KeyValuesAllocatorTable
{
    void* reserved[2];
    void (*release)(KeyValuesAllocator*, KeyValues*);
};
struct KeyValuesAllocator
{
    KeyValuesAllocatorTable* table;
};

extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" KeyValuesAllocator g_KeyValuesAllocator_141F105C0;
}

// @decomp va=0x140a1d9c0 symbol=ClearRecordArray_140A1D9C0 status=cleaned name=ClearRecordArray subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearRecordArray_140A1D9C0(RecordArray* array)
{
    for (s64 index = array->size - 1; index >= 0; --index)
    {
        Record& record = array->data[index];
        KeyValues* values = record.values;
        if (values)
        {
            DestroyKeyValues_140473210(values);
            g_KeyValuesAllocator_141F105C0.table->release(&g_KeyValuesAllocator_141F105C0, values);
            record.values = nullptr;
        }
    }
    array->size = 0;
}
} // namespace src_u5

// --- Merged from wc1_script_applies.cpp ---
namespace src_u6 {
// Source Engine game/shared: ScriptStringIndexInstance, ScriptInstanceVector, and ScriptInstanceVectorPair helpers.

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_141F30CF0;
extern "C" void ApplyStringIndexInstance_14097E680(void*, const char*, int, void*);
extern "C" void ApplyInstanceVector_1409DFB40(void*, void*, const void*);
extern "C" void ApplyInstanceVectorPair_140983D40(void*, void*, const void*, float, float);
extern "C" void ApplyInstanceVectorPair_140983CB0(void*, void*, const void*, float, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}

template<class Method>
FORCEINLINE int ApplyVectorWithNumbers(VM* vm, Method method)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    float second = ReadFloat(stack[4]);
    float first = ReadFloat(stack[3]);
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    method(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4, first, second);
    return Finish(vm, 0);
}
}

// @decomp va=0x1409c2c50 symbol=ScriptStringIndexInstance_1409C2C50 status=cleaned name=ScriptStringIndexInstance subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptStringIndexInstance_1409C2C50(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value argument = vm->args[3];
    void* instance = SQ_GetInstance_141056980(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    Value* stack = vm->args;
    int index = stack[2].type == 0x05000002 ? stack[2].integer : int(stack[2].number);
    ApplyStringIndexInstance_14097E680(object, stack[1].stringObject + 0x40, index, instance);
    return Finish(vm, 0);
}

// @decomp va=0x140a1c0b0 symbol=ScriptInstanceVector_140A1C0B0 status=cleaned name=ScriptInstanceVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVector_140A1C0B0(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    ApplyInstanceVector_1409DFB40(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4);
    return Finish(vm, 0);
}

// @decomp va=0x1409c0410 symbol=ScriptInstanceVectorPair_1409C0410 status=cleaned name=ScriptInstanceVectorPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVectorPair_1409C0410(VM* vm)
{
    return ApplyVectorWithNumbers(vm, ApplyInstanceVectorPair_140983D40);
}

// @decomp va=0x1409c04d0 symbol=ScriptInstanceVectorPair_1409C04D0 status=cleaned name=ScriptInstanceVectorPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptInstanceVectorPair_1409C04D0(VM* vm)
{
    return ApplyVectorWithNumbers(vm, ApplyInstanceVectorPair_140983CB0);
}
} // namespace src_u6

// --- Merged from wc1_script_float_arg.cpp ---
namespace src_u7 {
// Source Engine game/shared: InvokePointerFloat implementation.

namespace
{
struct ScriptArg
{
    union
    {
        void* pointer;
        u64 bits;
        float number;
    };
    u32 reserved;
    u32 type;
};

extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

// @decomp va=0x140a1b090 symbol=InvokePointerFloat_140A1B090 status=cleaned name=InvokePointerFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InvokePointerFloat_140A1B090(
    void* vm, void* callback, ScriptArg*, int, void* result, void* object, float number)
{
    ScriptArg args[2];
    args[1].bits = 0;
    args[0].pointer = object;
    args[1].number = number;
    args[0].type = 0x230000;
    args[1].type = 0x10000;
    InvokeCallback_141055BF0(vm, callback, args, 2, result, nullptr);
}
} // namespace src_u7

// --- Merged from wc1_script_instance_tests.cpp ---
namespace src_u8 {
// Source Engine game/shared: ScriptApplyInstancePairFlag and ScriptTestInstancesWithFloat helpers.

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_141F30CF0;
extern "C" void* g_ScriptService_1693C2A48;
extern "C" void ApplyScriptService_140976650(void*, void*, float, float, bool);
extern "C" bool TestInstancePair_1409DA250(void*, void*, float);

FORCEINLINE float ReadFloat(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}
}

// @decomp va=0x1409c3d90 symbol=ScriptApplyInstancePairFlag_1409C3D90 status=cleaned name=ScriptApplyInstancePairFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptApplyInstancePairFlag_1409C3D90(VM* vm)
{
    Value* stack = vm->args;
    int flag = stack[4].integer;
    float second = ReadFloat(stack[3]);
    float first = ReadFloat(stack[2]);
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    if (instance && g_ScriptService_1693C2A48)
        ApplyScriptService_140976650(g_ScriptService_1693C2A48, instance, first, second, flag != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140a1d300 symbol=ScriptTestInstancesWithFloat_140A1D300 status=cleaned name=ScriptTestInstancesWithFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptTestInstancesWithFloat_140A1D300(VM* vm)
{
    float value = ReadFloat(vm->args[3]);
    Value argument = vm->args[2];
    void* second = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    argument = vm->args[1];
    void* first = CastType(argument.tagLane, &argument, &g_InstanceType_141F30CF0);
    SQ_PushBool_141061CD0(vm, TestInstancePair_1409DA250(first, second, value));
    return Finish(vm, 1);
}
} // namespace src_u8

// --- Merged from wc1_script_selected_names.cpp ---
namespace src_u9 {
// Source Engine game/shared: PushSelectedNames implementation.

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
    byte prefix[0x2438];
    NameIndex names[(0x4538 - 0x2438) / sizeof(NameIndex)];
    u32 count;
};
struct NameSelection
{
    byte prefix[0x1310];
    u32 selected;
    byte reserved[0x1330 - 0x1314];
    NameTable* table;
};
extern "C" const char** g_modNames_164C7C978;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Append_1410621F0(VM*, int);
}

// @decomp va=0x1409e5680 symbol=PushSelectedNames_1409E5680 status=cleaned name=PushSelectedNames subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int PushSelectedNames_1409E5680(NameSelection* selection, VM* vm)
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
                PushString_141061A50(vm, g_modNames_164C7C978[table->names[i].index], -1);
                Append_1410621F0(vm, -2);
                next = selection->table;
            }
            table = next;
        }
    }
    return 1;
}
} // namespace src_u9

// --- Merged from wc1_storage_purge.cpp ---
namespace src_u10 {
// Source Engine game/shared: PurgeOwnedStorage implementation.

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void* Reserved4() = 0;
    virtual void Free(void*) = 0;
};
struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
}

// @decomp va=0x1409c4ae0 symbol=PurgeOwnedStorage_1409C4AE0 status=cleaned name=PurgeOwnedStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PurgeOwnedStorage_1409C4AE0(Storage* __restrict storage)
{
    if (storage->growSize < 0)
        return;

    void* memory = storage->memory;
    if (memory)
    {
        Allocator* allocator = g_MemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            g_MemAlloc_14D40B538 = allocator;
        }
        allocator->Free(memory);
        storage->memory = nullptr;
    }
    storage->capacity = 0;
}
} // namespace src_u10

// --- Merged from wc1_tree_find_string.cpp ---
namespace src_u11 {
// Source Engine game/shared: FindTreeString implementation.

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;
using Node = UtlTree::RBNode<u16, 48>;

struct String
{
    char* text;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Temporary
{
    String string;
    byte extra[16];
};
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void SetString_14047FA30(Temporary*, const char*, size_t);
extern "C" Node* TreeLinks_140A25410(Tree*, u16);
}

// @decomp va=0x140a24b80 symbol=FindTreeString_140A24B80 status=cleaned name=FindTreeString subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 FindTreeString_140A24B80(Tree* tree, const String* key)
{
    Temporary temporary;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&temporary.string), _mm_setzero_si128());
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&temporary.string.growth), _mm_castps_si128(_mm_setzero_ps()));
    SetString_14047FA30(&temporary, key->text, key->length);
    u16 index = tree->m_Root;
    while (index != 0xffffu)
    {
        if (tree->m_LessFunc(&temporary, tree->m_pElements[index].m_pad))
            index = TreeLinks_140A25410(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &temporary))
            index = TreeLinks_140A25410(tree, index)->m_Right;
        else
            break;
    }

    temporary.string.length = 0;
    if (temporary.string.growth >= 0 && temporary.string.text)
    {
        Allocator* allocator = g_MemAlloc_14D40B538;
        char* text = temporary.string.text;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            text = temporary.string.text;
            g_MemAlloc_14D40B538 = allocator;
        }
        allocator->vtable[5](allocator, text);
    }
    return index;
}
} // namespace src_u11

// --- Merged from wc1_weapon_active_large.cpp ---
namespace src_u12 {
// Source Engine game/shared: C_WeaponX::Weapon_SetActive implementation.

namespace
{
struct Definition
{
    byte pad[0x1aa];
    bool follow;
};
struct Effect
{
    byte pad[0x98];
    Definition* definition;
};
struct Record
{
    byte pad[32];
    Effect* effect;
};
struct Weapon
{
    struct Methods
    {
        void* pad[101];
        void (*Refresh)(Weapon*);
    }* methods;
    byte reserved[0x503 - 8];
    bool active;
    byte pad[0x830 - 0x504];
    Record* records;
    s64 capacity, grow;
    int count, unused;
    int frame;
};
struct Globals
{
    byte pad[8];
    int frame;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" bool Ready_140A3A8F0(Weapon*);
extern "C" void Reset_140A440A0(Weapon*, int);
extern "C" void SetEffectState_140B19220(Effect*, bool);
}

// @decomp va=0x140a3a320 symbol=Weapon_SetActive_140A3A320 status=cleaned name=C_WeaponX::Weapon_SetActive subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetActive_140A3A320(Weapon* weapon, bool active)
{
    if (active && !Ready_140A3A8F0(weapon))
        Reset_140A440A0(weapon, 0);
    weapon->active = active;
    weapon->methods->Refresh(weapon);
    weapon->frame = g_Globals_14171F448->frame;
    int count = weapon->count;
    for (int i = 0; i < count; ++i)
    {
        Effect* effect = weapon->records[i].effect;
        if (effect && (!effect->definition || effect->definition->follow))
            SetEffectState_140B19220(effect, active);
    }
}
} // namespace src_u12

// --- Merged from wc1_zipline_endpoints_large.cpp ---
namespace src_u13 {
// Source Engine game/shared: Zipline_GetEndpoints implementation.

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
struct Zipline
{
    struct Methods
    {
        void* pad[8];
        const Vector& (*GetOrigin)(Zipline*);
        void* rest[147];
        bool (*HasPath)(Zipline*);
    }* methods;
    byte pad[0xd60];
    Vector points[16];
    int count;
    byte reserved[20];
    int altCount;
    Vector altPoints[16];
};
static_assert(offsetof(Zipline, altPoints) == 0xe44, "alternate path");
extern "C" bool UsePrimaryPath_140A0EDA0(Zipline*);
}

// @decomp va=0x140a0f5f0 symbol=Zipline_GetEndpoints_140A0F5F0 status=cleaned name=Zipline_GetEndpoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Zipline_GetEndpoints_140A0F5F0(Zipline* line, Zipline* other, Vector* start, Vector* end)
{
    if (line->methods->HasPath(line))
    {
        if (UsePrimaryPath_140A0EDA0(line))
        {
            const Vector& last = line->points[line->count - 1];
            *start = line->points[0];
            *end = last;
        }
        else
        {
            *start = line->altPoints[0];
            *end = line->altPoints[line->altCount - 1];
        }
    }
    else
    {
        *start = line->methods->GetOrigin(line);
        *end = other->methods->GetOrigin(other);
    }
}
} // namespace src_u13

// --- Merged from wc1_zipline_filter_large.cpp ---
namespace src_u14 {
// Source Engine game/shared: Zipline_ShouldHitEntity implementation.

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[82];
        unsigned (*Flags)(Entity*);
        void* pad2[68];
        bool (*Ignore)(Entity*);
        void* pad3[26];
        void* (*Owner)(Entity*);
        void* pad4[4];
        bool (*IsSolid)(Entity*);
        bool (*IsObstacle)(Entity*);
    }* methods;
    byte reserved[0x4d0];
    int collisionGroup;
};
struct Handle
{
    struct Methods
    {
        void* slots[6];
        Entity* (*GetEntity)(Handle*);
    }* methods;
};
extern "C" bool ShouldHitEntity_1408AE4B0(void*, Handle*, int);
}

// @decomp va=0x140a0f700 symbol=Zipline_ShouldHitEntity_140A0F700 status=cleaned name=Zipline_ShouldHitEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Zipline_ShouldHitEntity_140A0F700(void* filter, Handle* handle, int mask)
{
    Entity* entity = handle->methods->GetEntity(handle);
    if (entity->methods->Ignore(entity))
        return false;
    if (entity->methods->Owner(entity))
        return false;
    if (entity->methods->IsObstacle(entity))
    {
        if (entity->collisionGroup == 21)
            return true;
        if (entity->methods->IsSolid(entity))
            return true;
        if ((entity->methods->Flags(entity) & 0x80000))
            return true;
    }
    return ShouldHitEntity_1408AE4B0(filter, handle, mask);
}
} // namespace src_u14

// --- Merged from wc2_base_viewport_ctor_large.cpp ---
namespace src_u15 {
// Source Engine game/shared: BaseViewport_Construct implementation.

namespace
{
using ClassName = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassName className;
};
struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassName className;
};
struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassName className;
};

using ComparePanelNames = bool (*)(const char* const*, const char* const*);
struct Viewport
{
    struct Table { void* (*Handle)(Viewport*); }* methods;
    byte reserved08[0x60];
    void* rawPanel;
    byte reserved70[0x260];
    void* lookupMethods;
    byte reserved2d8[8];
    void* events;
    void* background;
    ComparePanelNames compare;
    void* volatile dictionary;
    s64 volatile dictionaryCapacity;
    s64 volatile dictionaryGrow;
    s32 root;
    s32 treeCount;
    s32 firstFree, lastAllocated;
    void* nodes;
    void* panels;
    s64 panelCapacity;
    s64 volatile panelGrow;
    s32 panelCount;
    byte pad344[4];
    bool external;
    bool initialized;
    bool active;
    byte pad34b[5];
    void* focus;
    void* lastFocus;
    byte pad360[16];
    u64 splitIndex;
    u16 token;
};

struct PanelManager
{
    struct Table
    {
        void* reserved[0x1a8 / 8];
        void (*Enable)(PanelManager*, void*, bool);
    }* methods;
};

struct Surface
{
    struct Table
    {
        void* reserved[0x3b8 / 8];
        void (*Initialize)(Surface*);
    }* methods;
};

struct Manager
{
    struct Table
    {
        void* reserved[0x118 / 8];
        u16 (*Register)(Manager*, void*);
    }* methods;
};
}

extern "C" void EditablePanel_Init_14049E5B0(Viewport*, Viewport*, const char*);
extern "C" const char* BaseViewportClassName_140A6BC90();
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);
extern "C" Viewport::Table g_BaseViewportMethods_1414BC6E0;
extern "C" void* g_ViewportMethods_1414BBCF8[];
extern "C" bool ComparePanelNames_1401B3420(const char* const*, const char* const*);
extern "C" void ConfigureViewport_1404CE0C0(Viewport*, bool);
extern "C" PanelManager* g_Panels_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Manager* g_Manager_14D40B3C0;
static bool g_messageMap;
static bool g_animationMap;
static bool g_variableMap;

// @decomp va=0x140a6be80 symbol=BaseViewport_Construct_140A6BE80 status=cleaned name=BaseViewport_Construct subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Viewport* BaseViewport_Construct_140A6BE80(Viewport* viewport)
{
    EditablePanel_Init_14049E5B0(viewport, nullptr, "CBaseViewport");
    viewport->methods = &g_BaseViewportMethods_1414BC6E0;
    viewport->lookupMethods = g_ViewportMethods_1414BBCF8;
    if (!g_messageMap)
    {
        g_messageMap = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }
    if (!g_animationMap)
    {
        g_animationMap = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }
    if (!g_variableMap)
    {
        g_variableMap = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseViewport");
        entry->className = BaseViewportClassName_140A6BC90;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    viewport->compare = nullptr;
    viewport->dictionary = nullptr;
    viewport->dictionaryCapacity = 0;
    viewport->dictionaryGrow = 0;
    viewport->nodes = viewport->dictionary;
    viewport->root = -1;
    viewport->treeCount = 0;
    viewport->firstFree = -1;
    viewport->lastAllocated = -1;
    _ReadWriteBarrier();
    if (!viewport->compare)
    {
        _ReadWriteBarrier();
        viewport->compare = ComparePanelNames_1401B3420;
    }

    viewport->panels = nullptr;
    viewport->panelCapacity = 0;
    viewport->panelGrow = 0;
    viewport->panelCount = 0;
    viewport->initialized = false;
    viewport->active = false;
    viewport->events = nullptr;
    ConfigureViewport_1404CE0C0(viewport, false);

    PanelManager* panels = g_Panels_14D40B358;
    const auto* methods = panels->methods;
    methods->Enable(panels, viewport->methods->Handle(viewport), false);
    g_Surface_14D40B3B0->methods->Initialize(g_Surface_14D40B3B0);
    Manager* manager = g_Manager_14D40B3C0;
    viewport->background = nullptr;
    viewport->external = false;
    viewport->focus = nullptr;
    viewport->lastFocus = nullptr;
    viewport->splitIndex = ~0ull;
    _ReadWriteBarrier();
    viewport->token = manager->methods->Register(manager, viewport->rawPanel);
    return viewport;
}
} // namespace src_u15

// --- Merged from wc2_convex_view.cpp ---
namespace src_u16 {
// Source Engine game/shared: ConvexPolyCopyFromGeom, ConvexPolyReleaseVertices, SetGeometryWorkspaceStorage, and ProcessConvexGeometry helpers.

namespace
{
struct ConvexGeometryData
{
    u8 pad_00[0x2e9c];
    Vector origin;
    u8 pad_2ea8[0x10];
    const void* vertices;
    u32 vertexCount;
    const void* polygons;
    u32 polygonCount;
    const void* edges;
    u32 edgeCount;
};

struct ConvexPolyView
{
    u32 vertexCount;
    u32 edgeCount;
    u32 polygonCount;
    Vector origin;
    const void* vertices;
    const void* edges;
    const void* polygons;
    u8 flags[2];
};

}

// @decomp va=0x140a7e170 symbol=ConvexPolyCopyFromGeom_140A7E170 status=cleaned name=ConvexPolyCopyFromGeom subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConvexPolyCopyFromGeom_140A7E170(
    ConvexPolyView* copy, const volatile ConvexGeometryData* geometry)
{
    const void* vertices = geometry->vertices;
    const u32 vertexCount = geometry->vertexCount;
    const void* polygons = geometry->polygons;
    const u32 polygonCount = geometry->polygonCount;
    const void* edges = geometry->edges;
    const u32 edgeCount = geometry->edgeCount;
    const float x = geometry->origin.x;
    const float y = geometry->origin.y;
    const float z = geometry->origin.z;
    if (vertices && vertexCount && polygons && polygonCount && edges && edgeCount)
    {
        volatile ConvexPolyView* output = copy;
        output->vertexCount = vertexCount;
        output->polygonCount = polygonCount;
        output->edgeCount = edgeCount;
        output->polygons = polygons;
        output->edges = edges;
        output->vertices = vertices;
        copy->flags[0] = 0;
        copy->flags[1] = 0;
        output->origin.x = x;
        output->origin.y = y;
        output->origin.z = z;
    }
}

namespace
{
struct GeometryAllocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(const void*) = 0;
};

static GeometryAllocator* g_geometryAllocator;
}

extern "C" GeometryAllocator* CreateGlobalMemAlloc();

// @decomp va=0x140a7ef50 symbol=ConvexPolyReleaseVertices_140A7EF50 status=cleaned name=ConvexPolyReleaseVertices subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConvexPolyReleaseVertices_140A7EF50(ConvexPolyView* view)
{
    if (const void* vertices = view->vertices)
    {
        if (view->flags[0])
        {
            if (!g_geometryAllocator)
                g_geometryAllocator = CreateGlobalMemAlloc();

            g_geometryAllocator->Free(vertices);
            view->vertices = nullptr;
            return;
        }
    }
    view->vertices = nullptr;
}

namespace
{
struct GeometryWorkspace
{
    u8 pad_00[0x1480];
    const void* storage;
    s32 used;
    s32 capacity;
    u8 pad_1490[0x10];
    bool ownsStorage;
};
}

// @decomp va=0x140a7fe70 symbol=SetGeometryWorkspaceStorage_140A7FE70 status=cleaned name=SetGeometryWorkspaceStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetGeometryWorkspaceStorage_140A7FE70(
    GeometryWorkspace* workspace, const void* storage, void*, s32 capacity)
{
    const void* previous = workspace->storage;
    if (previous != storage && workspace->ownsStorage)
    {
        if (!g_geometryAllocator)
            g_geometryAllocator = CreateGlobalMemAlloc();

        g_geometryAllocator->Free(previous);
        workspace->ownsStorage = false;
    }
    workspace->capacity = capacity;
    workspace->storage = storage;
    workspace->used = 0;
}


namespace
{
struct ConvexScratch
{
    ConvexPolyView view;
    u8 workspace[0x1400];
};

struct GeometryOperation
{
    u8 pad_00[4];
    s32 kind;
    u8 pad_08[0x18];
    ConvexPolyView current;
};
}

extern "C" void ProcessConvexViews_140A77FA0(
    GeometryOperation* operation, ConvexPolyView* current, ConvexScratch* input);

// @decomp va=0x140a912a0 symbol=ProcessConvexGeometry_140A912A0 status=cleaned name=ProcessConvexGeometry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProcessConvexGeometry_140A912A0(
    GeometryOperation* operation, const volatile ConvexGeometryData* geometry)
{
    const void* vertices = geometry->vertices;
    const u32 vertexCount = geometry->vertexCount;
    const void* polygons = geometry->polygons;
    const u32 polygonCount = geometry->polygonCount;
    const void* edges = geometry->edges;
    const u32 edgeCount = geometry->edgeCount;
    const f32 x = geometry->origin.x;
    const f32 y = geometry->origin.y;
    const f32 z = geometry->origin.z;

    if (vertices && vertexCount && polygons && polygonCount && edges && edgeCount)
    {
        ConvexScratch input;
        std::memset(&input, 0, sizeof(input));

        input.view.origin.x = x;
        input.view.origin.y = y;
        input.view.origin.z = z;
        input.view.vertexCount = vertexCount;
        input.view.polygonCount = polygonCount;
        input.view.edgeCount = edgeCount;
        input.view.polygons = polygons;
        input.view.edges = edges;
        input.view.vertices = vertices;
        input.view.flags[0] = 0;
        input.view.flags[1] = 0;

        u8 ownsVertices = 0;
        if (operation->kind == 23)
        {
            ProcessConvexViews_140A77FA0(operation, &operation->current, &input);
            ownsVertices = input.view.flags[0];
            vertices = input.view.vertices;
        }
        if (vertices && ownsVertices)
        {
            if (!g_geometryAllocator)
                g_geometryAllocator = CreateGlobalMemAlloc();

            g_geometryAllocator->Free(vertices);
        }
    }
}
} // namespace src_u16

// --- Merged from wc2_find_panel_large.cpp ---
namespace src_u17 {
// Source Engine game/shared: FullscreenViewport::ViewportFindPanel implementation.

namespace
{
struct Panel;
struct Pair
{
    const char* name;
    Panel* panel;
};
struct Node
{
    int left, right, parent, tag;
    Pair value;
};
struct Tree
{
    bool (*Less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Viewport
{
    byte reserved[0x20];
    Tree tree;
};
extern "C" Node* GetNode_140A6D860(Tree*, int);

static FORCEINLINE int Find(Tree& tree, const Pair& key)
{
    int index = tree.root;
    while (index != -1)
    {
        if (tree.Less(key, tree.nodes[index].value))
            index = GetNode_140A6D860(&tree, index)->left;
        else if (tree.Less(tree.nodes[index].value, key))
            index = GetNode_140A6D860(&tree, index)->right;
        else
            break;
    }
    return index;
}
}

// @decomp va=0x140a6c510 symbol=ViewportFindPanel_140A6C510 status=cleaned name=FullscreenViewport::ViewportFindPanel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Panel* ViewportFindPanel_140A6C510(Viewport* self, const char* name)
{
    if (name)
    {
        Pair key;
        key.name = name;
        int index = Find(self->tree, key);
        if (index != -1)
            return self->tree.nodes[index].value.panel;
    }
    return nullptr;
}
} // namespace src_u17

// --- Merged from wc2_float_sort_key.cpp ---
namespace src_u18 {
// Source Engine game/shared: FloatSortKey implementation.

// @decomp va=0x140a809b0 symbol=FloatSortKey_140A809B0 status=cleaned name=FloatSortKey subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 FloatSortKey_140A809B0(f32 value)
{
    s32 bits;
    std::memcpy(&bits, &value, sizeof(bits));
    if (bits < 0)
        return ~static_cast<u32>(bits);

    return static_cast<u32>(bits) | 0x80000000u;
}
} // namespace src_u18

// --- Merged from wc2_icon_panel_factory_large.cpp ---
namespace src_u19 {
// Source Engine game/shared: IconPanel_Create implementation.

namespace
{
struct Panel
{
    void* methods;
    byte base[0x278];
};
#pragma pack(push, 1)
struct IconPanel : Panel
{
    void* volatile icon;
    volatile bool enabled;
    byte pad289[0x7f];
    volatile bool imageSet;
    byte pad309;
    volatile u32 imageState;
};
#pragma pack(pop)
struct Allocator
{
    struct Methods
    {
        void* reserved;
        IconPanel* (*Allocate)(Allocator*, size_t);
    }* methods;
};
using ClassName = const char* (*)();
struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassName className;
};
struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassName className;
};
struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassName className;
};
struct AnimationProperty
{
    const char* name;
    const char* member;
    const char* type;
    const char* defaultValue;
    bool proportional;
    void* (*resolve)(IconPanel*);
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);
extern "C" void* g_IconPanelMethods_1414BCFC8[];
extern "C" const char* IconPanelClassName_140A6DE50();
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);
extern "C" void RegisterAnimationProperty_1404A8040(Animations*, const AnimationProperty*);
extern "C" void* ResolveIconColor_140A6DE60(IconPanel*);
extern "C" const char g_IconDefaultColor_141409740[];
static bool g_messagesRegistered_1696F4E1A;
static bool g_animationsRegistered_1696F4E19;
static bool g_variablesRegistered_1696F4E18;
static bool g_propertiesRegistered_1696F4E1B;

// @decomp va=0x140a6de70 symbol=IconPanel_Create_140A6DE70 status=cleaned name=IconPanel_Create subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Panel* IconPanel_Create_140A6DE70()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    IconPanel* panel = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x310);
    if (panel)
    {
        Panel_Init_1404C1920(panel, nullptr, nullptr);
        panel->methods = g_IconPanelMethods_1414BCFC8;
        if (!g_messagesRegistered_1696F4E1A)
        {
            g_messagesRegistered_1696F4E1A = true;
            auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }
        if (!g_animationsRegistered_1696F4E19)
        {
            g_animationsRegistered_1696F4E19 = true;
            auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }
        if (!g_variablesRegistered_1696F4E18)
        {
            g_variablesRegistered_1696F4E18 = true;
            auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }
        if (!g_propertiesRegistered_1696F4E1B)
        {
            g_propertiesRegistered_1696F4E1B = true;
            auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CIconPanel");
            const AnimationProperty property = {
                "iconColor", "m_IconColor", "Color", g_IconDefaultColor_141409740, false, ResolveIconColor_140A6DE60
            };
            RegisterAnimationProperty_1404A8040(entry, &property);
        }
        panel->imageState = 0;
        panel->enabled = false;
        panel->icon = nullptr;
        panel->imageSet = false;
    }
    else
        panel = nullptr;
    return panel;
}
} // namespace src_u19

// --- Merged from wc2_icon_settings_large.cpp ---
namespace src_u20 {
// Source Engine game/shared: CIconPanel::IconPanel_Settings and CIconPanel::IconPanelApplyScheme helpers.

namespace
{
struct Icon
{
    byte reserved[0xa0];
    int left, right, top, bottom;
};
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
        byte reserved[0x210];
        void (*SetForegroundColor)(Panel*, u32);
    }* methods;
    byte reserved[0x280 - 8];
    Icon* icon;
    char name[128];
    bool scale;
    byte pad;
    byte color[4];
};
struct Scheme
{
    struct Methods
    {
        byte reserved[0x28];
        u32* (*GetColor)(Scheme*, volatile u32*, const char*, u32);
    }* methods;
};
struct Key
{
    byte reserved[8];
    const char* text;
    const wchar_t* wide;
    union { int number; float real; };
    byte pad[12];
    signed char type;
};
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" Icon* GetIcon_1406F1B50(void*, const char*);
extern "C" Key* Find_1404744E0(Key*, const char*, bool);
extern "C" int WideToInt_1411ADD54(const wchar_t*);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" void ApplyScheme_1404C98C0(Panel*, Scheme*);
extern "C" const char g_ForegroundColorKey_141397E78[];
extern "C" void ApplySettings_1404CA510(Panel*, Key*);
extern "C" byte g_Hud_1422CD610[];

static FORCEINLINE int ReadInt(Key* key)
{
    if (key)
    switch (key->type)
    {
    case 1: return ToInt_1411ADD80(key->text);
    case 3: return int(key->real);
    case 5: return WideToInt_1411ADD54(key->wide);
    case 7: break;
    default: return key->number;
    }
    return 0;
}
}

// @decomp va=0x140a6e090 symbol=IconPanel_Settings_140A6E090 status=cleaned name=CIconPanel::IconPanel_Settings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IconPanel_Settings_140A6E090(Panel* panel, Key* settings)
{
    const char* name = GetString_140474AE0(settings, "icon", "");
    Copy_1411BD6D0(panel->name, name, 128);
    panel->name[127] = 0;
    panel->icon = GetIcon_1406F1B50(g_Hud_1422CD610, panel->name);
    panel->scale = ReadInt(Find_1404744E0(settings, "scaleImage", false)) != 0;
    ApplySettings_1404CA510(panel, settings);
}


// @decomp va=0x140a6e250 symbol=IconPanelApplyScheme_140A6E250 status=cleaned name=CIconPanel::IconPanelApplyScheme subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IconPanelApplyScheme_140A6E250(Panel* panel, Scheme* scheme)
{
    ApplyScheme_1404C98C0(panel, scheme);
    if (*panel->name)
        panel->icon = GetIcon_1406F1B50(g_Hud_1422CD610, panel->name);

    auto* schemeMethods = scheme->methods;
    auto* methods = panel->methods;
    volatile u32 color = 0xffffffffu;
    const u32* selected = schemeMethods->GetColor(scheme, &color, g_ForegroundColorKey_141397E78, color);
    methods->SetForegroundColor(panel, *selected);
}
} // namespace src_u20

// --- Merged from wc2_keyvalues_child.cpp ---
namespace src_u21 {
// Source Engine game/shared: AppendKeyValuesChild implementation.

namespace
{
struct KeyNode;
struct KeyRegistry
{
    struct Methods
    {
        void* reserved;
        KeyNode* (*Allocate)(KeyRegistry*, size_t);
        byte pad_10[0x40];
        s32 (*GetSymbol)(KeyRegistry*, s32*, const char*, bool);
    }* methods;
};

struct KeyNode
{
    u32 symbol : 24;
    u32 nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        u32 flags;
        struct { byte type; byte options; u16 nameHigh; };
    };
    KeyNode* peer;
    KeyNode* child;
    KeyNode* chain;
    void* data;

    static FORCEINLINE KeyNode* GetPeer(KeyNode* node)
    {
        return node ? node->peer : nullptr;
    }
};
static_assert(sizeof(KeyNode) == 0x50, "KeyValues node size");
}

extern "C" KeyRegistry g_KeyValues_141F105C0;

// @decomp va=0x140a6d300 symbol=AppendKeyValuesChild_140A6D300 status=cleaned name=AppendKeyValuesChild subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AppendKeyValuesChild_140A6D300(KeyNode* parent, const char* name)
{
    KeyRegistry& registry = g_KeyValues_141F105C0;
    KeyNode* child = registry.methods->Allocate(&registry, sizeof(KeyNode));
    if (child)
    {
        child->symbol = 0;
        child->nameLow = 0;
        child->flags = 0;
        child->child = nullptr;
        child->peer = nullptr;
        child->chain = nullptr;
        child->string = nullptr;
        child->wideString = nullptr;
        child->value = nullptr;

        s32 id = -1;
        const s32 exact = registry.methods->GetSymbol(&registry, &id, name, true);
        child->symbol = id;
        child->nameLow = exact;
        child->nameHigh = exact >> 8;

        KeyNode* tail = parent->child;
        if (!tail)
        {
            parent->child = child;
            return;
        }
        while (KeyNode* next = KeyNode::GetPeer(tail))
            tail = next;
        tail->peer = child;
    }
}
} // namespace src_u21

// --- Merged from wc2_matrix_copy.cpp ---
namespace src_u22 {
// Source Engine game/shared: CopyCompactMatrix implementation.

namespace
{
struct PaddedMatrix
{
    u8 pad_00[0x60];
    f32 rows[3][4];
};
struct CompactMatrix
{
    f32 elements[9];
};
}

extern "C" const CompactMatrix g_DefaultCompactMatrix_14131FD68;

// @decomp va=0x140a700c0 symbol=CopyCompactMatrix_140A700C0 status=cleaned name=CopyCompactMatrix subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CompactMatrix* CopyCompactMatrix_140A700C0(
    CompactMatrix* output, const PaddedMatrix* source)
{
    if (source)
    {
        const f32 (*m)[4] = source->rows;
        const CompactMatrix result = {{
            m[0][0], m[0][1], m[0][2],
            m[1][0], m[1][1], m[1][2],
            m[2][0], m[2][1], m[2][2]
        }};
        *output = result;
        return output;
    }
    const auto* elements = g_DefaultCompactMatrix_14131FD68.elements;
    u32 tail;
    std::memcpy(&tail, elements + 8, sizeof(tail));
    const __m128 first = _mm_loadu_ps(elements);
    const __m128 second = _mm_loadu_ps(elements + 4);
    _ReadWriteBarrier();
    _mm_storeu_ps(output->elements, first);
    _mm_storeu_ps(output->elements + 4, second);
    std::memcpy(output->elements + 8, &tail, sizeof(tail));
    return output;
}
} // namespace src_u22

// --- Merged from wc2_ode_contact_output.cpp ---
namespace src_u23 {
// Source Engine game/shared: WriteContactNormal and WriteContactPoint helpers.

struct ContactOutput
{
    f32 position[3];
    u32 pad_0c;
    f32 normal[3];
    u32 pad_1c;
    f32 depth;
};

// @decomp va=0x140a802e0 symbol=WriteContactNormal_140A802E0 status=cleaned name=WriteContactNormal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WriteContactNormal_140A802E0(
    u8** output, const f32* normal, f32 depth, const s32* stride)
{
    auto* contact = reinterpret_cast<volatile ContactOutput*>(*output);
    contact->normal[0] = -normal[0];
    contact->normal[1] = -normal[1];
    contact->normal[2] = -normal[2];
    contact->depth = depth;
    *output += *stride;
}

// @decomp va=0x140a80320 symbol=WriteContactPoint_140A80320 status=cleaned name=WriteContactPoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WriteContactPoint_140A80320(
    u8** output, const f32* position, const f32* normal, f32 depth, const s32* stride)
{
    auto* contact = reinterpret_cast<volatile ContactOutput*>(*output);
    contact->position[0] = position[0];
    contact->position[1] = position[1];
    contact->position[2] = position[2];
    contact->normal[0] = -normal[0];
    contact->normal[1] = -normal[1];
    contact->normal[2] = -normal[2];
    contact->depth = depth;
    *output += *stride;
}
} // namespace src_u23
