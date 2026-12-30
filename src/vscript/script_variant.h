#pragma once
#include "tier0/platform.h"

// Native callback values carry their type after the payload and count.
namespace ScriptCallback
{
struct Variant
{
    union
    {
        void* object;
        const char* text;
        float number;
        int integer;
        bool value;
    };
    u32 count;
    u16 flags;
    s16 kind;
};
static_assert(sizeof(Variant) == 16, "Native callback value size");
static_assert(offsetof(Variant, kind) == 14, "Native callback type offset");

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void ScriptCall_141055BF0(void*, void*, Variant*, int, Variant*, void*);
}
