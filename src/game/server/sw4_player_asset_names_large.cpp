// Server get player requested class name, script get player requested class name, and get player general class name.
#include "vscript/script_instance.h"

namespace PlayerAsset
{
using namespace ScriptBinding;
struct Asset { void* info; u8* data; const char* name; };
struct Slot { u64 key, reserved; Asset* asset; u64 pad; };
struct Registry { u8 pad[0x1000]; Slot entries[0x40000]; };
extern Registry g_Registry_16723FB30;
extern u32 offset_1423880E0;
extern const char* names_1694FE790[];
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void PushString_141061B50(VM*, const char*, int);

static FORCEINLINE Asset* Lookup(u64 key)
{
    u32 index = u32(key) & 0x3ffff;
    while (g_Registry_16723FB30.entries[index].key != key)
    {
        if (!g_Registry_16723FB30.entries[index].key)
            return nullptr;
        index = (index + 1) & 0x3ffff;
    }
    return g_Registry_16723FB30.entries[index].asset;
}
}
using namespace PlayerAsset;

// @decomp va=0x140e75670 symbol=GetPlayerRequestedClassName_140E75670 status=cleaned name=GetPlayerRequestedClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerRequestedClassName_140E75670(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u64 key = *reinterpret_cast<u64*>(static_cast<u8*>(receiver) + 0x5df8);
    const char* name;
    if (!key)
        name = "";
    else
        name = Lookup(key)->name;
    PushString_141061B50(vm, name, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140e757f0 symbol=ScriptGetPlayerRequestedClassName_140E757F0 status=cleaned name=ScriptGetPlayerRequestedClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGetPlayerRequestedClassName_140E757F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u64 key = *reinterpret_cast<u64*>(static_cast<u8*>(receiver) + 0x5df8);
    u8* data = Lookup(key)->data;
    int id = *reinterpret_cast<int*>(data + offset_1423880E0);
    const char* name = names_1694FE790[id];
    PushString_141061B50(vm, name ? name : "", -1);
    return Finish(vm, 1);
}

// @decomp va=0x140e755c0 symbol=GetPlayerGeneralClassName_140E755C0 status=cleaned name=GetPlayerGeneralClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerGeneralClassName_140E755C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u32 offset = *static_cast<const volatile u32*>(&offset_1423880E0);
    u8* data = *reinterpret_cast<u8**>(static_cast<u8*>(receiver) + 0x5f08);
    int id = *reinterpret_cast<int*>(data + offset);
    const char* name = names_1694FE790[id];
    SQ_PushString_141061A50(vm, name ? name : "", -1);
    return Finish(vm, 1);
}
