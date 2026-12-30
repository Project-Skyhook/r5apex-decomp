// Squirrel VM reference-counted value, array, and thread stack natives
#include "tier0/platform.h"
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct ArrayStorage
{
    u8 pad[0x40];
    int category;
    u32 reserved;
    Value* data;
    int count;
    u32 capacity;
};

static FORCEINLINE void ReleaseValue(RefCounted* old)
{
    --old->refs;
    if (!old->refs)
        old->Release();
}

// Take the incoming reference first, since both values can share an object.
static FORCEINLINE void CopyValue(Value& dst, const Value& src)
{
    if (src.type & 0x08000000)
        ++src.object->refs;
    if (dst.type & 0x08000000)
    {
        RefCounted* old = dst.object;
        dst = src;
        ReleaseValue(old);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE Value* Slot(Value* base, u32 index)
{
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(base), &address);
    return reinterpret_cast<Value*>(address);
}

static FORCEINLINE void PushCopy(VM* vm, const Value& value)
{
    Value* out = Slot(vm->stack, vm->top++);
    CopyValue(*out, value);
}
}

extern "C" int SQ_Collect_140B334A0(SharedState* shared);
extern "C" int SQ_Throw_1410651E0(VM* vm, const char* text);
extern "C" VM* SQ_NewThread_141061660(VM*, int);
extern "C" Value* SQ_Resize_14108D990(Value*, u32, u32, int);

// @decomp va=0x140b1d1a0 symbol=SQValue_InitNull status=cleaned name=SQValue_InitNull subsys=particles
extern "C" DECOMP_NOINLINE Value* SQValue_InitNull(Value* self)
{
    self->tag = 0x01000001;
    std::memset(&self->object, 0, sizeof(self->object));
    return self;
}

// @decomp va=0x140b1d210 symbol=SQValue_DropRef status=cleaned name=SQValue_DropRef subsys=particles
extern "C" DECOMP_NOINLINE void SQValue_DropRef(Value* self)
{
    if ((self->type & 0x08000000) && !--self->object->refs)
        self->object->Release();
}

// @decomp va=0x140b1d2d0 symbol=SQValue_Assign status=cleaned name=SQValue_Assign subsys=particles
extern "C" DECOMP_NOINLINE Value* SQValue_Assign(Value* self, const Value* other)
{
    CopyValue(*self, *other);
    return self;
}

// @decomp va=0x140b1d320 symbol=SQStack_PushCopy status=cleaned name=SQStack_PushCopy subsys=particles
extern "C" DECOMP_NOINLINE void SQStack_PushCopy(VM* vm, const Value* source)
{
    PushCopy(vm, *source);
}

// @decomp va=0x140b1d6b0 symbol=SQArray_CopyAt status=cleaned name=SQArray_CopyAt subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_CopyAt(ArrayStorage* array, int index, Value* out)
{
    if (index < array->count)
    {
        CopyValue(*out, *Slot(array->data, static_cast<u32>(index)));
        return true;
    }
    return false;
}

// @decomp va=0x140b1d8c0 symbol=SQArray_Shrink status=cleaned name=SQArray_Shrink subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Shrink(ArrayStorage* array)
{
    const u32 threshold = static_cast<volatile ArrayStorage*>(array)->capacity / 4;
    if (u32(array->count) > threshold)
        return;
    const u32 count = static_cast<volatile ArrayStorage*>(array)->count;
    if (count > 4)
    {
        const u32 size = static_cast<int>(count) != 0 ? count : 4;
        array->data = SQ_Resize_14108D990(array->data, array->capacity * 16, size * 16, array->category);
        array->capacity = size;
    }
}

// @decomp va=0x140b1dc10 symbol=SQStack_Collect status=cleaned name=SQStack_Collect subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_Collect(VM* vm)
{
    Value value;
    value.tag = 0x05000002;
    std::memset(&value.object, 0, sizeof(value.object));
    value.integer = SQ_Collect_140B334A0(vm->shared);
    PushValue(vm, value);
    return 1;
}

// @decomp va=0x140b1dc90 symbol=SQStack_PushRootTable status=cleaned name=sq_pushroottable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int SQStack_PushRootTable(VM* vm)
{
    const Value& root = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm) + 0xe0);
    PushCopy(vm, root);
    return 1;
}

// @decomp va=0x140b1dd00 symbol=SQStack_PushSharedTable status=cleaned name=SQStack_PushSharedTable subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_PushSharedTable(VM* vm)
{
    const Value& table = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm->shared) + 0x40e8);
    PushCopy(vm, table);
    return 1;
}

// @decomp va=0x140b1ea30 symbol=SQStack_NewThread status=cleaned name=SQStack_NewThread subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_NewThread(VM* vm)
{
    auto* closure = reinterpret_cast<byte*>(vm->args[1].object);
    auto* function = *reinterpret_cast<byte**>(closure + 0x58);
    int size = 2 * *reinterpret_cast<int*>(function + 0x84) + 2;
    VM* thread = SQ_NewThread_141061660(vm, size < 12 ? 12 : size);
    PushCopy(thread, *Slot(vm->stack, vm->top - 2));
    return 1;
}

// @decomp va=0x140b1edc0 symbol=SQStack_PushThread status=cleaned name=SQStack_PushThread subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_PushThread(VM* vm)
{
    auto* thread = reinterpret_cast<RefCounted*>(vm);
    _addcarry_u32(0, thread->refs, 1, &thread->refs);
    Value value;
    value.type = 0x08001000;
    value.object = thread;
    PushCopy(vm, value);
    if (!--thread->refs)
        thread->Release();
    return 1;
}

// @decomp va=0x140b1fe20 symbol=SQStack_ArrayTop status=cleaned name=SQStack_ArrayTop subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_ArrayTop(VM* vm)
{
    auto* array = reinterpret_cast<ArrayStorage*>(vm->args[0].object);
    if (array->count > 0)
    {
        PushCopy(vm, *Slot(array->data, static_cast<u32>(array->count - 1)));
        return 1;
    }
    return SQ_Throw_1410651E0(vm, "top() on an empty array");
}

// @decomp va=0x140b20010 symbol=SQ_ArrayFastRemove_140B20010 status=cleaned name=SQ_ArrayFastRemove subsys=vscript
extern "C" DECOMP_NOINLINE int SQ_ArrayFastRemove_140B20010(VM* vm)
{
    const int index = vm->args[1].integer;
    auto* array = reinterpret_cast<ArrayStorage*>(vm->args[0].object);
    int& count = array->count;
    if (index < 0 || index >= count)
        return SQ_Throw_1410651E0(vm, "index out of range");

    const u32 last = --count;
    Value& dst = array->data[static_cast<u32>(index)];
    const Value& src = array->data[last];
    if (src.type & 0x08000000)
        ++src.object->refs;
    ReplaceSlot(dst, src);

    Value& tail = array->data[static_cast<u32>(array->count)];
    if ((tail.type & 0x08000000) && --tail.object->refs == 0)
        tail.object->Release();
    return 0;
}
