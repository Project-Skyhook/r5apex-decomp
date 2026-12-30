#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
};

struct Slot
{
    Entity* entity;
    u32 serial;
    byte reserved[0x24];
};

struct NetVar
{
    byte pad[0x0c];
    int type;
    int offset;
    byte reserved[0x0c];
};

extern "C" Slot g_EntityList_14241F1A8[];
extern "C" NetVar g_NetVars_169509820[];
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" int FindSlot_140BFA410(const char*, bool*);

static FORCEINLINE Entity* Resolve(u32 h)
{
    if (h == ~0u)
        return nullptr;
    Slot& slot = g_EntityList_14241F1A8[u16(h)];
    return slot.serial == h >> 16 ? slot.entity : nullptr;
}
}

// @decomp va=0x140dd9d00 size=198 symbol=SetPlayerTime_140DD9D00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerTime_140DD9D00(u8* self, const char* name, float value)
{
    bool alternate;
    int index;
    {
        bool useAlt;
        index = FindSlot_140BFA410(name, &useAlt);
        if (index < 0)
            return;
        alternate = useAlt;
    }
    u32 handle = alternate ? *reinterpret_cast<u32*>(self + 0x7a84) : *reinterpret_cast<u32*>(self + 0x7a80);
    Entity* entity = Resolve(handle);
    _ReadWriteBarrier();
    if (!entity)
        return;
    if (g_NetVars_169509820[index].type != 6)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a time", name);
        return;
    }
    using Set = void (*)(Entity*, int, float);
    reinterpret_cast<Set>(entity->methods[0x908 / 8])(entity, g_NetVars_169509820[index].offset, value);
}
