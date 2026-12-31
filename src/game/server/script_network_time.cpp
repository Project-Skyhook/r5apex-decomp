#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_lookup.h"
#include "vscript/script_diagnostics.h"
#include "network_variable.h"

using namespace ServerNetworkVars;

namespace
{
struct Entity
{
    void** methods;
};

extern "C" const char* GetFirstStringOrDefault_1407BEE60(const char*);

static FORCEINLINE Entity* Resolve(u32 h)
{
    if (h == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
    return slot.serial == IndexOps::ThroughCarry(h) >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}
}

// @decomp va=0x140b3ffe0 symbol=ScriptQuery_140B3FFE0 name=GetNetworkTime status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float ScriptQuery_140B3FFE0(void* receiver, const char* name)
{
    auto* self = static_cast<u8*>(receiver);
    name = PointerOps::ThroughCarry(name);
    const char* key = GetFirstStringOrDefault_1407BEE60(reinterpret_cast<const char*>(self));
    const int index = FindNetworkVariable_140C18A70(name, reinterpret_cast<u64>(key), 3, -1, nullptr);
    if (index < 0)
        return 0.0f;

    float result = 0.0f;
    Entity* entity = Resolve(*reinterpret_cast<u32*>(self + 0xb10));
    if (g_NetworkVariables_169509820[index].type != 6)
        DevWarning_8ddb70("Network var \"%s\" is not a time", name);
    else
    {
        using Get = float (*)(Entity*, int);
        result = reinterpret_cast<Get>(entity->methods[0x8e0 / 8])(entity, g_NetworkVariables_169509820[index].index);
    }
    return result;
}
