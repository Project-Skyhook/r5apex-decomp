#pragma once

#include "tier1/utl_buffer_purge.h"

namespace InputContexts
{
using namespace BufferCleanup;
struct Object { void** methods; };
struct Context
{
    Object* root;
    byte buttons[0x152];
    bool typed[0x136];
    byte pad[0x2a0];
    Object* modal;
    byte capture[8];
    int x, y;
    byte cursor[17];
    bool enabled, restrictToSubtree, subtreeExclusive;
    Object* subtree;
    void* listener;
    Buffer unhandled;
    int count;
    s64 state[6];
    byte rest[16];
    bool pending;
};
struct Entry { Context context; int prev, next; };
struct List
{
    Entry* entries;
    s64 capacity, growth;
    int head, tail, freeHead, count;
};
struct Input
{
    byte panel[0x368];
    Context local;
    int current;
    List contexts;
    FORCEINLINE Context* Get(int index)
    {
        return index == -1 ? &local : &contexts.entries[index].context;
    }
};
static_assert(sizeof(Context) == 0x5d8, "context layout");
extern void Unlink_14052E370(List*, int);
extern Object pool_141F105C0;
extern Object vgui_1641E5740;
extern Object* surface_14D40B320;
extern void* NewState_140472FB0(void*, const char*, const char*, bool);
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}

static FORCEINLINE void PostModalState(Input* self, bool state)
{
    auto context = self->Get(self->current);
    if (context->subtree)
    {
        auto mem = Call<1, void*>(&pool_141F105C0, 0x50);
        auto message = mem ? NewState_140472FB0(mem, "ModalSubTree", "state", state) : nullptr;
        Call<23, void>(&vgui_1641E5740, context->subtree, message, nullptr, 0.0f);
    }
}
}
