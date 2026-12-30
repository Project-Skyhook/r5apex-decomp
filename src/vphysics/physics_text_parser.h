#pragma once
#include "tier0/platform.h"

namespace PhysicsTextParser
{
struct State
{
    void** methods;
    const char* current;
    char block[1024];
};

static_assert(offsetof(State, methods) == 0x00 && offsetof(State, current) == 0x08 &&
              offsetof(State, block) == 0x10 && sizeof(State) == 0x410, "Text parser layout");
}

extern "C" void NextBlock_140593410(PhysicsTextParser::State*);
