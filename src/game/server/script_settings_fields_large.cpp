// @decomp-flags /d2SSAOptimizer-
// Server script bindings reading typed fields and asset names from entity settings blocks.
#include "vscript/script_instance.h"

namespace EntitySettings
{
using namespace ScriptBinding;

struct Block
{
    void* reserved;
    u8* data;
    void* layout;
    void* overrides;
    bool resolved;
};

struct Field
{
    u16 type;
    u16 reserved;
    u32 offset;
};

extern "C" const char* g_types_14131FDF0[];
extern "C" Block* GetBlock_140C47410(VM*);
extern "C" Field* Find_140FB3E00(void*, const char*);
extern "C" void ReadOverride_140FB39C0(void*, u32, u32, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061A50(VM*, const char*, int);
extern "C" void PushString_141061B50(VM*, const char*, int);

template<typename T, u16 Type>
static FORCEINLINE T Read(VM* vm, T fallback)
{
    Block* block = GetBlock_140C47410(vm);
    if (!block)
        return fallback;
    const char* key = vm->args[2].stringObject + 0x40;
    Field* field = Find_140FB3E00(block->layout, key);
    if (field)
    {
        u32 offset = field->offset & 0xffffff;
        if (field->type == Type)
        {
            u64 address;
            _addcarry_u64(0, offset, reinterpret_cast<u64>(block->data), &address);
            T* source = reinterpret_cast<T*>(address);
            if (!block->resolved)
            {
                T value = *source;
                ReadOverride_140FB39C0(block->overrides, offset, sizeof(T), &value);
                return value;
            }
            return *source;
        }
        Error_1408DDB70("Setting \"%s\" is not of type %s", key, g_types_14131FDF0[Type]);
    }
    else
        Error_1408DDB70("Setting \"%s\" does not exist in this settings block", key);
    return fallback;
}
}
using namespace EntitySettings;

// @decomp va=0x140c81160 symbol=SQ_GetSettingBool_140C81160 status=cleaned name=SQ_GetSettingBool subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingBool_140C81160(VM* vm)
{
    SQ_PushBool_141061CD0(vm, Read<bool, 0>(vm, false));
    return Finish(vm, 1);
}

// @decomp va=0x140c81250 symbol=SQ_GetSettingInt_140C81250 status=cleaned name=SQ_GetSettingInt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingInt_140C81250(VM* vm)
{
    int value = Read<int, 1>(vm, 0);
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}

// @decomp va=0x140c81390 symbol=SQ_GetSettingFloat_140C81390 status=cleaned name=SQ_GetSettingFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingFloat_140C81390(VM* vm)
{
    float value = Read<float, 2>(vm, 0.0f);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x05000004;
    return Push(vm, result);
}

// @decomp va=0x140c81600 symbol=SQ_GetSettingAsset_140C81600 status=cleaned name=SQ_GetSettingAsset subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingAsset_140C81600(VM* vm)
{
    PushAsset_141061A50(vm, Read<const char*, 5>(vm, ""), -1);
    return Finish(vm, 1);
}

// @decomp va=0x140c81830 symbol=SQ_GetSettingAssetName_140C81830 status=cleaned name=SQ_GetSettingAssetName subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingAssetName_140C81830(VM* vm)
{
    PushString_141061B50(vm, Read<const char*, 5>(vm, ""), -1);
    return Finish(vm, 1);
}
