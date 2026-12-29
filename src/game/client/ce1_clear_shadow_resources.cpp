#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClearShadowResources.
// ---------------------------------------------------------------------------

namespace
{
struct ShadowTexture
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(ShadowTexture*);
        void* reserved70;
        void (*ChangeReferences)(ShadowTexture*, int);
        void* reserved80[14];
        void (*DeleteIfUnused)(ShadowTexture*);
    }* methods;
};

struct ShadowEntry
{
    byte reserved[0xc];
    unsigned flags;
    byte reserved10[0x10];
    int firstIndex;
    int activeCount;
    int secondIndex;
    byte reserved2C[0x132 - 0x2c];
    uint16 next;
    byte reserved134[0x140 - 0x134];
};

struct ClientShadowManager
{
    void** methods;
    int handle;
    byte reserved0C[0xc];
    ShadowTexture* primary[16];
    uint16 slots[16];
    ShadowTexture* secondary[32];
    ShadowTexture* depth;
    ShadowTexture* color;
    ShadowTexture* extra;
    ShadowEntry* entries;
    byte reserved1D8[0x10];
    uint16 first;
    byte reserved1EA[0x16];
    byte dirtyBits[0x80];
};

extern "C" void* g_MaterialSystem_14D40B378;
extern "C" void* FillBytes_14119FFD0(void*, int, size_t);
extern "C" void ReleaseShadowHandle_140745210(int);

FORCEINLINE void ReleaseTexture(ShadowTexture*& material, void*& materialSystem, int change = -1)
{
    if (material && materialSystem)
    {
        material->methods->ChangeReferences(material, change);
        material->methods->DeleteIfUnused(material);
        materialSystem = g_MaterialSystem_14D40B378;
        material = nullptr;
    }
}
}


// @decomp va=0x1405cfb90 symbol=ClearShadowResources_1405CFB90 status=cleaned name=ClearShadowResources subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearShadowResources_1405CFB90(ClientShadowManager* manager)
{
    for (uint16 index = manager->first; index != 0xffff; index = manager->entries[index].next)
    {
        ShadowEntry& entry = manager->entries[index];
        entry.flags |= 3;
        entry.secondIndex = -1;
        entry.firstIndex = -1;
        entry.activeCount = 0;
    }
    FillBytes_14119FFD0(manager->dirtyBits, 0, sizeof(manager->dirtyBits));
    if (manager->extra)
    {
        manager->extra->methods->Release(manager->extra);
        manager->extra = nullptr;
    }
    if (manager->handle != -1)
    {
        ReleaseShadowHandle_140745210(manager->handle);
        manager->handle = -1;
    }

    void* materialSystem = g_MaterialSystem_14D40B378;
    auto** secondary = manager->secondary + 1;
    auto* slot = manager->slots;
    size_t remaining = 16;
    auto** primary = manager->primary;
    do
    {
        ReleaseTexture(*primary, materialSystem);
        *slot = 0xffff;
        ReleaseTexture(secondary[-1], materialSystem);
        ReleaseTexture(secondary[0], materialSystem);
        ++primary;
        ++slot;
        secondary += 2;
    } while (--remaining);
    ReleaseTexture(manager->depth, materialSystem, int(remaining) - 1);
    ReleaseTexture(manager->color, materialSystem);
}
