// @decomp-flags /d2SSAOptimizer-
// Client entity player string getter.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace AgW6kPlayerStr
{
using Entity = u8;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };

extern "C"
{
    extern Entry g_entries_141f33f58[];
    extern Handle g_handle_141732b04;
    extern void* g_pMgr_14d414740;
    extern const char g_empty_141324120[];

    void SQ_PushString_141061a50(VM*, const char*, int);
    const char* GetPlayerString_14068db80(VM*, int);
}

static FORCEINLINE Entity* CurrentPlayer()
{
    u32 raw = g_handle_141732b04.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141f33f58[u16(raw)];
        if (slot.serial == static_cast<volatile u16&>(g_handle_141732b04.serial))
            return slot.entity;
    }
    return nullptr;
}
} // namespace AgW6kPlayerStr

using namespace AgW6kPlayerStr;

// @decomp va=0x1407aa680 symbol=sub_1407aa680 status=cleaned name=sub_1407aa680 subsys=client_entities
extern "C" DECOMP_NOINLINE int sub_1407aa680(VM* vm)
{
    Entity* player = CurrentPlayer();
    const char* name = (player && g_pMgr_14d414740)
        ? GetPlayerString_14068db80(vm, *reinterpret_cast<int*>(player + 0x38))
        : g_empty_141324120;
    SQ_PushString_141061a50(vm, name, -1);
    return Finish(vm, 1);
}
