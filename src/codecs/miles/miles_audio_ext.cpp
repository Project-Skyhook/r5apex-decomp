// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include "vscript/script_numeric.h"
#include <cstdarg>

// --- Merged from am1_append_token.cpp ---
namespace src_u0 {
// Source Engine codecs/miles: Regex_AppendAtom implementation.

namespace
{
struct Atom
{
    int kind;
    int first;
    int last;
    int next;
};
struct Pattern
{
    u8 reserved[0x20];
    Atom* atoms;
    int capacity;
    int count;
    int captureCount;
};
extern "C" Atom* Grow_14108D990(Atom*, u32, u32, int);
}

// @decomp va=0x14105dfd0 symbol=Append_14105DFD0 status=cleaned name=Regex_AppendAtom subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Append_14105DFD0(Pattern* pattern, int kind, int context)
{
    Atom atom;
    atom.kind = kind;
    std::memset(reinterpret_cast<u8*>(&atom) + sizeof(atom.kind), 0xff, sizeof(Atom) - sizeof(atom.kind));
    if (kind == 0x102)
        atom.last = pattern->captureCount++;

    if (pattern->capacity < pattern->count + 1)
    {
        const int capacity = pattern->capacity;
        pattern->capacity = 2 * capacity;
        pattern->atoms = Grow_14108D990(pattern->atoms, capacity * sizeof(Atom), pattern->capacity * sizeof(Atom), context);
    }

    pattern->atoms[pattern->count] = atom;
    return pattern->count++;
}
} // namespace src_u0

// --- Merged from am1_class_member_large.cpp ---
namespace src_u1 {
// Source Engine codecs/miles: Miles_GetClassMember implementation.

namespace
{
using namespace ScriptNumeric;
struct Member
{
    Value value;
    Value attributes;
};
struct Class
{
    byte pad[0x40];
    void* members;
    byte reserved[0x10];
    Member* fields;
    byte gap[0x10];
    Member* methods;
};
struct Instance
{
    byte pad[0x48];
    Class* cls;
    byte reserved[0x18];
    Value values[1];
};
extern "C" bool Get_140B373C0(void*, const Value*, Value*);
extern "C" void Assign_140B1D2D0(Value*, const Value*);
}

// @decomp va=0x141061380 symbol=Miles_GetClassMember_141061380 status=cleaned name=Miles_GetClassMember subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_GetClassMember_141061380(Class* cls, const Value* key, Value* result)
{
    if (!Get_140B373C0(cls->members, key, result))
        return false;
    unsigned member = static_cast<volatile Value*>(result)->integer;
    size_t offset = sizeof(Member) * (member & 0xffffff);
    Member* entries = (member & 0x2000000) ? cls->fields : cls->methods;
    Assign_140B1D2D0(result, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(entries))) + offset));
    return true;
}
} // namespace src_u1

// --- Merged from am1_compile_buffer.cpp ---
namespace src_u2 {
// Source Engine codecs/miles: Miles_CompileBuffer implementation.

namespace
{
using namespace ScriptNumeric;
struct Input
{
    const char* start;
    const char* end;
    const char* cursor;
};
extern "C" void Begin_141068E60(void*, VM*, Input*, const char*);
extern "C" bool Compile_141069520(void*, bool, void*, int, void*, int);
}

// @decomp va=0x141065fe0 symbol=Miles_CompileBuffer_141065FE0 status=cleaned name=Miles_CompileBuffer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_CompileBuffer_141065FE0(VM* vm, const char* buffer, int size, const char* filename)
{
    Input input;
    input.start = buffer;
    input.end = buffer + size;
    input.cursor = buffer;
    void* compiler = *reinterpret_cast<void**>(vm->shared->pad + 0x4238);
    Begin_141068E60(compiler, vm, &input, filename);
    const int context = *reinterpret_cast<int*>(vm->shared->pad + 0x4430);
    return Compile_141069520(compiler, false, nullptr, context, nullptr, -1) ? 0 : -1;
}
} // namespace src_u2

// --- Merged from am1_describe_instance_large.cpp ---
namespace src_u3 {
// Source Engine codecs/miles: SQInstance::Describe implementation.

namespace
{
using namespace ScriptNumeric;

struct Class
{
    byte pad[0x60];
    int count;
    byte reserved[0x4c];
    Value name;
};

struct Instance
{
    byte pad[0x38];
    SharedState* state;
    void* delegate;
    Class* cls;
    byte reserved[0x18];
    Value values[1];
};

extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(SharedState*, Value*, char*, int, int, int);
}

// @decomp va=0x141067a90 symbol=Miles_DescribeInstance_141067A90 status=cleaned name=SQInstance::Describe subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_DescribeInstance_141067A90(Instance* inst, char* output, int size, int flags, int depth)
{
    char* start = output;
    char* end = output + size;
    if (!inst->cls)
        output += Format_14047CBE0(output, end - output, "/*instance of unknown class*/ []");
    else
    {
        if (inst->cls->name.type == 0x1000001)
            output += Format_14047CBE0(output, end - output, "/*instance of unnamed class*/ [");
        else
            output += Format_14047CBE0(output, end - output, "/*instance*/ %s [", inst->cls->name.stringObject + 64);
        for (int i = 0; i < inst->cls->count; ++i)
        {
            if (i > 0)
                output += Format_14047CBE0(output, end - output, ", ");
            output += DescribeValue_140B2BEE0(inst->state, &inst->values[i], output, int(end - output), flags, depth + 1);
        }
        output += Format_14047CBE0(output, end - output, "]");
    }
    return int(output - start);
}
} // namespace src_u3

// --- Merged from am1_dispatch_script_error.cpp ---
namespace src_u4 {
// Source Engine codecs/miles: Miles_DispatchScriptError implementation.

struct SQCompiler;
extern "C" __declspec(noreturn) void SQCompiler_ErrorV(SQCompiler*, const char*, va_list);

// @decomp va=0x141068fa0 symbol=Miles_DispatchScriptError_141068FA0 status=cleaned name=Miles_DispatchScriptError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void Miles_DispatchScriptError_141068FA0(SQCompiler* compiler, const char* format, va_list args)
{
    SQCompiler_ErrorV(compiler, format, args);
}
} // namespace src_u4

// --- Merged from am1_expression_side_effects.cpp ---
namespace src_u5 {
// Source Engine codecs/miles: Miles_ExpressionHasSideEffects and Miles_RequireSideEffects implementations.

namespace
{
struct Compiler;
struct Node
{
    int kind;
    int flags;
    int childCount;
    u8 reserved[0x24];
    Node* children[1];
};
struct NodeProperties
{
    u8 hasSideEffects;
    u8 flags;
};
extern "C" const NodeProperties NodeProperties_1413201D1[];
extern "C" __declspec(noreturn) void NodeError_141068FD0(Compiler*, const Node*, const char*, ...);
}

// @decomp va=0x14107a5c0 symbol=Miles_ExpressionHasSideEffects_14107A5C0 status=cleaned name=Miles_ExpressionHasSideEffects subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_ExpressionHasSideEffects_14107A5C0(Compiler* compiler, const Node* node)
{
    if (NodeProperties_1413201D1[node->kind].hasSideEffects)
        return true;
    for (int index = 0; index < node->childCount; ++index)
    {
        if (Miles_ExpressionHasSideEffects_14107A5C0(compiler, node->children[index]))
            return true;
    }
    return false;
}

// @decomp va=0x14107e7c0 symbol=Miles_RequireSideEffects_14107E7C0 status=cleaned name=Miles_RequireSideEffects subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RequireSideEffects_14107E7C0(Compiler* compiler, const Node* node)
{
    const int kind = node->kind;
    if (NodeProperties_1413201D1[kind].hasSideEffects || !kind)
        return;
    if (kind != 0x1a)
        NodeError_141068FD0(compiler, node, "Expression evaluates to a value that doesn't do anything");
    for (int index = 0; index < node->childCount; ++index)
        Miles_RequireSideEffects_14107E7C0(compiler, node->children[index]);
}
} // namespace src_u5

// --- Merged from am1_finalize_instruction.cpp ---
namespace src_u6 {
// Source Engine codecs/miles: Miles_FinalizeInstruction implementation.

namespace
{
struct Instruction
{
    int operation;
    int operand;
    u64 payload;
};
struct Generator
{
    u8 reserved[0x4400];
    Instruction* instructions;
    u32 count;
    u8 padding[0x1c];
    u32 first;
};
struct Compiler
{
    void* methods;
    Generator* generator;
};
extern "C" void Finish_1410856E0(Generator*);
}

// @decomp va=0x141078d40 symbol=Miles_FinalizeInstruction_141078D40 status=cleaned name=Miles_FinalizeInstruction subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_FinalizeInstruction_141078D40(Compiler* compiler)
{
    Generator* generator = compiler->generator;
    const u32 index = generator->count - 1;
    if (generator->first <= index)
    {
        Instruction& instruction = generator->instructions[index];
        if (instruction.operation == 0x29 || instruction.operation == 0x26)
        {
            instruction.operation = 0x65;
            generator = compiler->generator;
        }
    }

    Finish_1410856E0(generator);
}
} // namespace src_u6

// --- Merged from am1_find_expression_error.cpp ---
namespace src_u7 {
// Source Engine codecs/miles: FindError implementation.

namespace
{
struct Compiler;
struct Node
{
    int kind;
    int flags;
    int childCount;
    u8 reserved[0x24];
    Node* children[1];
};
}

// @decomp va=0x141076760 symbol=FindError_141076760 status=cleaned name=FindError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* FindError_141076760(Compiler* compiler, Node* node)
{
    for (int index = 0; index < node->childCount; ++index)
    {
        Node* child = node->children[index];
        if (child->kind == 5)
            continue;
        Node* result = FindError_141076760(compiler, child);
        if (result)
            return result;
    }
    return nullptr;
}
} // namespace src_u7

// --- Merged from am1_miles_log.cpp ---
namespace src_u8 {
// Source Engine codecs/miles: CSOM_LogFunc implementation.

extern char g_MilesLog_165600B60[1024];
extern bool g_MilesLogMuted_1655B9600;
extern bool g_MilesBuildMismatch_1655B9618;
extern "C" int FormatMilesLog_1402F33E0(char*, size_t, const char*, ...);

// @decomp va=0x140952cf0 symbol=Miles_Log_140952CF0 status=cleaned name=CSOM_LogFunc subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_Log_140952CF0(void*, const char* message)
{
    if (std::strstr(message, "Build Tag mismatch") || std::strstr(message, "mismatched build tag"))
        g_MilesBuildMismatch_1655B9618 = true;

    if (!g_MilesLogMuted_1655B9600)
    {
        char* write = g_MilesLog_165600B60 + std::strlen(g_MilesLog_165600B60);
        FormatMilesLog_1402F33E0(write, g_MilesLog_165600B60 + sizeof(g_MilesLog_165600B60) - write, "%s\n", message);
    }
}
} // namespace src_u8

// --- Merged from am1_new_struct_def_large.cpp ---
namespace src_u9 {
// Source Engine codecs/miles: Miles_NewStructDef implementation.

namespace
{
using namespace ScriptNumeric;
struct SQStructDef;
struct State
{
    byte reserved[0x4288];
    SQStructDef* head;
    byte pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 count;
};
struct SQStructDef
{
    void* methods;
    u32 refs;
    void* weakRef;
    int context;
    void* reserved;
    SQStructDef* next;
    SQStructDef* previous;
    State* state;
    Value name;
    Array fields;
    Value members;
    Array types;
    int reserved2;
    int size;
    bool sealed;
    bool valid;
};
static_assert(sizeof(SQStructDef) == 0xa0, "structure definition size");
struct Heap;
struct Methods
{
    void* unused;
    SQStructDef* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* StructDefMethods_1414D61E8[];
extern "C" RefCounted* NewTable_140B1D370(State*, int, int);
}

// @decomp va=0x141068cf0 symbol=Miles_NewStructDef_141068CF0 status=cleaned name=Miles_NewStructDef subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQStructDef* Miles_NewStructDef_141068CF0(State* state)
{
    Bytes_14D4F3900[state->context] += sizeof(SQStructDef);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    SQStructDef* def = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(SQStructDef));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQStructDef);
    def->refs = 0;
    def->weakRef = nullptr;
    def->context = context;
    def->methods = StructDefMethods_1414D61E8;
    def->name.tag = 0x1000001;
    def->name.object = nullptr;
    def->fields.context = context;
    def->fields.data = nullptr;
    def->fields.count = 0;
    def->members.tag = 0x1000001;
    def->members.object = nullptr;
    def->types.context = context;
    def->types.data = nullptr;
    def->types.count = 0;
    static_cast<volatile SQStructDef*>(def)->next = nullptr;
    def->previous = nullptr;
    def->state = state;
    def->next = state->head;
    if (state->head)
        state->head->previous = def;
    state->head = def;
    def->size = 0;
    def->sealed = false;
    def->valid = true;
    Value table;
    table.tag = 0xA000020;
    RefCounted* object = NewTable_140B1D370(state, 0, state->context);
    table.object = object;
    object->refs += 2;
    ReplaceSlot(def->members, table);
    if (--object->refs == 0)
        object->Release();
    return def;
}
} // namespace src_u9

// --- Merged from am1_push_variant_large.cpp ---
namespace src_u10 {
// Source Engine codecs/miles: Miles_PushVariant implementation.

namespace
{
using namespace ScriptNumeric;
struct Handle
{
    Value value;
    int refs;
};
#pragma pack(push, 4)
struct Variant
{
    union
    {
        float number;
        int integer;
        bool flag;
        char* string;
        Handle* handle;
        int vector[3];
    };
    u16 flags;
    short type;
};
#pragma pack(pop)
struct Vector { float x, y, z; };
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
extern "C" void PushVector_141061D30(VM*, const Vector*);
extern "C" void PushInteger_141061C70(VM*, int);
extern "C" void PushBoolean_141061CD0(VM*, bool);
extern "C" void PushObject_141065150(VM*, Value);
extern "C" Value NullValue_142348B20;
}

// @decomp va=0x141059a60 symbol=Miles_PushVariant_141059A60 status=cleaned name=Miles_PushVariant subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_PushVariant_141059A60(VM* vm, const Variant* input)
{
    switch (input->type)
    {
    case 1:
        PushFloat_141061DA0(vm, input->number);
        return;
    case 34:
        PushString_141061A50(vm, input->string ? input->string : "", -1);
        return;
    case 41:
        PushAsset_141061B50(vm, input->string ? input->string : "", -1);
        return;
    case 3:
    {
        Vector vector;
        memcpy(&vector, input->vector, sizeof(vector));
        PushVector_141061D30(vm, &vector);
        return;
    }
    case 5:
        PushInteger_141061C70(vm, input->integer);
        return;
    case 6:
        PushBoolean_141061CD0(vm, input->flag);
        return;
    case 35:
        if (input->handle)
        {
            PushObject_141065150(vm, input->handle->value);
            return;
        }
        break;
    case 8:
        _ReadWriteBarrier();
        break;
    }
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    if (NullValue_142348B20.type & 0x8000000)
        ++NullValue_142348B20.object->refs;
    ReplaceSlot(slot, NullValue_142348B20);
}
} // namespace src_u10

// --- Merged from am1_push_zero.cpp ---
namespace src_u11 {
// Source Engine codecs/miles: ScriptGetSoundTags implementation.

using namespace ScriptNumeric;

// @decomp va=0x141044740 symbol=Callback_141044740 status=cleaned name=ScriptGetSoundTags subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Callback_141044740(VM* vm)
{
    Value value;
    std::memset(&value.object, 0, sizeof(value.object));
    value.integer = 0;
    value.tag = 0x05000002;
    return Push(vm, value);
}
} // namespace src_u11

// --- Merged from am1_register_native_large.cpp ---
namespace src_u12 {
// Source Engine codecs/miles: Miles_RegisterNative implementation.

namespace
{
using namespace ScriptNumeric;
struct String : RefCounted
{
    byte pad[24];
    SharedState* state;
};
extern "C" String* Intern_140B34C60(void*, const char*, int);
struct Closure : RefCounted
{
    u8 pad[0x31];
    bool flag;
    u8 reserved[0x3e];
    Value name;
};
struct Context
{
    byte pad[0x4048];
    void* pool;
    byte gap[0x90];
    void* natives;
    byte unused[0x348];
    int context;
};
extern "C" Closure* CreateClosure_140B2EB20(SharedState*, void*);
extern "C" void RegisterNative_1410987F0(u64, void*);
extern "C" void Insert_140B37490(void*, Value*, Value*);
}

// @decomp va=0x141062ae0 symbol=Miles_RegisterNative_141062AE0 status=cleaned name=Miles_RegisterNative subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* function,
    int, bool flag, u64 id)
{
    Closure* closure = CreateClosure_140B2EB20(vm->shared, function);
    SharedState* state = vm->shared;
    String* object = Intern_140B34C60(reinterpret_cast<Context*>(state)->pool, name, -1);
    Value key;
    key.tag = 0x8000010;
    key.object = object;
    object->state = state;
    _addcarry_u32(0, object->refs, 2, &object->refs);
    ReplaceSlot(closure->name, key);
    if (--object->refs == 0)
        object->Release();
    closure->flag = flag;
    if (!id)
    {
        u64 hash = 0;
        while (*name)
        {
            hash += *name++;
            hash += hash << 10;
            hash ^= hash >> 6;
        }
        id = hash ^ reinterpret_cast<Context*>(vm->shared)->context;
    }
    RegisterNative_1410987F0(id, function);
    void* table = reinterpret_cast<Context*>(vm->shared)->natives;
    Value native;
    native.tag = 0x8000200;
    native.object = closure;
    ++closure->refs;
    Insert_140B37490(table, &closure->name, &native);
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    if (native.type & 0x8000000)
        ++native.object->refs;
    ReplaceSlot(slot, native);
    if ((native.type & 0x8000000) && --native.object->refs == 0)
        native.object->Release();
    return 0;
}
} // namespace src_u12

// --- Merged from am1_release_user_data_large.cpp ---
namespace src_u13 {
// Source Engine codecs/miles: SQUserData::vfunc_1 (Miles_ReleaseUserData) implementation.

namespace
{
struct State
{
    byte pad[0x4430];
    int context;
};
struct Heap;
struct Methods
{
    void* unused[5];
    void (*free)(Heap*, void*);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
using ReleaseHook = void (*)(void*, unsigned, int);
struct Object
{
    virtual void Destroy(unsigned flags) = 0;
    unsigned refs;
    void* weakRef;
    int context;
    byte pad[28];
    State* state;
    void* delegate;
};
struct UserData : Object
{
    unsigned size;
    ReleaseHook hook;
    void* typeTag;
};
struct Instance : Object
{
    void* cls;
    void* user;
    ReleaseHook hook;
    unsigned size;
};
static FORCEINLINE void Free(Object* self)
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, self);
}
}

// @decomp va=0x141060f90 symbol=Miles_ReleaseUserData_141060F90 status=cleaned name=SQUserData::vfunc_1 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ReleaseUserData_141060F90(UserData* self)
{
    if (self->hook)
        self->hook(self + 1, self->size, self->context);
    unsigned size = self->size;
    self->Destroy(0);
    size += 7 + sizeof(UserData);
    Bytes_14D4F3900[self->state->context] -= size;
    Total_14D4F38F8 -= size;
    Free(self);
}
} // namespace src_u13

// --- Merged from am1_remove_signal_chain_large.cpp ---
namespace src_u14 {
// Source Engine codecs/miles: Miles_RemoveSignalChain implementation.

namespace
{
using namespace ScriptNumeric;
struct Signal
{
    Value object;
    Value name;
    void* waiting;
    Signal* following;
    Signal* previous;
    Signal* next;
};
struct Work
{
    Value object;
    Value name;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Value Empty_14131FFC0;
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* Init_140462930();
extern "C" void Notify_141049470(VM*, const Value*, const Value*);
extern "C" void ReleaseShared_140B34440(void*, Value*);
}

// @decomp va=0x14104a3f0 symbol=Miles_RemoveSignalChain_14104A3F0 status=cleaned name=Miles_RemoveSignalChain subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RemoveSignalChain_14104A3F0(VM* vm, void*, Signal* signal, const Value* callback)
{
    while (signal)
    {
        Work work;
        const __m128 object = _mm_loadu_ps(&signal->object.tagLane);
        Signal* previous = signal->previous;
        Signal* following = signal->following;
        Signal* next = signal->next;
        const __m128 empty = _mm_loadu_ps(&Empty_14131FFC0.tagLane);
        _ReadWriteBarrier();
        Total_14D4F38F8 -= sizeof(Signal);
        signal->following = nullptr;
        _mm_storeu_ps(&signal->object.tagLane, empty);
        signal->waiting = nullptr;
        _mm_storeu_ps(&work.object.tagLane, object);
        _ReadWriteBarrier();
        const __m128 name = _mm_loadu_ps(&signal->name.tagLane);
        _mm_storeu_ps(&signal->name.tagLane, empty);
        previous->next = next;
        Signal* nextLink = signal->next;
        Signal* previousLink = signal->previous;
        _mm_storeu_ps(&work.name.tagLane, name);
        nextLink->previous = previousLink;

        const int context = *reinterpret_cast<int*>(vm->shared->pad + 0x4430);
        Bytes_14D4F3900[context] -= sizeof(Signal);
        if (!Allocator_14D40B538)
            Allocator_14D40B538 = Init_140462930();
        Allocator_14D40B538->Free(signal);
        Notify_141049470(vm, callback, &work.object);
        if (work.object.type & 0x08000000)
            ReleaseShared_140B34440(vm->shared->pad + 0x4050, &work.object);
        if (work.name.type & 0x08000000)
            ReleaseShared_140B34440(vm->shared->pad + 0x4050, &work.name);
        signal = following;
    }
}
} // namespace src_u14

// --- Merged from am1_shutdown_bindings_large.cpp ---
namespace src_u15 {
// Source Engine codecs/miles: Miles_ShutdownBindings implementation.

namespace
{
using namespace ScriptNumeric;
struct BindingContext
{
    u8 reserved[0x4050];
    u8 references[0x250];
    struct Services
    {
        virtual void Reserved0() = 0;
        virtual void Reserved1() = 0;
        virtual void Reserved2() = 0;
        virtual void Shutdown() = 0;
    }* services;
    u8 padding[0x188];
    int context;
    int reserved4434;
    int initialized;
    u8 reserved443c[0x14];
};
static_assert(sizeof(BindingContext) == 0x4450, "binding context size");

struct VmBindings
{
    u8 reserved[8];
    VM* vm;
    u8 reserved10[8];
    Value pendingError;
    u8 reserved28[0x18];
    u8 localTable[0x98];
    Value nativeValues[37];
};
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };

extern "C" void PrepareShutdown_14104D9E0(VM*);
extern "C" void ReleaseShared_140B34440(void*, Value*);
extern "C" Value Empty_142348B20;
extern "C" int SQ_Collect_140B334A0(SharedState*);
extern "C" int Miles_SetRootTable_1410638A0(VM*);
extern "C" void CSquirrelVM_DestroyDebugger(VmBindings*);
extern "C" void DestroyContext_140B31E30(BindingContext*);
extern "C" void ClearTable_14105AEB0(void*);
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* GetHeap_140462930();
}

// @decomp va=0x141055290 symbol=Miles_ShutdownBindings_141055290 status=cleaned name=Miles_ShutdownBindings subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ShutdownBindings_141055290(VmBindings* bindings)
{
    if (bindings->vm)
    {
        PrepareShutdown_14104D9E0(bindings->vm);
        if (bindings->pendingError.type & 0x08000000)
            ReleaseShared_140B34440(bindings->vm->shared->pad + 0x4050, &bindings->pendingError);

        bindings->pendingError = Empty_142348B20;
        reinterpret_cast<BindingContext*>(bindings->vm->shared)->initialized = 0;
        Value* value = bindings->nativeValues;
        size_t count = sizeof(bindings->nativeValues) / sizeof(Value);
        do
        {
            if (value->type & 0x08000000)
                ReleaseShared_140B34440(bindings->vm->shared->pad + 0x4050, value);
            value->type = 0x1000001;
            value->object = nullptr;
            ++value;
        } while (--count);

        SQ_Collect_140B334A0(bindings->vm->shared);
        VM* vm = bindings->vm;
        const u32 index = vm->top++;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
        if (Empty_142348B20.type & 0x08000000)
            ++Empty_142348B20.object->refs;
        ReplaceSlot(*reinterpret_cast<Value*>(address), Empty_142348B20);
        Miles_SetRootTable_1410638A0(bindings->vm);
        CSquirrelVM_DestroyDebugger(bindings);
        auto* context = reinterpret_cast<BindingContext*>(bindings->vm->shared);
        context->services->Shutdown();
        DestroyContext_140B31E30(context);
        const ptrdiff_t id = context->context;
        u64& bytes = Bytes_14D4F3900[id];
        Total_14D4F38F8 -= sizeof(BindingContext);
        bytes -= sizeof(BindingContext);
        if (!Heap_14D40B538)
            Heap_14D40B538 = GetHeap_140462930();
        Heap_14D40B538->methods->free(Heap_14D40B538, context);
        bindings->vm = nullptr;
    }
    ClearTable_14105AEB0(&bindings->localTable);
}
} // namespace src_u15

// --- Merged from am1_stack_value_size.cpp ---
namespace src_u16 {
// Source Engine codecs/miles: Miles_GetStackValueSize implementation.

namespace
{
using namespace ScriptNumeric;
extern "C" int GetSize_1410615D0(VM*, u32);
}

// @decomp va=0x141063a80 symbol=Miles_GetStackValueSize_141063A80 status=cleaned name=Miles_GetStackValueSize subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_GetStackValueSize_141063A80(VM* vm, int index)
{
    const Value* value;
    if (index >= 0)
        value = reinterpret_cast<const Value*>(reinterpret_cast<uintptr_t>(vm->args) - sizeof(Value) + size_t(index) * sizeof(Value));
    else
        value = vm->stack + (vm->top + index);
    const u32 type = value->type;
    switch (static_cast<int>(type))
    {
    case 0x08000010:
    case 0x08000400:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x30);
    case 0x08000040:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x50);
    case 0x0a000020:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x54);
    case 0x0a000080:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x48);
    default:
        return GetSize_1410615D0(vm, type);
    }
}
} // namespace src_u16

// --- Merged from am1_type_operand.cpp ---
namespace src_u17 {
// Source Engine codecs/miles: Miles_IsTypeOperand implementation.

namespace
{
struct Compiler;
struct Node
{
    int kind;
    u8 reserved[0x24];
    int operation;
    u8 padding[0x0c];
    const Node* right;
};
}

// @decomp va=0x14106c6d0 symbol=Miles_IsTypeOperand_14106C6D0 status=cleaned name=Miles_IsTypeOperand subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_IsTypeOperand_14106C6D0(Compiler*, const Node* node)
{
    for (;;)
    {
        switch (node->kind)
        {
        case 3:
        case 4:
            switch (node->operation)
            {
            case 0x37:
                node = node->right;
                continue;
            case 0x38:
                return true;
            default:
                return false;
            }
        case 5:
        case 6:
        case 8:
            return true;
        default:
            return false;
        }
    }
}
} // namespace src_u17
