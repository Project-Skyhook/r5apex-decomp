// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include <string.h>

// --- Merged from zq2p_anim_reference.cpp ---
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
    tmp.padding = 0;
    tmp.type = 0x01000001;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&tmp)))));
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };

struct Entity { void** methods; byte pad[0x60]; const char* modelName; };
struct ScriptVector { float x, y, z; unsigned type; };
extern "C" bool GetTransform_140B45DD0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" byte g_EntityType_1423A29D0[];
extern "C" byte g_Base_142895798[];
extern "C" byte g_Anim_142895F40[];
extern "C" void* g_ScriptVM_14D4EA680;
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
extern "C" __declspec(dllexport) void* KeepServerAnimGetInstance(float tag, Value* value, void* typeDesc)
{
    return GetInstance_141056980(tag, value, typeDesc);
}
extern "C" Entity* Cast_14119FA5C(void*, int, void*, void*, int);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int CBaseAnimating_LookupSeqChecked(Entity*, const char*);
extern "C" void NewTable_141061FB0(VM*);
extern "C" void SetValue_141056BA0(void*, Value*, const char*, ScriptVector*);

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

// @decomp va=0x140b4b900 symbol=Anim_GetStartForRefEntity_140B4B900 status=cleaned name=Anim_GetStartForRefEntity subsys=particles
extern "C" DECOMP_NOINLINE int Anim_GetStartForRefEntity_140B4B900(Entity* self, VM* vm)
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
    Value object = vm->args[2];
    void* instance = GetInstance_141056980(object.tagLane, &object, g_EntityType_1423A29D0);
    Entity* other = Cast_14119FA5C(instance, 0, g_Base_142895798, g_Anim_142895F40, 0);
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
    int index = CBaseAnimating_LookupSeqChecked(self, sequence);
    if (index == -1)
    {
        Warning_1408DDB70("Anim Sequence '%s' not found for model '%s'", sequence, self->modelName ? self->modelName : "");
        return 0;
    }
    Matrix local, world;
    GetTransform_140B45DD0(self, index, 0.f, nullptr, nullptr, &local);
    using Find = int(*)(void*, const char*);
    using Get = bool(*)(void*, int, Matrix*);
    auto methods = other->methods;
    int id = reinterpret_cast<Find>(methods[54])(other, attachment);
    reinterpret_cast<Get>(methods[292])(other, id, &world);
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
    NewTable_141061FB0(vm);

    ScriptVector v;
    v.type = 0x30000;

    object = vm->stack[vm->top - 1];
    _mm_store_ss(&v.x, _mm_shuffle_ps(x, x, 255));
    _mm_store_ss(&v.y, _mm_shuffle_ps(y, y, 255));
    _mm_store_ss(&v.z, _mm_shuffle_ps(z, z, 255));
    SetValue_141056BA0(g_ScriptVM_14D4EA680, &object, "origin", &v);
    v.x = angles.x;
    v.y = angles.y;
    v.z = angles.z;
    v.type = 0x30000;
    SetValue_141056BA0(g_ScriptVM_14D4EA680, &object, "angles", &v);
    return 1;
}
} // namespace src_m0

// --- Merged from zq2p_anim_reference_struct.cpp ---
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
    tmp.padding = 0;
    tmp.type = 0x01000001;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&tmp)))));
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };

struct Entity { void** methods; byte pad[0x60]; const char* modelName; };
struct ScriptVector { unsigned type; float x, y, z; };
extern "C" bool GetTransform_140B45DD0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" byte g_EntityType_1423A29D0[];
extern "C" byte g_Base_142895798[];
extern "C" byte g_Anim_142895F40[];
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
extern "C" __declspec(dllexport) void* KeepServerAnimStructInstance(float tag, Value* value, void* typeDesc)
{
    return GetInstance_141056980(tag, value, typeDesc);
}
extern "C" Entity* Cast_14119FA5C(void*, int, void*, void*, int);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int CBaseAnimating_LookupSeqChecked(Entity*, const char*);
extern "C" void Miles_PushStruct_141063280(VM*, int);
extern "C" void Miles_SetFrameMember_1410633B0(VM*, int);
extern "C" int g_Transform_142386E28;
extern "C" int g_Origin_142386E68;
extern "C" int g_Angles_142386E48;

static FORCEINLINE void PushVector(VM* vm, Value& object)
{
    const unsigned index = vm->top++;
    Value& slot = vm->stack[index];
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

static FORCEINLINE void PushOrigin(VM* vm, Value& object, float height)
{
    const unsigned index = vm->top++;
    Value& slot = vm->stack[index];
    ScriptVector& position = reinterpret_cast<ScriptVector&>(object);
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

// @decomp va=0x140b4bd00 symbol=Anim_GetStartForRefEntityStruct_140B4BD00 status=cleaned name=Anim_GetStartForRefEntityStruct subsys=particles
extern "C" DECOMP_NOINLINE int Anim_GetStartForRefEntityStruct_140B4BD00(Entity* self, VM* vm)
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
    Value object = vm->args[2];
    void* instance = GetInstance_141056980(object.tagLane, &object, g_EntityType_1423A29D0);
    Entity* other = Cast_14119FA5C(instance, 0, g_Base_142895798, g_Anim_142895F40, 0);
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
    int index = CBaseAnimating_LookupSeqChecked(self, sequence);
    if (index == -1)
    {
        Warning_1408DDB70("Anim Sequence '%s' not found for model '%s'", sequence, self->modelName ? self->modelName : "");
        return 0;
    }
    Matrix local, world;
    GetTransform_140B45DD0(self, index, 0.f, nullptr, nullptr, &local);
    using Find = int(*)(void*, const char*);
    using Get = bool(*)(void*, int, Matrix*);
    auto methods = other->methods;
    int id = reinterpret_cast<Find>(methods[54])(other, attachment);
    reinterpret_cast<Get>(methods[292])(other, id, &world);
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
    Miles_PushStruct_141063280(vm, g_Transform_142386E28);
    ScriptVector& position = reinterpret_cast<ScriptVector&>(object);
    position.type = 0x40000;
    _mm_store_ss(&position.x, _mm_shuffle_ps(x, x, 255));
    _mm_store_ss(&position.y, _mm_shuffle_ps(y, y, 255));
    PushOrigin(vm, object, _mm_cvtss_f32(_mm_shuffle_ps(z, z, 255)));
    Miles_SetFrameMember_1410633B0(vm, g_Origin_142386E68);

    position.x = angles.x;
    position.y = angles.y;
    position.z = angles.z;
    position.type = 0x40000;
    PushVector(vm, object);
    Miles_SetFrameMember_1410633B0(vm, g_Angles_142386E48);
    return 1;
}
} // namespace src_m1

// --- Merged from zq2p_projectile_velocity.cpp ---
namespace src_m2 {
// Source Engine server: CProjectile::ProjectileVelocity implementation.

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
    byte pad4[0x450 - 0x3e8];
    Vector origin;
    byte pad5[0x594 - 0x45c];
    int index;
    byte pad6[0x168c - 0x598];
    float drag;
    byte pad7[0x2388 - 0x1690];
    bool useDrag;
    byte pad8[0x23b0 - 0x2389];
    void* trajectory;
    byte pad9[0x24c4 - 0x23b8];
    bool checkSurface;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" void CalcAbsPosition_140D00790(Projectile*);
static DECOMP_NOINLINE void* FindSurface_140B67C50(Projectile*, const Vector* origin, int index)
{
    return index != -1 ? const_cast<Vector*>(origin) : nullptr;
}
extern "C" __declspec(dllexport) void* KeepFindSurface(Projectile* self, const Vector* origin, int index)
{
    return FindSurface_140B67C50(self, origin, index);
}
extern "C" void SurfaceVelocity_140B67F80(Projectile*, Vector*, void*, float);
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140D00F10(Projectile*);
extern "C" Vector* GetVelocity_140FAB9A0(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x140b681b0 symbol=ProjectileVelocity_140B681B0 status=cleaned name=CProjectile::ProjectileVelocity subsys=particles
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_140B681B0(Projectile* self, Vector* result, float time, float dt)
{
    if (self->checkSurface)
    {
        int index = self->index;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 11)) & 1)
            CalcAbsPosition_140D00790(self);
        if (void* surface = FindSurface_140B67C50(self, &self->origin, index))
        {
            SurfaceVelocity_140B67F80(self, result, surface, dt);
            return result;
        }
    }
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 12)) & 1)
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
} // namespace src_m2

// --- Merged from zq2p_script_base.cpp ---
namespace src_m3 {
namespace SQBaseLibrary
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQString : RefCounted
{
    byte reserved[0x10];
    void* state;
};
struct SQSharedState
{
    byte reserved[0x4048];
    void* strings;
};

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr(int val) : SQObject{0x5000002, 0, nullptr}
    {
        *reinterpret_cast<int*>(&_unVal) = val;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

struct VM
{
    byte reserved[0x60];
    SQSharedState* shared;
    byte reserved68[0x10];
    u32 top;
    byte reserved7C[0xc];
    SQObjectPtr* stack;
    byte reserved90[0x50];
    SQObjectPtr root;

    FORCEINLINE void Push(const SQObjectPtr& value)
    {
        u32 index = top++;
        stack[index] = value;
    }
};

struct Registration
{
    const char* name;
    void* function;
    const char* types;
    int args;
    bool variadic;
    int result;
};

extern "C" Registration g_BaseFunctions_141724610[];
extern "C" SQString* InternScriptString_140B34C60(void*, const char*, int);
extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" void RegisterClosure(VM*, const char*, void*, bool, void*);
extern "C" {
static DECOMP_NOINLINE void Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* function, int, bool flag, void* context, int)
{
    RegisterClosure(vm, name, function, flag, context);
}
}
extern "C" __declspec(dllexport) void KeepNativeRegistration(VM* vm, const char* name, void* function, bool flag, void* context)
{
    Miles_RegisterNative_141062AE0(vm, name, function, 0, flag, context, 0);
}

extern "C" int Miles_BindClosureType_1410627F0(VM*, u32, const char*, int, bool, const char*);
extern "C" void NewSlot_141064250(VM*, int);

static FORCEINLINE SQString* MakeString(SQSharedState* state, const char* text)
{
    auto* value = InternScriptString_140B34C60(state->strings, text, -1);
    value->state = state;
    return value;
}

// @decomp va=0x140b1ee40 symbol=RegisterScriptBase_140B1EE40 status=cleaned name=RegisterScriptBase subsys=particles
extern "C" DECOMP_NOINLINE void RegisterScriptBase_140B1EE40(VM* vm)
{
    vm->Push(vm->root);
    for (int i = 0; const char* name = g_BaseFunctions_141724610[i].name; ++i)
    {
        Registration& entry = g_BaseFunctions_141724610[i];
        SQ_PushString(vm, name, -1);
        Miles_RegisterNative_141062AE0(vm, entry.name, g_BaseFunctions_141724610[i].function, 0, false, nullptr, 0);
        Miles_BindClosureType_1410627F0(vm, g_BaseFunctions_141724610[i].result,
            g_BaseFunctions_141724610[i].types, g_BaseFunctions_141724610[i].args,
            g_BaseFunctions_141724610[i].variadic, nullptr);
        NewSlot_141064250(vm, -3);
    }

    vm->Push(MakeString(vm->shared, "_version_"));
    vm->Push(MakeString(vm->shared, "Squirrel 2.2.3 stable"));
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_charsize_"));
    vm->Push(1);
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_intsize_"));
    vm->Push(4);
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_floatsize_"));
    vm->Push(4);
    NewSlot_141064250(vm, -3);

    u32 pos = vm->top - 1;
    vm->top = pos;
    auto& last = vm->stack[pos];
    u32 oldType = last._type;
    last._type = 0x1000001;
    last._pad = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(oldType & 0x8000000)))
    {
        RefCounted* old = last._unVal;
        last._unVal = nullptr;
        if (--old->m_uiRef == 0)
            old->Release();
    }
    else
        last._unVal = nullptr;
}
}
} // namespace src_m3

// --- Merged from zqpt_addline.cpp ---
namespace src_m4 {
// Inserts or replaces a Squirrel debugger line breakpoint and sends an XML acknowledgement.

namespace
{
struct String
{
    union { char local[16]; char* heap; };
    size_t size, capacity;
    const char* Text() const { return capacity >= 16 ? heap : local; }
};
struct Breakpoint
{
    int line;
    String file;
    String expression;
};
struct Tree
{
    void* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0x28];
    Tree points;
    byte padA48[0xf14 - 0xa48];
    char buffer[1024];
    unsigned used;
};
extern "C" char g_Text_16A303CF0[];
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void Refresh_140B28870(Server*);
extern "C" const char g_CRLF_141334918[3];
extern "C" void** Find_140B29AD0(Tree*, void**, const void*);
extern "C" void** Erase_140B29BB0(Tree*, void**, void*);
struct InsertResult { void* item; bool added; };
// The insertion policy is passed by value and has no data members.
struct InsertTag {};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Breakpoint point;
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Node** InsertNode_140B2AE90(Tree*, Node**, bool, Node*, const Breakpoint*, InsertTag);

static FORCEINLINE bool Less(const Breakpoint& a, const Breakpoint& b)
{
    if (a.line < b.line)
        return true;
    return a.line == b.line && Compare_140466D30(a.file.Text(), b.file.Text()) < 0;
}

static DECOMP_NOINLINE InsertResult* Insert_140B2A760(Tree* tree, InsertResult* result, InsertTag,
                                                     const Breakpoint* point, InsertTag tag)
{
    Node* head = static_cast<Node*>(tree->head);
    Node* parent = head;
    Node* node = head->parent;
    bool left = true;
    while (!node->nil)
    {
        parent = node;
        left = Less(*point, node->point);
        node = left ? node->left : node->right;
    }
    Node* before = parent;
    if (left && parent != head->left)
    {
        if (parent->nil)
            before = parent->right;
        else if (!parent->left->nil)
        {
            before = parent->left;
            while (!before->right->nil)
                before = before->right;
        }
        else
        {
            while (!before->parent->nil && before == before->parent->left)
                before = before->parent;
            if (!before->nil)
                before = before->parent;
        }
    }
    if ((left && parent == head->left) || Less(before->point, *point))
    {
        Node* inserted;
        result->item = *InsertNode_140B2AE90(tree, &inserted, left, parent, point, tag);
        result->added = true;
    }
    else
    {
        result->item = before;
        result->added = false;
    }
    return result;
}

extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}


// @decomp va=0x140b27e60 symbol=AddLineBreakpoint_140B27E60 status=cleaned name=AddLineBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void AddLineBreakpoint_140B27E60(Server* self, const Breakpoint* key)
{
    {
        void* item;
        Find_140B29AD0(&self->points, &item, key);
        if (item != self->points.head)
            Erase_140B29BB0(&self->points, &item, item);
    }
    {
        InsertResult result;
        InsertTag tag;
        Insert_140B2A760(&self->points, &result, tag, key, tag);
    }
    self->depth = -1;
    Write(self, "<?xml version='1.0' encoding='utf-8'?>");
    StartElement_140B29370(self, "addbreakpoint");
    Format_1401DBD00(g_Text_16A303CF0, "%d", key->line);
    SetAttribute_140B294A0(self, "line", g_Text_16A303CF0);
    SetAttribute_140B294A0(self, "src", key->file.Text());
    SetAttribute_140B294A0(self, "expr", key->expression.Text());
    SQDbgServer_EndElem_140B296E0(self, "addbreakpoint");
    Write(self, g_CRLF_141334918);
    Flush(self);
    Refresh_140B28870(self);
}
} // namespace src_m4

// --- Merged from zqpt_destroy_object.cpp ---
namespace src_m5 {
// Particles: unlinks and frees a particle object instance.

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ParticleList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, reserved1C, count, allocated, last;
};
}
extern "C" ParticleList g_ParticleList_14236F1B0;

static DECOMP_NOINLINE void ParticleList_Unlink_140BCB2E0(void*, u16 index)
{
    auto& list = g_ParticleList_14236F1B0;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

extern "C" __declspec(selectany) int _fltused = 0x9875;
namespace ParticleObjectCleanup
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" byte g_ObjectTable_1414DB380[];
extern "C" byte g_MutexTable_1413AA328[];

struct Allocator
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
struct Mutex
{
    void* methods;
    int depth;
    int reserved;
    byte section[40];
    FORCEINLINE void Destroy()
    {
        methods = g_MutexTable_1413AA328;
        DeleteCriticalSection(section);
    }
};
struct TimedEntry
{
    int data[2];
    u16 prev, next;
};
struct TimedList
{
    float time, duration;
    TimedEntry* entries;
    u64 capacity;
    s64 growSize;
    u16 head, tail, freeHead, count, allocated, last;
    void* base;

    FORCEINLINE void Destroy()
    {
        if (last != 0xffff)
        {
            u16 i = head;
            while (i != 0xffff)
            {
                TimedEntry& item = entries[i];
                u16 next = item.next;
                _ReadBarrier();
                item.prev = i;
                item.next = next == 0xffff ? freeHead : next;
                i = next;
            }
            if (head != 0xffff)
                freeHead = head;
            head = tail = 0xffff;
            count = 0;
        }
        if (growSize < 0)
            return;
        if (entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(entries);
            entries = nullptr;
        }
        capacity = 0;
    }
};
struct Output { byte storage[40]; };
extern "C" void DestroyOutput_140D0D0C0(Output*);
struct ParticleObject
{
    void* methods;
    int flags;
    byte data[0x18];
    int values[3];
    int reserved;
    int status;
    void* link;
    byte pad40[0x34];
    int count;
    Output firstOutput, secondOutput;
    byte padC8[32];
    Mutex first, second;
    TimedList active, pending;
};

extern "C" u16 g_FreeHead_14236F1CC;
static FORCEINLINE void Detach(ParticleObject* self)
{
    auto& list = g_ParticleList_14236F1B0;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        ParticleList_Unlink_140BCB2E0(&list, index);
        list.nodes[index].next = g_FreeHead_14236F1CC;
        g_FreeHead_14236F1CC = index;
    }
}

// @decomp va=0x140b87360 symbol=DestroyParticleObject_140B87360 status=cleaned name=DestroyParticleObject subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleObject_140B87360(ParticleObject* self)
{
    self->methods = g_ObjectTable_1414DB380;
    Detach(self);
    self->pending.Destroy();
    self->active.Destroy();
    self->second.Destroy();
    self->first.Destroy();
    DestroyOutput_140D0D0C0(&self->secondOutput);
    DestroyOutput_140D0D0C0(&self->firstOutput);
}
}
} // namespace src_m5

// --- Merged from zqpt_init_object.cpp ---
namespace src_m6 {
// Particles: initializes a particle object and unlinks prior list state.

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ParticleList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}
extern "C" ParticleList g_ParticleList_14236F1B0;

static DECOMP_NOINLINE void ParticleList_Unlink_140BCB2E0(void*, u16 index)
{
    auto& list = g_ParticleList_14236F1B0;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

extern "C" __declspec(selectany) int _fltused = 0x9875;
namespace ParticleObjectInit
{
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void*, unsigned long);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" byte g_ObjectTable_1414DB380[];
extern "C" byte g_MutexTable_1413AA328[];
// Allocates an entry in g_ParticleList_14236F1B0.
extern "C" u16 UtlLinkedList16_AllocGlobal_140bcab80();

struct Mutex
{
    void* methods;
    int depth;
    int reserved;
    byte section[40];

    FORCEINLINE void Init()
    {
        methods = g_MutexTable_1413AA328;
        InitializeCriticalSectionAndSpinCount(section, 4000);
        EnterCriticalSection(section);
        depth = 0;
        LeaveCriticalSection(section);
    }
};

struct TimedList
{
    float time, duration;
    void* volatile entries;
    volatile u64 capacity;
    volatile s64 growSize;
    u16 head, tail, freeHead, count, allocated, last;
    void* base;

    FORCEINLINE void Init()
    {
        duration = 10.0f;
        entries = nullptr;
        capacity = 0;
        growSize = 0;
        base = entries;
        allocated = 0;
        last = 0xffff;
        head = 0xffff;
        tail = 0xffff;
        freeHead = 0xffff;
        count = 0;
        time = -3.402823466e+38f;
    }
};

extern "C" byte g_OutputMethods_1414DA970[];
struct Output
{
    void* volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init()
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = g_OutputMethods_1414DA970;
    }
};

struct ParticleObject
{
    void* methods;
    int flags;
    byte data[0x18];
    int values[3];
    int reserved;
    int status;
    void* link;
    byte pad40[0x34];
    int count;
    Output firstOutput, secondOutput;
    byte padC8[32];
    Mutex first, second;
    TimedList active, pending;
};

static FORCEINLINE void Attach(ParticleObject* self)
{
    auto& list = g_ParticleList_14236F1B0;
    u16 index = UtlLinkedList16_AllocGlobal_140bcab80();
    if (index == 0xffff)
        return;
    ParticleList_Unlink_140BCB2E0(&list, index);
    Node& node = list.nodes[index];
    node.next = 0xffff;
    u16 prev = list.tail;
    node.prev = prev;
    list.tail = index;
    if (prev == 0xffff)
        list.head = index;
    else
        list.nodes[prev].next = index;
    ++list.count;
    list.nodes[index].object = self;
}

// @decomp va=0x140b87100 symbol=InitParticleObject_140B87100 status=cleaned name=InitParticleObject subsys=particles
extern "C" DECOMP_NOINLINE ParticleObject* InitParticleObject_140B87100(ParticleObject* self)
{
    self->flags = 0;
    self->values[2] = self->values[1] = self->values[0] = 0;
    self->methods = g_ObjectTable_1414DB380;
    self->link = nullptr;
    self->status = 0;
    self->count = 0;
    self->firstOutput.Init();
    self->secondOutput.Init();
    self->first.Init();
    self->second.Init();
    self->active.Init();
    self->pending.Init();
    Attach(self);
    return self;
}
}
} // namespace src_m6

// --- Merged from zqpt_model_render_data.cpp ---
namespace src_m7 {
// Particles: allocates model render data for C_OP_RenderModels.

namespace
{
struct RendererEntry
{
    byte reserved[8];
    struct InstanceData
    {
        void* particles;
        int handle;
    }* data;
    u16 renderer, flags;
};

struct ParticleCollection
{
    byte reserved[0x5c];
    u32 count;
};

struct RenderBackend
{
    struct Methods
    {
        void* reserved[44];
        u32 (*GetStride)(RenderBackend*);
    }* methods;
};

struct ParticleManager
{
    byte reserved[0x1a0];
    RenderBackend* backend;
};

extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" RendererEntry::InstanceData* (*g_AllocParticleData_14C1DF350)(u32, byte);
}

// @decomp va=0x140af9550 symbol=AllocateModelRenderData_140AF9550 status=cleaned name=C_OP_RenderModels::AllocateModelRenderData subsys=particles
extern "C" DECOMP_NOINLINE bool AllocateModelRenderData_140AF9550(const void*, RendererEntry* entry,
    const void*, const ParticleCollection* collection, u32 flags)
{
    if ((flags & 0x28000002) == 0)
        return false;

    ParticleManager* manager = g_ParticleManager_14D4E6D68;
    entry->flags |= 6;
    RenderBackend* backend = manager->backend;
    u32 stride = backend->methods->GetStride(backend);
    entry->data = g_AllocParticleData_14C1DF350(16 + collection->count * stride, 0xf3);
    entry->data->particles = entry->data + 1;
    entry->data->handle = -1;
    return true;
}
} // namespace src_m7
