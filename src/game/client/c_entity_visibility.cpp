#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"
#include "tier0/index_bits.h"

namespace
{
struct VisibilitySystem
{
    struct Methods
    {
        void* reserved[0x90 / 8];
        bool (*ForceDraw)(VisibilitySystem*, int);
    }* methods;
};

struct Configuration
{
    byte pad00[0x6c];
    int checkOwners;
};

struct Entity
{
    void** methods;
    byte pad08[0x30];
    int index;
    byte pad3C[0x3ec - 0x3c];
    u32 flags;
    byte pad3F0[0x741 - 0x3f0];
    bool checkState;
    byte pad742[2];
    int visibilityState;
    byte pad748[0x7fc - 0x748];
    bool hidden;
    byte pad7FD[0x80c - 0x7fd];
    u32 owner;
    u32 parent;
};

extern "C" bool g_VisibilitySystemActive_14171DC2C;
extern "C" VisibilitySystem* g_VisibilitySystem_14D412780;
extern "C" Configuration* g_CheckOwners_1422B6288;
extern "C" bool HasVisibilityOverride_1407D1F50(Entity*);

template<class Result>
static FORCEINLINE Result Query(Entity* entity, size_t offset)
{
    using Method = Result (*)(Entity*);
    return reinterpret_cast<Method>(entity->methods[offset / sizeof(void*)])(entity);
}

static FORCEINLINE Entity* LookupOwner(u32 handle, const ClientHandles::Entry* entries)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = entries[u16(handle)];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}
}

// @decomp va=0x14061d0e0 symbol=IsEntityVisible_14061D0E0 status=cleaned name=IsEntityVisible subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsEntityVisible_14061D0E0(Entity* self)
{
    if (self->hidden)
        return false;
    const int index = self->index;
    if (index <= -1 || !g_VisibilitySystemActive_14171DC2C)
        return false;
    VisibilitySystem* system = g_VisibilitySystem_14D412780;
    if (system->methods->ForceDraw(system, index))
        return true;
    if (!self->index || Query<bool>(self, 0x378))
        return false;
    const unsigned drawFlags = IndexOps::ThroughCarry<unsigned>(self->flags >> 3);
    if (drawFlags & 1u)
        return false;
    if (self->checkState && self->visibilityState != 0)
        return true;
    if (Query<bool>(self, 0x4b8) && HasVisibilityOverride_1407D1F50(Query<Entity*>(self, 0x550)))
        return true;
    if (Query<void*>(self, 0x5d8))
        return true;
    const auto* config = g_CheckOwners_1422B6288;
    if (config->checkOwners)
    {
        const unsigned value = self->owner;
        const auto* entries = ClientHandles::g_ClientEntList_141F33F58;
        Entity* anchor = LookupOwner(value, entries);
        for (Entity* owner = anchor; owner; owner = PointerOps::ThroughCarry(LookupOwner(owner->parent, entries)))
        {
            if (Query<bool>(owner, 0x690))
                return true;
            if (owner->parent == ~0u)
                break;
        }
    }
    return false;
}
