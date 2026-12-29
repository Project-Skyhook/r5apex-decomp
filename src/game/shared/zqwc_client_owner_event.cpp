// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponOwnerEvent
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x78];
    unsigned top;
    byte space[12];
    ScriptArg* stack;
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
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_141723EA4[];

static DECOMP_NOINLINE bool ClientIndexed_140A3B9C0(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723EA4[index].id, 0);
        table[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4D9700->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? ScriptHandle_1407D9330(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, args, 2, result, nullptr);
        return true;
    }
    else
    {
        union
        {
            ScriptArg arg;
            __declspec(align(16)) ScriptArg value;
        };
        if (extra)
        {
            value = *extra;

            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            args[0].type = 0x230000;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? ScriptHandle_1407D9330(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, arguments, count, result, nullptr);
        return true;
    }
}
extern "C" __declspec(dllexport) bool Dispatch_WeaponOwnerEvent(Weapon* self, int index, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    return ClientIndexed_140A3B9C0(self,index,nullptr,result,extra,stacked);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" void Reset_140A4D770(Weapon*);
extern "C" void Assign_140A4D8F0(Weapon*,Weapon*);
extern "C" void Start_141063280(VM*,int);
extern "C" void Push_1405A8EB0(VM*,Weapon*);
extern "C" void Bind_1410633B0(VM*,int);
extern "C" volatile int g_Event_1427D4F28;
extern "C" int g_Old_1427D4EF8;
extern "C" int g_New_1427D4ED8;
extern "C" void Refresh_14062E610(Weapon*);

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

// @decomp va=0x140a3bcd0 symbol=OwnerEvent_140A3BCD0 status=cleaned name=OwnerEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OwnerEvent_140A3BCD0(Weapon* self,Weapon* oldOwner,Weapon* owner)
{
    Reset_140A4D770(self);
    Assign_140A4D8F0(self,oldOwner);
    byte* previous = Resolve(self->Field<unsigned>(0x2a68));
    self->Field<unsigned>(0x2a68) = owner ? owner->Field<unsigned>(8) : ~0u;
    if (self->callbacks[3])
    {
        self->Field<byte* volatile>(0x2a90) = previous;
        self->Field<volatile bool>(0x2a88) = true;
        VM* vm = g_ScriptVM_14D4D9700->vm;
        Start_141063280(vm,g_Event_1427D4F28);
        Push_1405A8EB0(vm,oldOwner);
        Bind_1410633B0(vm,g_Old_1427D4EF8);
        Push_1405A8EB0(vm,owner);
        Bind_1410633B0(vm,g_New_1427D4ED8);
        if (oldOwner && oldOwner->Field<bool(**)(Weapon*)>(0)[0x4b8/8](oldOwner) && oldOwner->Field<bool>(0x3a92))
            ClientIndexed_140A3B9C0(self,3,nullptr,nullptr,nullptr,true);
        ClientIndexed_140A3B9C0(self,3,nullptr,nullptr,nullptr,true);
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
        self->Field<bool>(0x2a88)=false;
        self->Field<byte*>(0x2a90)=nullptr;
    }
    self->Field<bool>(0x98e)=true;
    Weapon* linked = self->Field<Weapon*>(0x2a80);
    if (linked)
    {
        linked->Field<bool>(0x98e)=true;
        linked->Field<bool>(0x1300)=true;
        Refresh_14062E610(linked);
    }
}
}


