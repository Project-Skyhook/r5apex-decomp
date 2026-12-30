#pragma once

#include "tier0/platform.h"

namespace NetworkValues
{
struct Value
{
    const char* key;
    unsigned type;
    union
    {
        s64 number;
        double real;
        const Value* children;
        const char* text;
    };
    const Value* next;
};

static_assert(offsetof(Value, key) == 0x00 && offsetof(Value, type) == 0x08 &&
              offsetof(Value, number) == 0x10 && offsetof(Value, next) == 0x18 &&
              sizeof(Value) == 0x20, "Network value layout");
}

extern "C" bool GetInt64_14031E7F0(const NetworkValues::Value*, const char*, s64*);
