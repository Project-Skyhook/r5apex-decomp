#pragma once

#include "decomp_types.h"

// Source Engine core platform definitions (x86-64 Windows)

typedef int qboolean;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned short ushort;
typedef unsigned char byte;
typedef float vec_t;
typedef s64 int64;
typedef u64 uint64;
typedef s32 int32;
typedef u32 uint32;
typedef s16 int16;
typedef u16 uint16;
typedef s8 int8;
typedef u8 uint8;
typedef intptr_t intp;
typedef uintptr_t uintp;

#ifndef NULL
#define NULL 0
#endif

#define FORCEINLINE DECOMP_FORCEINLINE
#define NOINLINE DECOMP_NOINLINE

template <typename T>
FORCEINLINE T Clamp(T val, T minVal, T maxVal)
{
    if (val < minVal)
        return minVal;
    if (val > maxVal)
        return maxVal;
    return val;
}

template <typename T>
FORCEINLINE T Min(T a, T b)
{
    return (a < b) ? a : b;
}

template <typename T>
FORCEINLINE T Max(T a, T b)
{
    return (a > b) ? a : b;
}
