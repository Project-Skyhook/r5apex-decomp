#pragma once

#include "tier0/platform.h"

namespace ScriptSave
{
struct Object
{
    u32 type, flags;
    void* value;
};

extern "C" void WriteObject_1410925B0(Object*, char*, char**, int);

struct Type
{
    byte data[16];
};
struct SharedState
{
    byte pad[0x4208];
    Type* types;
    byte reserved[8];
    char* base;
};
struct Parameter
{
    Type* type;
    u64 data;
};
struct Closure
{
    byte pad[0x40];
    Object name;
    byte reserved[8];
    Parameter* params;
    int count;
    int capacity;
    Object result;
    byte array[24];
    byte tail[16];
};
extern "C" SharedState* g_State_1660AB2E8;

static_assert(offsetof(SharedState, base) == 0x4218, "Save base offset");
static_assert(offsetof(Closure, params) == 0x58, "Parameter table offset");
static_assert(sizeof(Closure) == 0xa0, "Closure image size");
static_assert(sizeof(Parameter) == 0x10, "Parameter stride");
} // namespace ScriptSave

extern "C" void WriteClosure_14108FE90(ScriptSave::Closure*, char*, char**, int);
