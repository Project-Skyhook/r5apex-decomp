// Source Engine: Constructs a derived weapon entity with vtables and default ConVar params.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ConVarValue
{
    byte pad[0x68];
    float value;
};

extern "C" void WeaponBaseCtor_1409E3B30(byte*);
extern "C" void* g_WeaponTable_1414AAA60[];
extern "C" void* g_WeaponTable_1414AD088[];
extern "C" void* g_WeaponTable_1414ACDC0[];
extern "C" void* g_WeaponTable_1414ACF88[];
extern "C" void* g_WeaponTable_1414AAA48[];
extern "C" ConVarValue* g_WeaponParam_1423420F8;
extern "C" ConVarValue* g_WeaponParam_142341878;
}

// @decomp va=0x140a048d0 symbol=WeaponDerived_Ctor_140A048D0 status=cleaned name=WeaponDerived_Ctor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* WeaponDerived_Ctor_140A048D0(byte* self)
{
    WeaponBaseCtor_1409E3B30(self);
    auto tables = reinterpret_cast<void***>(self);
    tables[0] = g_WeaponTable_1414AAA60;
    tables[2] = g_WeaponTable_1414AD088;
    tables[3] = g_WeaponTable_1414ACDC0;
    tables[4] = g_WeaponTable_1414ACF88;
    tables[5] = g_WeaponTable_1414AAA48;

    *reinterpret_cast<volatile int*>(self + 0x2864) = -1;
    *reinterpret_cast<volatile int*>(self + 0x28F0) = -1;
    self[0x288C] = 0;
    self[0x288D] = 0;
    self[0x288E] = 0;
    self[0x24D5] = 0;
    self[0x2880] = 0;
    self[0x2504] = 0;
    *reinterpret_cast<float*>(self + 0x2570) = g_WeaponParam_1423420F8->value;
    float initial = g_WeaponParam_142341878->value;
    *reinterpret_cast<float*>(self + 0x2850) = initial;
    *reinterpret_cast<float*>(self + 0x2854) = initial;
    return self;
}
