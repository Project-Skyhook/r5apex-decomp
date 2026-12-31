// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"

#include "game/server/entity_listener_list.h"

namespace EntityListenerList
{
// @decomp va=0x140d36de0 symbol=AddEntityListener_140D36DE0 status=cleaned name=AddEntityListener subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddEntityListener_140D36DE0(void*, Listener* listener)
{
    RegisterListener(listener);
}
}

// --- Merged from zqsw_settings_string.cpp ---
namespace src_m1 {
// Read a string from a server settings block.

namespace StringSettings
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
        u16 type = field->type;
        u32 offset = field->offset & 0xffffff;
        if (type >= 6 && type <= 7)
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
using namespace StringSettings;

// @decomp va=0x140c81710 symbol=SQ_GetSettingString_140C81710 status=cleaned name=SQ_GetSettingString subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetSettingString_140C81710(VM* vm)
{
    PushString_141061B50(vm, Read<const char*, 7>(vm, ""), -1);
    return Finish(vm, 1);
}
} // namespace src_m1
