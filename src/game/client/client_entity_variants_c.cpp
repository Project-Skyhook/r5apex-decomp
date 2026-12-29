#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity overrides: C_PropData, C_BaseViewModel, CClientEntityList, and C_GameTimescale.
// ---------------------------------------------------------------------------

struct ClientEntityEntry
{
    void*** entity;
    u32 serial;
    u8 reserved[20];
};

extern "C" ClientEntityEntry g_clientEntities_141F33F58[];
extern "C" void*** g_scriptService_14D415040;
extern "C" void KeyValues_Destroy(void*);
extern "C" u8 g_KeyValuesSystemVGui[];
extern "C" void* g_IMaterialProxy_vftable;
extern "C" void Physics_OperatorDelete(void*, size_t);

// @decomp va=0x140880e90 symbol=C_PropData_LevelShutdownPostEntity status=cleaned name=C_PropData::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PropData_LevelShutdownPostEntity(u8* self)
{
    void*& data = *reinterpret_cast<void**>(self + 0x20);
    if (data)
    {
        void* kv = data;
        KeyValues_Destroy(kv);
        using Free = void (*)(void*, void*);
        auto** methods = *reinterpret_cast<void***>(g_KeyValuesSystemVGui);
        reinterpret_cast<Free>(methods[2])(g_KeyValuesSystemVGui, kv);
        data = nullptr;
    }
}

static FORCEINLINE void* ResolveOwner(const u32& value)
{
    u32 handle = value;
    if (handle != 0xffffffffu)
    {
        if (g_clientEntities_141F33F58[u16(handle)].serial == (handle >> 16))
            return g_clientEntities_141F33F58[u16(handle)].entity;
    }
    return nullptr;
}

// @decomp va=0x140627720 symbol=C_BaseViewModel_IsOwnedBy status=cleaned name=C_BaseViewModel::vfunc_103 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_BaseViewModel_IsOwnedBy(u8* self, void* other)
{
    if (self[0x750] & 1)
        return true;
    return other == ResolveOwner(*reinterpret_cast<u32*>(self + 0x16d8));
}

// @decomp va=0x1405c5e70 symbol=CClientEntityList_GetInterface30 status=cleaned name=CClientEntityList::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientEntityList_GetInterface30(u8* self, int index)
{
    auto* entries = reinterpret_cast<ClientEntityEntry*>(self - 0x280050);
    void*** entity;
    if (index <= -2)
        entity = entries[0x3ffe - index].entity;
    else
    {
        if (index < 0)
            return nullptr;
        entity = entries[index].entity;
    }
    using GetInterface = void* (*)(void*);
    if (entity)
        return reinterpret_cast<GetInterface>((*entity)[6])(entity);
    return nullptr;
}

static FORCEINLINE void ResetTimescale(u8* self)
{
    *reinterpret_cast<u32*>(self + 0x24) = 0;
    *reinterpret_cast<u64*>(self + 0x2c) = 0;
    *reinterpret_cast<float*>(self + 0x18) = 1.0f;
    *reinterpret_cast<u64*>(self + 0x1c) = 0x3f800000ULL;
    using SetTimescale = void (*)(void*, float);
    reinterpret_cast<SetTimescale>((*g_scriptService_14D415040)[0x918 / 8])(g_scriptService_14D415040, 1.0f);
}

// @decomp va=0x140839630 symbol=C_GameTimescale_Init status=cleaned name=C_GameTimescale::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_GameTimescale_Init(u8* self)
{
    ResetTimescale(self);
    return true;
}

// @decomp va=0x140839670 symbol=C_GameTimescale_Reset status=cleaned name=C_GameTimescale::vfunc_3 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_GameTimescale_Reset(u8* self)
{
    ResetTimescale(self);
}

struct ToggleTextureProxy
{
    void* vtable;
    void* texture;
    int frame;
};

// @decomp va=0x140747910 symbol=CBaseToggleTextureProxy_ScalarDtor status=cleaned name=CBaseToggleTextureProxy::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseToggleTextureProxy_ScalarDtor(ToggleTextureProxy* self, u32 flags)
{
    self->texture = nullptr;
    self->vtable = &g_IMaterialProxy_vftable;
    self->frame = -1;
    if (flags & 1)
        Physics_OperatorDelete(self, sizeof(*self));
    return self;
}

// @decomp va=0x140738840 symbol=C_PhysPropClientside_SetBit25 status=cleaned name=C_PhysPropClientside::vfunc_21 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PhysPropClientside_SetBit25(u8* self, u8 clear)
{
    self[0x80] = 1;
    auto* flags = reinterpret_cast<u32*>(self - 0x12a8);
    if (clear)
        *flags &= ~(1u << 25);
    else
        *flags |= 1u << 25;
}

struct ClientResourcePrecacher
{
    virtual void Cache(int type, const char* name, bool precache, void* data) = 0;
};

// @decomp va=0x1406ef3e0 symbol=Client_CacheSplash status=cleaned name=Client_CacheSplash subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CacheSplash(ClientResourcePrecacher* self, bool precache)
{
    self->Cache(5, "FX_Splash", precache, nullptr);
}

// @decomp va=0x1406ef6c0 symbol=Client_CacheWaterRipple status=cleaned name=Client_CacheWaterRipple subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CacheWaterRipple(ClientResourcePrecacher* self, bool precache)
{
    self->Cache(5, "FX_WaterRipple", precache, nullptr);
}
