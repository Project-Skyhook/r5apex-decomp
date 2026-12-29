// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptGetPlayerString.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

namespace ClientHandleQuery
{
using Entity = u8;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };
extern Entry g_entries_141F33F58[];
extern Handle g_handle_141732B04;
extern const char g_empty_141324120[];
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

extern "C" const char* GetPlayerString_14066D5A0(Entity*);

static FORCEINLINE Entity* CurrentPlayer()
{
    u32 raw = g_handle_141732B04.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(raw)];
        if (slot.serial == static_cast<volatile u16&>(g_handle_141732B04.serial))
            return slot.entity;
    }
    return nullptr;
}

}

using namespace ClientHandleQuery;


// @decomp va=0x1407aa5f0 symbol=ScriptGetPlayerString_1407AA5F0 status=cleaned name=ScriptGetPlayerString subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptGetPlayerString_1407AA5F0(VM* vm)
{
    Entity* player = CurrentPlayer();
    const char* name = player ? GetPlayerString_14066D5A0(player) : g_empty_141324120;
    SQ_PushString_141061A50(vm, name, -1);
    return Finish(vm, 1);
}
