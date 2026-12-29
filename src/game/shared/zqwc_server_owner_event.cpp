// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



namespace
{
struct ScriptArg
{
    union { void* object; bool value; int number; float real; };
    int pad;
    union { int type; struct { short flags; short kind; }; };
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);


extern "C" int g_CallbackSeeds_14172C944[][6];

static DECOMP_NOINLINE bool CallWeaponMethod_140FFFD20(byte* self, int method, int, ScriptArg* result, ScriptArg* input, bool top)
{
    void** callbacks = reinterpret_cast<void**>(self + 0x1678);
    if (!callbacks[method])
        return false;
    if (g_Seed_141725118 != -1)
    {
        int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[method][0], 0);
        g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
    }
    void* context = nullptr;
    if (top)
    {
        byte* vm = Field<byte*>(static_cast<byte*>(g_ScriptVM_14D4EA680), 8);
        ScriptArg object = Field<ScriptArg*>(vm, 0x88)[Field<unsigned>(vm, 0x78) - 1];
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].object = handle;
        args[0].type = 0x230000;
        args[1].object = &object;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else if (input)
    {
        alignas(16) ScriptArg arg = *input;
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg args[2];
        args[0].type = 0x230000;
        args[0].object = handle;
        args[1] = arg;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], args, 2, result, context);
    }
    else
    {
        void* handle = self ? ScriptHandle_140B5EB70(self) : context;
        ScriptArg arg;
        arg.type = 0x230000;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, callbacks[method], &arg, 1, result, context);
    }
    return true;
}


namespace ServerOwnerEvent
{
__declspec(dllexport) bool Dispatch(byte* self, int method, ScriptArg* result, ScriptArg* input, bool top)
{
    return CallWeaponMethod_140FFFD20(self, method, 0, result, input, top);
}

struct VM
{
    byte gap[0x78];
    unsigned top;
    byte pad[12];
    ScriptArg* stack;
};
extern "C" void SetOwner_141000020(byte*,byte*);
extern "C" void SetTime_140FEA8A0(byte*,float);
extern "C" void Start_141063280(VM*,int);
extern "C" void Push_140B38340(VM*,byte*);
extern "C" void Bind_1410633B0(VM*,int);
extern "C" int g_Event_1427D4F28;
extern "C" int g_Old_1427D4EF8;
extern "C" int g_New_1427D4ED8;

struct Object
{
    void (**vtable)(Object*);
    unsigned refs;
};
struct Slot
{
    u64 type;
    Object* object;
};


template<class T> FORCEINLINE void Clear(byte* self, size_t offset)
{
    T& value = Field<T>(self,offset);
    if (value!=T())
    {
        byte* state = self+0x1258;
        Field<void(**)(byte*,void*)>(state,0)[0](state,&value);
        value=T();
    }
}

FORCEINLINE bool IsOwner(byte* player)
{
    return player && Field<bool(**)(byte*)>(player,0)[0x2e8/8](player);
}

FORCEINLINE bool IsPlayer(byte* player)
{
    return Field<bool(**)(byte*)>(player,0)[0x230/8](player);
}

// @decomp va=0x1410001a0 symbol=OwnerEvent_1410001A0 status=cleaned name=OwnerEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OwnerEvent_1410001A0(byte* self,byte* oldOwner,byte* owner)
{
    if (IsOwner(oldOwner))
    {
        Clear<bool>(self,0x129b);
        Clear<bool>(self,0x1294);
        Clear<bool>(self,0x1295);
        Clear<bool>(self,0x1298);
        Clear<bool>(self,0x1297);
        Clear<bool>(self,0x1299);
        Clear<float>(self,0x1290);
        Clear<bool>(self,0x12ac);
    }
    SetOwner_141000020(self,owner && Field<bool(**)(byte*)>(owner,0)[0x2e8/8](owner) ? owner : nullptr);
    if (oldOwner && IsPlayer(oldOwner))
    {
        byte* p = IsPlayer(oldOwner) ? oldOwner : nullptr;
        Field<void(**)(byte*,byte*)>(p,0)[0xec8/8](p,self);
        SetTime_140FEA8A0(self,0.f);
    }
    if (owner && IsPlayer(owner))
    {
        byte* p = IsPlayer(owner) ? owner : nullptr;
        Field<void(**)(byte*,byte*)>(p,0)[0xed0/8](p,self);
    }
    if (Field<void*>(self,0x1690))
    {
        VM* vm = Field<VM*>(static_cast<byte*>(g_ScriptVM_14D4EA680),8);
        Start_141063280(vm,g_Event_1427D4F28);
        Push_140B38340(vm,oldOwner);
        Bind_1410633B0(vm,g_Old_1427D4EF8);
        Push_140B38340(vm,owner);
        Bind_1410633B0(vm,g_New_1427D4ED8);
        CallWeaponMethod_140FFFD20(self,3,0,nullptr,nullptr,true);
        unsigned index = vm->top - 1;
        vm->top = index;
        Slot& slot = reinterpret_cast<Slot*>(vm->stack) [index];
        unsigned type = unsigned(slot.type);
        slot.type = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type&0x8000000)))
        {
            Object* object = slot.object;
            slot.object = nullptr;
            _addcarry_u32(0,object->refs,0xffffffffu,&object->refs);
            if (!object->refs)
                object->vtable[1](object);
        }
        else
            slot.object = nullptr;
    }
}
}


