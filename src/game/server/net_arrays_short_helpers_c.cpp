// Server CScriptNetData networked integer and u16 element setters.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkScript
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
}

template<class T>
static FORCEINLINE void NetworkStateChanged(const u8* entity, T& value)
{
    int index = *reinterpret_cast<const u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(NetworkScript::g_entityList->flags + (short)index + 32, 0x200);
        // The setter reloads its argument after publishing the dirty flag.
        value = static_cast<const volatile T&>(value);
    }
}

// @decomp va=0x140c158b0 symbol=ScriptNet_SetU16_C158B0 status=cleaned name=CScriptNetData_SNDC_GLOBAL::ScriptNet_SetU16 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetU16_C158B0(u8* entity, int index, u16 value)
{
    u16& slot = reinterpret_cast<u16*>(entity + 0xb20)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c16140 symbol=ScriptNet_SetU16_C16140 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::ScriptNet_SetU16 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetU16_C16140(u8* entity, int index, u16 value)
{
    u16& slot = reinterpret_cast<u16*>(entity + 0xb18)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c17960 symbol=ScriptNet_SetU16_C17960 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::ScriptNet_SetU16 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetU16_C17960(u8* entity, int index, u16 value)
{
    u16& slot = reinterpret_cast<u16*>(entity + 0xb12)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c15900 symbol=ScriptNet_SetInt_C15900 status=cleaned name=CScriptNetData_SNDC_GLOBAL::ScriptNet_SetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetInt_C15900(u8* entity, int index, int value)
{
    int& slot = reinterpret_cast<int*>(entity + 0xb60)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c16190 symbol=ScriptNet_SetInt_C16190 status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::ScriptNet_SetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetInt_C16190(u8* entity, int index, int value)
{
    int& slot = reinterpret_cast<int*>(entity + 0xb58)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c17120 symbol=ScriptNet_SetInt_C17120 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::ScriptNet_SetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetInt_C17120(u8* entity, int index, int value)
{
    int& slot = reinterpret_cast<int*>(entity + 0xb38)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}

// @decomp va=0x140c179b0 symbol=ScriptNet_SetInt_C179B0 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::ScriptNet_SetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptNet_SetInt_C179B0(u8* entity, int index, int value)
{
    int& slot = reinterpret_cast<int*>(entity + 0xb34)[index];
    if (slot != value)
    {
        NetworkStateChanged(entity, value);
        slot = value;
    }
}
