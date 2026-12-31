// @decomp-flags /favor:AMD64
#include "vscript/script_variant.h"
#include <cstring>

namespace
{
FORCEINLINE void SetArgumentType(ScriptCallback::Variant& argument, u16 type)
{
    const u32 tag = static_cast<u32>(type) << 16;
    std::memcpy(reinterpret_cast<byte*>(&argument) + offsetof(ScriptCallback::Variant, flags), &tag, sizeof(tag));
}

extern "C" void* g_WaypointCallback_1417224C8;
extern "C" void* GetScriptInstance_1407D9330(byte*);
extern "C" void NotifyEntityDestroyed_140621D70(byte*);
}

// @decomp va=0x14087ad00 symbol=DestroyClientWaypoint_14087AD00 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientWaypoint_14087AD00(byte* self)
{
    const u32 flags = *reinterpret_cast<const u32*>(self + 0xccc);
    if (static_cast<u8>(flags >> 4) & 1)
    {
        void* callback = g_WaypointCallback_1417224C8;
        if (callback)
        {
            void* instance = GetScriptInstance_1407D9330(self);
            void* vm = static_cast<void* volatile&>(ScriptCallback::g_ClientVM_14D4D9700);
            {
                ScriptCallback::Variant args[2];
                SetArgumentType(args[0], 0x23);
                args[1].object = nullptr;
                args[1].value = false;
                SetArgumentType(args[1], 6);
                args[0].object = instance;
                ScriptCallback::ScriptCall_141055BF0(vm, callback, args, 2, nullptr, nullptr);
            }
        }
    }
    NotifyEntityDestroyed_140621D70(self);
}
