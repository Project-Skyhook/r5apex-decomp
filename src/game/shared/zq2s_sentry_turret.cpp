// Initialize the sentry turret outputs, replicated state and collision type.
#include "tier0/platform.h"
#include <intrin.h>

namespace SentryTurret
{
struct NetworkState
{
    byte pad[0x78];
    short* flags;
};

extern "C" NetworkState* g_State_14D4EC368;
extern "C" void InitNPC_140EB7120(byte*);
extern "C" void SetCollisionType_140B72690(byte*, int);
extern "C" void* g_Vtable_1415B1D10[];
extern "C" void* g_Vtable_1415B1C90[];
extern "C" void* g_Vtable_1415B1CC0[];
extern "C" void* g_Vtable_1414DA970[];
extern "C" float g_Vector_167215060[3];

struct EntityOutput
{
    void* methods;
    volatile int flags;
    byte pad[12];
    volatile int handle;
    volatile int count;
    void* actions;
};

static FORCEINLINE void InitOutput(byte* entry)
{
    auto& output = *reinterpret_cast<EntityOutput*>(entry);
    output.flags = 0;
    output.handle = -1;
    output.count = 0;
    output.methods = g_Vtable_1414DA970;
}

static FORCEINLINE void SetNetInt(byte* self, int offset, int value)
{
    int& field = *reinterpret_cast<int*>(self + offset);
    if (field != value)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(g_State_14D4EC368->flags + 32 + index, 0x200);
        field = value;
    }
}

// @decomp va=0x14103a250 symbol=InitSentryTurret_14103A250 status=cleaned name=InitSentryTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* InitSentryTurret_14103A250(byte* self)
{
    InitNPC_140EB7120(self);
    *reinterpret_cast<void**>(self) = g_Vtable_1415B1D10;
    *reinterpret_cast<void**>(self + 0x5960) = g_Vtable_1415B1C90;
    *reinterpret_cast<void**>(self + 0x5968) = g_Vtable_1415B1CC0;
    *reinterpret_cast<volatile int*>(self + 0x6664) = -1;

    InitOutput(self + 0x66a8);
    InitOutput(self + 0x66d0);
    InitOutput(self + 0x66f8);
    *reinterpret_cast<int*>(self + 0x6668) = 0;
    self[0x666c] = 0;

    float* position = reinterpret_cast<float*>(self + 0x6678);
    position[0] = g_Vector_167215060[0];
    position[1] = g_Vector_167215060[1];
    position[2] = g_Vector_167215060[2];
    *reinterpret_cast<u64*>(self + 0x6684) = 0;
    *reinterpret_cast<u64*>(self + 0x668c) = 0;
    *reinterpret_cast<u64*>(self + 0x6694) = 0;

    SetNetInt(self, 0x6658, 0);
    SetNetInt(self, 0x665c, 0);
    *reinterpret_cast<float*>(self + 0x6720) = 180.f;
    SetNetInt(self, 0x6654, 1);
    SetCollisionType_140B72690(self + 0x328, 6);
    return self;
}
}
