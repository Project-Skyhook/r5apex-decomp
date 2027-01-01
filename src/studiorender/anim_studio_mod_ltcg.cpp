// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zq2r_anim_reference_entity.cpp ---
namespace src_m0 {
namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    union { u32 type; float tagLane; };
    u32 padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    unsigned top;
    byte pad7c[12];
    Value* stack;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.padding = 0; tmp.type = 0x01000001;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&tmp)))));
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };

struct Entity { byte pad[16]; void** methods; };
extern "C" bool GetTransform_1407C2BF0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" byte g_EntityType_141F30CF0[];
extern "C" byte g_Base_142888A58[];
extern "C" byte g_Anim_142889A88[];
// LTCG callee stub matching GetInstance register usage.
static DECOMP_NOINLINE void* GetInstance_141056980(float tag, Value* value, void* typeDesc)
{
    extern volatile float g_InstanceTag;
    g_InstanceTag = tag;
    extern volatile u64 g_InstanceTable[16];
    u64 hash = (u64)value + (u64)typeDesc;
    for (int i = 0; i < 4; ++i)
        hash = hash * 33 + g_InstanceTable[i];
    extern volatile u64 g_InstanceScratch;
    g_InstanceScratch = hash;
    return typeDesc;
}
extern "C" __declspec(dllexport) void* KeepReferenceEntityInstance(float tag, Value* value, void* typeDesc)
{
    return GetInstance_141056980(tag, value, typeDesc);
}

extern "C" Entity* Cast_14119FA5C(void*, int, void*, void*, int);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int LookupSequence_1407C4CB0(Entity*, const char*);
extern "C" const char* GetModelName_1407DBD40(Entity*);
extern "C" int g_Type_142386E28;
extern "C" int g_Origin_142386E68;
extern "C" int g_Angles_142386E48;
extern "C" void PushStruct_141063280(VM*, int);
extern "C" void SetMember_1410633B0(VM*, int);
struct VectorValue { unsigned type; float x, y, z; };
static FORCEINLINE void PushOrigin(VM* vm, Value& object, float height)
{
    const unsigned index = vm->top++;
    Value& slot = vm->stack[index];
    VectorValue& position = reinterpret_cast<VectorValue&>(object);
    const_cast<volatile float&>(position.z) = height;
    if (slot.type & 0x08000000)
    {
        Ref* previous = slot.ref;
        slot = object;
        if (--previous->refs == 0)
            previous->Release();
    }
    else
        slot = object;
}

static FORCEINLINE void PushVector(VM* vm, VectorValue& v, float x, float y, float z)
{
    v = {0x40000, x, y, z};
    unsigned top = vm->top++;
    Value& slot = vm->stack[top];
    if (slot.type & 0x8000000)
    {
        Ref* old = slot.ref;
        *reinterpret_cast<VectorValue*>(&slot) = v;
        if (!--old->refs)
            old->Release();
    }
    else
        *reinterpret_cast<VectorValue*>(&slot) = v;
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


// @decomp va=0x1407c7b10 symbol=Anim_GetStartForRefEntity_1407C7B10 status=cleaned name=Anim_GetStartForRefEntity subsys=animation
extern "C" DECOMP_NOINLINE int Anim_GetStartForRefEntity_1407C7B10(Entity* self, VM* vm)
{
    union { Value tmp; Vector angles; };
    const char* sequence = nullptr;
    const char* attachment = nullptr;
    if (reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(vm->args))))[1].type != 0x8000010)
    {
        WrongType(vm, &vm->args[1], tmp, "string");
    }
    else
        sequence = vm->args[1].Text();
    union { Value object; VectorValue result; };
    object = vm->args[2];
    void* instance = GetInstance_141056980(object.tagLane, &object, g_EntityType_141F30CF0);
    Entity* other = Cast_14119FA5C(instance, 0, g_Base_142888A58, g_Anim_142889A88, 0);
    if (!other)
    {
        Warning_1408DDB70("Anim_GetStartForRefEntity: refEntity parameter is not an entity");
        return 0;
    }
    if (vm->args[3].type != 0x8000010)
    {
        WrongType(vm, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&vm->args[3])))), tmp, "string");
    }
    else
        attachment = vm->args[3].Text();
    int index = LookupSequence_1407C4CB0(self, sequence);
    if (index == -1)
    {
        Warning_1408DDB70("Anim Sequence '%s' not found for model '%s'", sequence, GetModelName_1407DBD40(self));
        return 0;
    }
    Matrix local, world;
    GetTransform_1407C2BF0(self, index, 0.f, nullptr, nullptr, &local);
    using Find = int(*)(void*, const char*);
    using Get = bool(*)(void*, int, Matrix*);
    auto methods = other->methods;
    int id = reinterpret_cast<Find>(methods[26])(&other->methods, attachment);
    reinterpret_cast<Get>(methods[28])(&other->methods, id, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    __m128 a = LoadRow(local.rows[0]);
    __m128 b = LoadRow(local.rows[1]);
    __m128 c = LoadRow(local.rows[2]);
    __m128 x = MultiplyRow(i, a, b, c, mask);
    __m128 y = MultiplyRow(j, a, b, c, mask);
    __m128 z = MultiplyRow(k, a, b, c, mask);
    _mm_storeu_ps(local.rows[0], x);
    _mm_storeu_ps(local.rows[1], y);
    _mm_storeu_ps(local.rows[2], z);

    MatrixAngles_14042AAA0(&local, &angles);
    PushStruct_141063280(vm, g_Type_142386E28);
    result.type = 0x40000;
    _mm_store_ss(&result.x, _mm_shuffle_ps(x, x, 255));
    _mm_store_ss(&result.y, _mm_shuffle_ps(y, y, 255));
    PushOrigin(vm, object, _mm_cvtss_f32(_mm_shuffle_ps(z, z, 255)));
    SetMember_1410633B0(vm, g_Origin_142386E68);
    PushVector(vm, result, angles.x, angles.y, angles.z);
    SetMember_1410633B0(vm, g_Angles_142386E48);
    return 1;
}
} // namespace src_m0

// --- Merged from zqnt_datatable.cpp ---
namespace src_m1 {
namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
    u8 gap7c[0x0c];
    Value* stack;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}
}

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void** NewUserData_141061E60(VM*, int);
// The VM tags the top stack value regardless of the supplied index.
extern "C"
{
    int TagTopValue(VM*, u64);
    static DECOMP_NOINLINE int SetTypeTag_141063B00(VM* vm, int, u64 tag)
    {
        return TagTopValue(vm, tag);
    }
}

extern "C" __declspec(dllexport) int TagDataTableValue(VM* vm, int index, u64 tag)
{
    int result = SetTypeTag_141063B00(vm, index, tag);
    _ReadWriteBarrier();
    return result;
}
extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

static DECOMP_FORCEINLINE bool HasTablePrefix(const char* a)
{
    const char* b = "datatable/";
    const uintptr_t offset = reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(b);
    size_t remaining = 10;
    while (remaining--)
    {
        int x = *reinterpret_cast<const char*>(offset + reinterpret_cast<uintptr_t>(b));
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return false;
        }
        if (!x)
            break;
    }
    return true;
}

// @decomp va=0x1407f19a0 symbol=ScriptGetDataTable_1407F19A0 status=cleaned name=ScriptGetDataTable subsys=animation
extern "C" DECOMP_NOINLINE int ScriptGetDataTable_1407F19A0(VM* vm)
{
    const char* name = "";
    GetString<true>(vm, 1, &name);
    if (!HasTablePrefix(name))
    {
        Warning_1408DDB70("Asset \"%s\" doesn't start with \"datatable/\"", name);
        return -1;
    }
    auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
    void* key = findKey(name);
    if (!key || !Pak_HashTableLookup(key))
    {
        Warning_1408DDB70("Couldn't find asset \"%s\"", name);
        return -1;
    }
    key = findKey(name);
    void** data = NewUserData_141061E60(vm, 8);
    SetTypeTag_141063B00(vm, -1, 0xfff7fff700000004ULL);
    *data = key;
    return 1;
}
} // namespace src_m1

namespace src_m1 {
namespace {
struct SettingsSource
{
    void* p0;               // +0x00
    void** p8;              // +0x08
    u8 pad10[0x08];
    s32 refCount;           // +0x18
};

struct SettingsBlock
{
    int* pRef;              // +0x00
    void* p0;               // +0x08
    void* p8Deref;          // +0x10
    void** p8;              // +0x18
    u8 active;              // +0x20
};
}
using SettingsCleanup = int (*)(int**);
extern "C" int FieldOp_C47310(int**);

// @decomp va=0x140c47320 size=226 symbol=SQ_CreateSettingsBlock_140C47320 status=cleaned name=SQ_CreateSettingsBlock subsys=server_and_world
extern "C" DECOMP_NOINLINE SettingsBlock* SQ_CreateSettingsBlock_140C47320(VM* vm, SettingsSource* tmpl)
{
    SettingsBlock* block = reinterpret_cast<SettingsBlock*>(NewUserData_141061E60(vm, sizeof(SettingsBlock)));
    SetTypeTag_141063B00(vm, -1, 0xfff7fff700000009ull);
    if (vm->top - vm->base >= 1)
    {
        Value* top = &vm->stack[u32(vm->top - 1)];
        switch (top->type)
        {
        case 0x8004000:
            *reinterpret_cast<SettingsCleanup*>(reinterpret_cast<u8*>(top->ref) + 0xc0) = FieldOp_C47310;
            break;
        case 0xa000080:
            *reinterpret_cast<SettingsCleanup*>(reinterpret_cast<u8*>(top->ref) + 0x50) = FieldOp_C47310;
            break;
        case 0xa008000:
        case 0xa400000:
            *reinterpret_cast<SettingsCleanup*>(reinterpret_cast<u8*>(top->ref) + 0x58) = FieldOp_C47310;
            break;
        default:
            break;
        }
    }
    block->pRef = &tmpl->refCount;
    tmpl->refCount++;
    block->p0 = tmpl->p0;
    block->p8Deref = *tmpl->p8;
    block->p8 = tmpl->p8;
    block->active = 1;
    return block;
}
} // namespace src_m1
