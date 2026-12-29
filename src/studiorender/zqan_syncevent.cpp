// Sync an animation script event.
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
struct Data { byte pad[0x104]; char value[256], name[256]; float start,end; };
struct Sync { u32 handle; char name[64]; int sequence; float start,end; };
struct Actor { byte pad[0xf2c]; int sequence; byte gap[0x12a8-0xf30]; Sync* sync[8]; int count; };
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" Value* g_Callback_141722688;
extern "C" void Invoke_141055F90(ScriptVM*,int,bool);
extern "C" void PushString_141061B50(VM*,const char*,int);
extern "C" int g_Index_142317528;
extern "C" void SetMember_1410633B0(VM*,int);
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
// @decomp va=0x1407cd930 symbol=SyncEvent_1407CD930 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SyncEvent_1407CD930(Actor* self,Data* data,Event* event)
{
    auto* vm = g_ScriptVM_14D4D9700->vm;
    PushObject(vm,*g_Callback_141722688);
    PushNull(vm);
    PushObject(vm,event->object);
    PushString_141061B50(vm,data->value,-1);
    SetMember_1410633B0(vm,g_Index_142317528);
    Invoke_141055F90(g_ScriptVM_14D4D9700,2,false);
    Pop(vm);
    for (int i=0;i<self->count;++i)
    {
        auto* sync = self->sync[i];
        if (sync && !strcmp(sync->name,data->name))
        {
            sync->start = data->start;
            sync->end = data->end;
            sync->sequence = self->sequence;
        }
    }
}
