#include <intrin.h>
#include "tier0/platform.h"

extern "C" {
extern byte table_1414DA970, table_1415982D0, table_141590F38;
extern byte table_141596F08, table_141599368;
extern byte table_1415993E0, table_14159ADB8, table_141595950, table_1415930F8;
extern byte table_14151BD98, table_141524BD8, table_141523090;
extern float origin_167215060[3];
void Construct_140EB7120(byte*);
}

namespace
{
template<class T>
__forceinline T& Field(byte* p, int offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

__forceinline void InitVector(byte* p)
{
    Field<float>(p, 0) = origin_167215060[0];
    Field<float>(p, 4) = origin_167215060[1];
    Field<float>(p, 8) = origin_167215060[2];
}

__forceinline void InitList(byte* p)
{
    Field<int>(p, 8) = 0;
    Field<volatile int>(p, 0x18) = -1;
    Field<int>(p, 0x1c) = 0;
    Field<void* volatile>(p, 0) = &table_1414DA970;
}

__forceinline void InitBehavior(byte* p, void* methods, void* secondary, int id)
{
    Field<void*>(p, 8) = nullptr;
    Field<void*>(p, 0x18) = nullptr;
    Field<void*>(p, 0x20) = nullptr;
    Field<void*>(p, 0x28) = nullptr;
    Field<int>(p, 0x30) = 0;
    Field<void* volatile>(p, 0) = methods;
    Field<void* volatile>(p, 0x10) = secondary;
    Field<void*>(p, 0x40) = nullptr;
    p[0x48] = 0;
    Field<int>(p, 0x4c) = id;
}

DECOMP_NOINLINE static byte* InitFirst_140EDFC40(byte* p)
{
    InitBehavior(p, &table_1415982D0, &table_141590F38, 1);
    Field<int>(p, 0x5c) = -1;
    InitList(p + 0xc0);
    InitVector(p + 0x50);
    Field<int>(p, 0x5c) = -1;
    Field<float>(p, 0xa4) = 1024;
    Field<float>(p, 0xa8) = 1024;
    Field<float>(p, 0xac) = 0;
    Field<float>(p, 0xa0) = 400;
    Field<void*>(p, 0x98) = nullptr;
    return p;
}

__forceinline void InitRange(byte* p, float low, float high)
{
    Field<float>(p, 0) = -1;
    Field<float>(p, 4) = low;
    Field<float>(p, 8) = high;
}

DECOMP_NOINLINE static byte* InitSecond_140EE1C50(byte* p)
{
    InitBehavior(p, &table_141596F08, &table_141599368, 2);
    Field<int>(p, 0x50) = -1;
    InitVector(p + 0x84);
    Field<float>(p, 0x90) = 1;
    Field<float>(p, 0x94) = 0;
    p[0x98] = 0;
    InitVector(p + 0xb0);
    Field<float>(p, 0xbc) = 1;
    Field<float>(p, 0xc0) = 0;
    p[0xc4] = 0;
    Field<float>(p, 0xcc) = -1;
    p[0xd0] = 0;
    Field<float>(p, 0xd4) = 4;
    Field<float>(p, 0xd8) = 5;
    Field<float>(p, 0xdc) = -1;
    InitRange(p + 0xe4, 0.5f, 1.5f);
    Field<float>(p, 0xf0) = -1;
    Field<float>(p, 0xf4) = 1;
    Field<void*>(p, 0xf8) = nullptr;
    InitRange(p + 0x100, 2, 4);
    InitRange(p + 0x10c, 3, 12);
    Field<void*>(p, 0x118) = nullptr;
    Field<void*>(p, 0x120) = nullptr;
    Field<int>(p, 0x128) = 0;
    Field<float>(p, 0x12c) = 32;
    Field<float>(p, 0x130) = 100;
    Field<float>(p, 0x134) = 100;
    for (int i = 0; i < 10; ++i)
        Field<int>(p, 0x54 + i * 4) = 0;
    p[0x9c] = p[0x9d] = p[0x9e] = 0;
    Field<int>(p, 0xc8) = 0;
    Field<int>(p, 0xac) = -1;
    return p;
}
}

// @decomp va=0x140d2c680 symbol=ConstructHelicopter_140D2C680 status=cleaned name=ConstructHelicopter subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* ConstructHelicopter_140D2C680(byte* p)
{
    Construct_140EB7120(p);
    Field<__int64>(p, 0x6668) = -1;
    Field<__int64>(p, 0x6670) = -1;
    InitList(p + 0x6700);
    Field<void* volatile>(p, 0) = &table_14151BD98;
    Field<void*>(p, 0x5960) = &table_141524BD8;
    Field<void*>(p, 0x5968) = &table_141523090;
    Field<int>(p, 0x6788) = -1;
    InitFirst_140EDFC40(p + 0x6790);
    InitSecond_140EE1C50(p + 0x6878);
    InitBehavior(p + 0x69b0, &table_1415993E0, &table_14159ADB8, 3);
    InitBehavior(p + 0x6a00, &table_141595950, &table_1415930F8, 4);
    InitVector(p + 0x6a50);
    InitVector(p + 0x6a5c);
    Field<float>(p, 0x6740) = 1000;
    Field<float>(p, 0x6744) = 300;
    Field<float>(p, 0x6748) = 120;
    Field<float>(p, 0x674c) = 300;
    Field<int>(p, 0x675c) = 0;
    return p;
}
