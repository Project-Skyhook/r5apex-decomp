#include "vscript/script_reference_flag.h"
#include "vscript/script_numeric.h"
#include "tier0/memalloc.h"

namespace ClientStringArray
{
using namespace ScriptNumeric;
struct Script { void* methods; VM* vm; };
struct Array { byte data[0x50]; int size; };
extern "C" Script* GetScript_140C44B60();
extern "C" void PushInteger_141061C70(VM*, int);
extern "C" void GetItem_141064850(VM*, int);
extern "C" bool ProcessStrings_14032F8D0(const char**, int);

static FORCEINLINE void FreeStrings(const char** strings)
{
    IMemAlloc* memory = MemAlloc_Get();
    memory->FreeImpl(strings);
}

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& value = vm->stack[index];
    const ReferenceFlag previous(value.type);
    value.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = value.object;
        value.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        value.object = nullptr;
}

// @decomp va=0x14082d5c0 symbol=ReadStringArray_14082D5C0 status=cleaned name=ReadStringArray subsys=client_entities
extern "C" DECOMP_NOINLINE bool ReadStringArray_14082D5C0(void* self)
{
    if (self)
    {
        SharedState* shared = GetScript_140C44B60()->vm->shared;
        VM* vm = *reinterpret_cast<VM**>(shared->pad + 0x4250);
        if (vm->args[1].type != 0x08000040)
        {
            SQ_ReportError_1408DDB70("parameter is not an array of strings!");
            goto failure;
        }
        int count = reinterpret_cast<Array*>(vm->args[1].object)->size;
        if (count <= 0)
            goto failure;
        IMemAlloc* memory = MemAlloc_Get();
        const char** strings = static_cast<const char**>(memory->AllocImpl(sizeof(char*) * count));
        for (int i = 0; i < count; ++i)
        {
            PushInteger_141061C70(vm, i);
            GetItem_141064850(vm, 2);
            if (vm->stack[vm->top - 1].type != 0x08000010)
            {
                if (strings)
                    FreeStrings(strings);
                goto failure;
            }
            strings[i] = vm->stack[vm->top - 1].stringObject + 0x40;
            Pop(vm);
        }
        if (!strings)
            goto failure;
        bool result = ProcessStrings_14032F8D0(strings, count);
        FreeStrings(strings);
        return result;
    }
failure:
    return false;
}
}
