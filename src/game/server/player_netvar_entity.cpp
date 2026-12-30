#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
};

struct NetVar
{
    byte pad[0x0c];
    int type;
    int offset;
    byte reserved[0x0c];
};

extern "C" NetVar g_NetVars_169509820[];
extern "C" void DevWarning_1408DDB70(const char*, ...);
extern "C" int FindSlot_140BFA410(const char*, bool*);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}
}

// @decomp va=0x140bfa8e0 symbol=Player_GetNetVarEntity status=cleaned name=Player::GetNetVarEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* Player_GetNetVarEntity(u8* self, const char* name)
{
    bool alternate;
    int index;
    {
        bool useAlt;
        index = FindSlot_140BFA410(name, &useAlt);
        if (index < 0)
            return nullptr;
        alternate = useAlt;
    }
    Entity* found = nullptr;
    u32 handle = alternate ? *reinterpret_cast<u32*>(self + 0x7a84) : *reinterpret_cast<u32*>(self + 0x7a80);
    Entity* entityInput = Resolve(handle);
    u64 entityBits;
    _addcarry_u64(0, reinterpret_cast<u64>(entityInput), 0, &entityBits);
    Entity* entity = reinterpret_cast<Entity*>(entityBits);
    if (entity)
    {
        if (g_NetVars_169509820[index].type != 7)
            DevWarning_1408DDB70("Network var \"%s\" is not an entity", name);
        else
        {
            using Get = u32* (*)(Entity*, u32*, int);
            u32 value;
            u32* result = reinterpret_cast<Get>(entity->methods[0x8e8 / 8])(entity, &value, g_NetVars_169509820[index].offset);
            found = Resolve(*result);
        }
    }
    else if (g_NetVars_169509820[index].type != 7)
        DevWarning_1408DDB70("Network var \"%s\" is not an entity", name);
    return found;
}
