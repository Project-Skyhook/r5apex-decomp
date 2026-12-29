// Release an animation script event.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

namespace
{
struct ScriptVM { void* table; VM* vm; };
struct Event { byte pad[0x180]; Value object; };
struct Actor { byte pad[0x11d8]; Event* events[8]; int count; };
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" Value* g_Callback_141722668;
extern "C" void Invoke_141055F90(ScriptVM*,int,bool);
extern "C" void Unlink_140B34440(void*,Value*);
extern "C" void Delete_14117FCF0(Event*,size_t);
static FORCEINLINE void PushObject(VM* vm,const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot,tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}
static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = vm->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}
}
// @decomp va=0x1407cd5b0 symbol=RemoveScriptEvent_1407CD5B0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RemoveScriptEvent_1407CD5B0(Actor* self,int index)
{
    auto* event = self->events[index];
    auto* vm = g_ScriptVM_14D4D9700->vm;
    PushObject(vm,*g_Callback_141722668);
    PushNull(vm);
    PushObject(vm,event->object);
    Invoke_141055F90(g_ScriptVM_14D4D9700,2,false);
    if (event->object.type & 0x8000000)
        Unlink_140B34440(reinterpret_cast<byte*>(vm->shared)+0x4050,&event->object);
    for (int remaining=1; remaining>0; --remaining)
        Pop(vm);
    Delete_14117FCF0(event,sizeof(Event));
    self->events[index] = self->events[--self->count];
    self->events[self->count] = nullptr;
}
