#pragma once
#include "tier0/platform.h"

namespace NetworkState
{
template<size_t Size>
struct Block
{
    int first, second;
    byte rest[Size - 8];

    static FORCEINLINE void Copy(Block* destination, const Block* source)
    {
        if (source)
        {
            int a = destination->first;
            int b = destination->second;
            *destination = *source;
            destination->first = a;
            destination->second = b;
        }
    }
};
struct State
{
    float time;
    byte header[0x6c];
    Block<76>* a;
    Block<136>* b;
    Block<152>* c;
    Block<416>* d;
    Block<20>* e;
    Block<40>* f;
    Block<204>* g;
};
}
