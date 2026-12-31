#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Setting
{
    u16 type;
    u16 pad;
    u32 offset : 24;
    u32 flags : 8;
};
extern "C" const Setting* FindSetting_140FB3E00(void*, const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char* g_TypeNames_14131FDF0[];
}

// @decomp va=0x1408eb610 symbol=GetPlayerSettingBool_1408EB610 status=cleaned name=GetPlayerSettingBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetPlayerSettingBool_1408EB610(const u8* data, void* table, const char* name)
{
    const Setting* setting = FindSetting_140FB3E00(table, name);
    if (setting)
    {
        u64 dataAddress;
        _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &dataAddress);
        data = reinterpret_cast<const u8*>(dataAddress);
        u64 offset = setting->offset;
        if (setting->type != 0)
        {
            ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[0]);
            return false;
        }
        return *reinterpret_cast<const bool*>(data + offset);
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return false;
}

// @decomp va=0x1408eb6a0 symbol=GetPlayerSettingInt_1408EB6A0 status=cleaned name=GetPlayerSettingInt subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetPlayerSettingInt_1408EB6A0(const u8* data, void* table, const char* name)
{
    const Setting* setting = FindSetting_140FB3E00(table, name);
    if (setting)
    {
        u64 dataAddress;
        _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &dataAddress);
        data = reinterpret_cast<const u8*>(dataAddress);
        u64 offset = setting->offset;
        if (setting->type != 1)
        {
            ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[1]);
            return 0;
        }
        return *reinterpret_cast<const s32*>(data + offset);
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return 0;
}

// @decomp va=0x1408eb870 symbol=GetPlayerSettingString_1408EB870 status=cleaned name=GetPlayerSettingString subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlayerSettingString_1408EB870(const u8* data, void* table, const char* name)
{
    const Setting* setting = FindSetting_140FB3E00(table, name);
    if (setting)
    {
        u64 dataAddress;
        _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &dataAddress);
        data = reinterpret_cast<const u8*>(dataAddress);
        u64 offset = setting->offset;
        if (setting->type != 5)
        {
            ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[5]);
            return nullptr;
        }
        return *reinterpret_cast<const char* const*>(data + offset);
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return nullptr;
}

// @decomp va=0x1408eb900 symbol=GetPlayerSettingAsset_1408EB900 status=cleaned name=GetPlayerSettingAsset subsys=client_entities
extern "C" DECOMP_NOINLINE const char* GetPlayerSettingAsset_1408EB900(const u8* data, void* table, const char* name)
{
    const char* cached = PointerOps::ThroughCarry(name);
    const Setting* setting = FindSetting_140FB3E00(table, cached);
    if (setting)
    {
        const u16 type = PointerOps::ThroughCarry(setting)->type;
        u64 offset;
        _addcarry_u64(0, setting->offset, 0, &offset);
        if (u16(type - 6) <= 1)
        {
            u64 address;
            _addcarry_u64(0, offset, reinterpret_cast<u64>(PointerOps::ThroughCarry(data)), &address);
            return *reinterpret_cast<const char* const*>(address);
        }
        ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[7]);
        return nullptr;
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return nullptr;
}
