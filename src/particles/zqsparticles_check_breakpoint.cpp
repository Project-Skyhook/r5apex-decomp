#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct String
{
    union
    {
        char local[16];
        const char* allocated;
    };
    size_t size, capacity;

    FORCEINLINE const char* Data() const { return capacity < 16 ? local : allocated; }
};
struct Breakpoint
{
    byte pad[0x40];
    String condition;
};
struct Tree
{
    Breakpoint* head;
    size_t count;
};
struct Server
{
    byte pad[0xa58];
    Tree points;
};
struct Reference
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Reference*);
    }* methods;
    unsigned count;
};
struct Value
{
    int type;
    unsigned reserved;
    Reference* ref;
};
struct VM
{
    byte pad[0x58];
    Value* root;
    byte pad60[0x28];
    Value* stack;
};

extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" Breakpoint** Find_140B29930(Tree*, Breakpoint**, const String*);
extern "C" Value* AssignValue_140B1D2D0(Value*, const Value*);
extern "C" bool EvaluateBreakpointCondition_140B259D0(Server*, VM*, const char*);
extern "C" void Report_140B28A60(Server*, VM*, int, const char*, const char*, const char*);
extern "C" void BreakLoop_140B279C0(Server*);
extern "C" const char g_Breakpoint_1414D5D50[];

static FORCEINLINE void Release(Reference* ref)
{
    if (--ref->count == 0)
        ref->methods->Release(ref);
}

}

// @decomp va=0x140b26820 symbol=CheckBreakpoint_140B26820 status=matched name=CheckBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void CheckBreakpoint_140B26820(Server* self, VM* vm, int line, const char* function, const char* file, unsigned frame)
{
    if (!self->points.count)
        return;
    String text;
    String emptyCondition;
    text.capacity = 15;
    emptyCondition.capacity = 15;
    text.size = 1;
    text.local[0] = text.local[1] = 0;
    emptyCondition.size = 1;
    emptyCondition.local[0] = emptyCondition.local[1] = 0;
    Assign_1401E1300(&text, file, strlen(file));
    Breakpoint* found;
    Find_140B29930(&self->points, &found, &text);
    if (found != self->points.head)
    {
        bool trigger = true;
        auto* condition = &found->condition;
        size_t capacity = found->condition.capacity;
        const char* data = capacity < 16 ? condition->local : condition->allocated;
        if (*data)
        {
            Value* root = vm->root;
            Value saved = *root;
            Value old = saved;
            unsigned referenced;
            _addcarry_u32(0, old.type & 0x8000000, 0, &referenced);
            Reference* ref = old.ref;
            if (referenced)
            {
                ++ref->count;
                root = vm->root;
            }
            AssignValue_140B1D2D0(root, &vm->stack[frame]);
            trigger = EvaluateBreakpointCondition_140B259D0(self, vm, condition->Data());
            root = vm->root;
            if (referenced)
                ++ref->count;
            if (root->type & 0x8000000)
            {
                auto* prev = root->ref;
                *root = saved;
                Release(prev);
            }
            else
                *root = saved;
            if (!trigger)
            {
                if (referenced)
                    Release(ref);
                goto Cleanup;
            }
            if (referenced)
                Release(ref);
        }
        Report_140B28A60(self, vm, line, function, g_Breakpoint_1414D5D50, nullptr);
        BreakLoop_140B279C0(self);
    }
Cleanup:
    Release_1401E12A0(&emptyCondition);
    Release_1401E12A0(&text);
}

