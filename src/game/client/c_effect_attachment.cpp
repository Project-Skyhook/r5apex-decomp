#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "game/client/entity_handle_lookup.h"

namespace ag_u6 { namespace ClientEntityAccessors { struct LazyModelSub; } }
extern "C" s32 LazyModelEnt_Lookup_1405F8440(ag_u6::ClientEntityAccessors::LazyModelSub*, const char*);

namespace PlayerFX
{
struct Renderable
{
    struct Methods
    {
        void* reserved[26];
        int (*LookupAttachment)(Renderable*, const char*);
    }* methods;
};

struct Entity
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x3E8 - 0x18];
    int active;
};
struct Effect
{
    byte pad[32];
    void* particle;
};
struct Player
{
    byte pad[0x830];
    Effect* effects;
    byte pad2[16];
    int count;
    byte pad3[0x2848 - 0x84c];
    unsigned models[2];
    byte pad4[0x3138 - 0x2850];
    unsigned secondary;
    unsigned primary;
};

static_assert(offsetof(Player, primary) == 0x313c, "Attachment owner offset");
static_assert(offsetof(Entity, active) == 0x3e8, "Attachment state offset");

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (IndexOps::ThroughSimd<u32>(handle) == ~0u)
        return nullptr;
    const auto& slot = PointerOps::ThroughSimd(ClientHandles::g_ClientEntList_141F33F58)[IndexOps::ThroughSimd(static_cast<u16>(handle))];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

static FORCEINLINE bool Contains(Player* player, void* particle)
{
    if (particle)
        for (int i = 0; i < player->count; ++i)
            if (particle == player->effects[i].particle)
                return true;
    return false;
}

static FORCEINLINE int Attach(Entity* entity, const char* name)
{
    return entity->render.methods->LookupAttachment(&entity->render, name);
}

// @decomp va=0x140683790 symbol=FindEffectAttachment_140683790 status=cleaned name=FindEffectAttachment subsys=client_entities
extern "C" DECOMP_NOINLINE int FindEffectAttachment_140683790(Player* player, void* particle, const char* name, unsigned index)
{
    if (!*name || !Contains(player, particle))
        return -1;
    if (player->primary != ~0u && Resolve(player->primary) && Resolve(player->primary)->active)
        return Attach(Resolve(player->primary), name);
    if (player->secondary != ~0u && Resolve(player->secondary) && Resolve(player->secondary)->active)
        return Attach(Resolve(player->secondary), name);
    if (player->models[index] != ~0u && Resolve(player->models[index]))
        return LazyModelEnt_Lookup_1405F8440(
            reinterpret_cast<ag_u6::ClientEntityAccessors::LazyModelSub*>(&Resolve(player->models[index])->render), name);
    return -1;
}
}
