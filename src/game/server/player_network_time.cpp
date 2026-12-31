#include "tier0/pointer_bits.h"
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

struct Item
{
    byte reserved[0xb10];
    u32 handle;
};

extern "C" NetVar g_NetVars_169509820[];
extern "C" const char* ItemKey_1407BEE60(Item*);
extern "C" int FindItem_140C18A70(const char*, const char*, int, int, void*);
extern "C" void DevWarning_8ddb70(const char*, ...);

extern "C" int FindSlot_140BFA410(const char*, bool*);

template<bool ItemSlot>
static FORCEINLINE Entity* Resolve(u32 h)
{
    if (h == ~0u)
        return nullptr;
    const auto index = static_cast<u16>(h);
    const u32 serial = ItemSlot ? _mm_cvtsi128_si32(_mm_cvtsi32_si128(h >> 16)) : h >> 16;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[index];
    return slot.serial == serial ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

static FORCEINLINE Entity* ResolvePlayerVariable(u8* self, const char* name, int& index)
{
    bool alternate;
    {
        bool useAlt;
        index = FindSlot_140BFA410(name, &useAlt);
        if (index < 0)
            return nullptr;
        alternate = useAlt;
    }
    u32 handle = alternate ? *reinterpret_cast<u32*>(self + 0x7a84) : *reinterpret_cast<u32*>(self + 0x7a80);
    Entity* entity = Resolve<false>(handle);
    _ReadWriteBarrier();
    return entity;
}
}

// @decomp va=0x140dd9a70 size=200 symbol=CPlayer_SetPlayerNetBool status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetPlayerNetBool(u8* self, const char* name, bool value)
{
    int index;
    Entity* entity = ResolvePlayerVariable(self, name, index);
    if (!entity)
        return;
    if (g_NetVars_169509820[index].type != 0)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a bool", name);
        return;
    }
    using Set = void (*)(Entity*, int, bool);
    reinterpret_cast<Set>(entity->methods[0x8f0 / 8])(entity, g_NetVars_169509820[index].offset, value);
}

// @decomp va=0x140dd9d00 size=198 symbol=SetPlayerTime_140DD9D00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerTime_140DD9D00(u8* self, const char* name, float value)
{
    int index;
    Entity* entity = ResolvePlayerVariable(self, name, index);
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

// @decomp va=0x141036010 size=188 symbol=SetItemBool_141036010 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetItemBool_141036010(Item* self, const char* name, bool value)
{
    int index = FindItem_140C18A70(name, ItemKey_1407BEE60(self), 3, -1, nullptr);
    if (index < 0)
        return;
    Entity* entity = Resolve<true>(self->handle);
    _ReadWriteBarrier();
    if (g_NetVars_169509820[index].type != 0)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a bool", PointerOps::ThroughCarry(name));
        return;
    }
    using Set = void (*)(Entity*, int, bool);
    reinterpret_cast<Set>(entity->methods[0x8f0 / 8])(entity, g_NetVars_169509820[index].offset, value);
}

// @decomp va=0x1410362a0 size=186 symbol=SetItemTime_1410362A0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetItemTime_1410362A0(Item* self, const char* name, float value)
{
    int index = FindItem_140C18A70(name, ItemKey_1407BEE60(self), 3, -1, nullptr);
    if (index < 0)
        return;
    Entity* entity = Resolve<true>(self->handle);
    _ReadWriteBarrier();
    if (g_NetVars_169509820[index].type != 6)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a time", PointerOps::ThroughCarry(name));
        return;
    }
    using Set = void (*)(Entity*, int, float);
    reinterpret_cast<Set>(entity->methods[0x908 / 8])(entity, g_NetVars_169509820[index].offset, value);
}
