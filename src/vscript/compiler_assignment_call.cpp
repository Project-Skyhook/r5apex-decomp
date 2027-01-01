// Emit the setter call for an indexed or named script assignment.
#include <new>
#include "tier0/wide_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Ref
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Ref*);
    }* methods;
    unsigned refs;
};

struct Value
{
    u32 type, pad;
    Ref* object;
    FORCEINLINE void Drop()
    {
        if ((type & 0x8000000) && --object->refs == 0)
            object->methods->Release(object);
    }
};
struct Instruction
{
    int op, first, result;
    short second, flags;
};
struct State
{
    byte pad[0x4340];
    int* slots;
    unsigned count;
};
struct Compiler
{
    int state, token;
    State* arena;
};
extern "C" const char* g_TernaryNames_141320198[3];
extern "C" const bool g_TernaryDynamic_1413201B0[3];
extern "C" Value* Intern_141086AA0(State*, Value*, const char*, int);
extern "C" bool Miles_FindSymbol_141078D80(Compiler*, const Value*, Value*);
extern "C" int Push_141085560(State*, int);
extern "C" int Pop_1410856E0(State*);
extern "C" void Emit_141086630(State*, Instruction*);
extern "C" int Constant_1410850B0(State*, Value*);
extern "C" int Literal_141084FE0(State*, Value*);
extern "C" __declspec(noreturn) void Error_141068FB0(Compiler*, const char*, ...);

static FORCEINLINE void Move(Compiler* self, Instruction& ins, int index)
{
    ins.result = Push_141085560(self->arena, -2);
    ins.first = index;
    ins.second = ins.flags = 0;
    Emit_141086630(self->arena, &ins);
}
}

// @decomp va=0x141073f30 symbol=EmitTernaryCall_141073F30 status=cleaned name=EmitTernaryCall subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void EmitTernaryCall_141073F30(Compiler* self, int op, int output)
{
    const s64 idx = WideOps::ThroughSimd(static_cast<s64>(op));
    const bool dynamic = g_TernaryDynamic_1413201B0[WideOps::ThroughSimd(idx)];
    auto name = &g_TernaryNames_141320198[idx];
    // The key is only needed until symbol lookup or literal insertion completes.
    struct
    {
        Value value;
        union { Value key; Instruction instruction; };
    } frame;
    Value& key = *new (&frame.key) Value;
    Value& value = frame.value;
    Intern_141086AA0(self->arena, &key, *name, -1);
    if (!dynamic)
    {
        Value& target = value;
        target.type = 0x1000001;
        target.pad = 0;
        target.object = nullptr;
        if (!Miles_FindSymbol_141078D80(self, &key, &target))
            Error_141068FB0(self, "Could not find function %s", *name);
        Instruction& instruction = *new (&frame.instruction) Instruction;
        Push_141085560(self->arena, -2);
        instruction.op = 11;
        int first = self->arena->slots[self->arena->count - 4];
        int second = self->arena->slots[self->arena->count - 3];
        int third = self->arena->slots[self->arena->count - 2];
        Move(self, instruction, first);
        instruction.op = 11;
        Move(self, instruction, second);
        instruction.op = 11;
        Move(self, instruction, third);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        int base = Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        int function = Constant_1410850B0(self->arena, &target);
        if (output < 0)
            output = Push_141085560(self->arena, -1);
        Instruction& call = instruction;
        call.op = 0x66;
        call.result = output;
        call.first = function;
        call.second = short(base);
        call.flags = 4;
        Emit_141086630(self->arena, &call);
        target.Drop();
    }
    else
    {
        value = key;
        if (value.type & 0x8000000)
            ++key.object->refs;
        int literal = Literal_141084FE0(self->arena, &value);
        Instruction& instruction = *new (&frame.instruction) Instruction;
        Instruction& load = instruction;
        load.op = 1;
        load.result = Push_141085560(self->arena, -1);
        load.first = literal;
        load.second = load.flags = 0;
        Emit_141086630(self->arena, &load);
        value.Drop();
        int method = Pop_1410856E0(self->arena);
        int instance = self->arena->slots[self->arena->count - 3];
        int dest = Push_141085560(self->arena, -1);
        Instruction& prepare = instruction;
        prepare.op = 8;
        prepare.result = dest;
        prepare.first = method;
        prepare.second = short(instance);
        prepare.flags = short(Push_141085560(self->arena, -2));
        Emit_141086630(self->arena, &prepare);
        instruction.op = 11;
        int arg = self->arena->slots[self->arena->count - 4];
        int other = self->arena->slots[self->arena->count - 3];
        Move(self, instruction, arg);
        instruction.op = 11;
        Move(self, instruction, other);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        int base = Pop_1410856E0(self->arena);
        int function = Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        Pop_1410856E0(self->arena);
        if (output < 0)
            output = Push_141085560(self->arena, -1);
        Instruction& call = instruction;
        call.op = 7;
        call.result = output;
        call.first = function;
        call.second = short(base);
        call.flags = 3;
        Emit_141086630(self->arena, &call);
    }
}
