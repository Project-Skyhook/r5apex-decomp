// @decomp-ltcg
// Prepares paired weapon event arguments, updates state, and dispatches the callback.
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponCallbacks
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    u64 tag;
    Ref* ref;
};
struct VM
{
    byte pad[0x60];
    byte* shared;
    byte pad2[0x10];
    u32 top;
    byte pad3[0xc];
    Object* stack;

    FORCEINLINE void Pop()
    {
        unsigned index = top - 1;
        top = index;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Object), u64(stack), &address);
        Object& value = *reinterpret_cast<Object*>(address);
        u32 type = value.tag;
        value.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
        {
            Ref* ref = value.ref;
            value.ref = nullptr;
            _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
            if (!ref->refs)
                ref->Release();
        }
        else
            value.ref = nullptr;
    }
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    byte pad[0x1678];
    void* callbacks[1];
};
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172C944[][6];
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Prepare_14100B0C0(void*, void*, byte, int, int);

static FORCEINLINE int Callback(Weapon* self, int method)
{
    short kind = 0;
    ScriptArg result;
    result.type = 0;
    void* data = nullptr;
    result.object = nullptr;
    if (self->callbacks[method])
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        VM* vm = g_ScriptVM_14D4EA680->vm;
        Object object = vm->stack[vm->top - 1];
        ScriptArg args[2];
        args[0].object = self ? ScriptHandle_140B5EB70(self) : nullptr;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[method], args, 2, &result, nullptr);
        kind = result.kind;
        data = result.object;
    }
    for (int remaining = 1; remaining > 0; --remaining)
        g_ScriptVM_14D4EA680->vm->Pop();
    int answer = 1;
    if (kind)
    {
        switch (kind)
        {
        case 0: answer = 0; break;
        case 1: answer = int(result.number); break;
        case 5: answer = result.integer; break;
        case 6: answer = result.value; break;
        }
    }
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4EA680->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}

extern "C" void SetState_141007750(Weapon*, int);

// @decomp va=0x141020060 symbol=DispatchPair_141020060 status=cleaned name=DispatchPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int DispatchPair_141020060(Weapon* self, int method, void* first, void* second, const int* parameters)
{
    int a = 0, b = 0;
    if (parameters)
    {
        a = parameters[0];
        b = parameters[1];
    }
    Prepare_14100B0C0(first, second, 0, a, b);
    SetState_141007750(self, 9);
    return Callback(self, method);
}
}

