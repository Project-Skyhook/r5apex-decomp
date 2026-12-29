// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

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
