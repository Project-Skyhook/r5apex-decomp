// Server CParticleSystem network slot registration, init, resolve, and reset helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkSlots
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}





struct Table
{
    void* reserved[8];
    int (*Add)(void*, bool, const char*, int, const void*);
    int (*Find)(void*, const char*);
};
struct StringTable { Table* methods; };
extern "C" StringTable* g_strings_14D4EC378;
extern "C" void Update_140D74710(u8*);
extern "C" void Initialize_140CFA810(u8*);
extern "C" bool Configure_140D74060(u8*);
extern "C" void ChangeMode_140D649B0(u8*);
extern "C" void Remove_140E37010(u8*);
extern "C" void Reset_140CF9FD0(u8*);
extern "C" DECOMP_NOINLINE void ActivateNetworkSlot_140D743F0(u8*);

static FORCEINLINE void RegisterString(u8* entity)
{
    if (*reinterpret_cast<int*>(entity + 0xb28) < 0)
    {
        const char* text = *reinterpret_cast<const char**>(entity + 0xb18);
        if (text && *text)
            g_strings_14D4EC378->methods->Add(g_strings_14D4EC378, true, text, -1, nullptr);
    }
}
}
using namespace NetworkSlots;

// @decomp va=0x140d74010 symbol=RegisterSlotString_140D74010 status=cleaned name=CParticleSystem::RegisterSlotString subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterSlotString_140D74010(u8* entity)
{
    RegisterString(entity);
}

// @decomp va=0x140d74260 symbol=InitializeNetworkSlot_140D74260 status=cleaned name=CParticleSystem::InitializeNetworkSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeNetworkSlot_140D74260(u8* entity)
{
    Initialize_140CFA810(entity);
    if (Configure_140D74060(entity))
    {
        int& mode = *reinterpret_cast<int*>(entity + 0xe8);
        if (mode != 4)
        {
            mode = 4;
            ChangeMode_140D649B0(entity);
        }
        entity[0x63c] = 0;
    }
    RegisterString(entity);
    if (entity[0xb10])
        Remove_140E37010(entity + 0x40);
}

// @decomp va=0x140d74300 symbol=ResolveNetworkSlot_140D74300 status=cleaned name=CParticleSystem::ResolveNetworkSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResolveNetworkSlot_140D74300(u8* entity)
{
    const char* text = *reinterpret_cast<const char**>(entity + 0xb18);
    if (text && *text)
    {
        int index = g_strings_14D4EC378->methods->Find(g_strings_14D4EC378, text);
        Set(entity, 0xb28, index != 0xffff ? index : 0);
    }
    if (entity[0xb12])
    {
        entity[0xb12] = 0;
        ActivateNetworkSlot_140D743F0(entity);
    }
}

// @decomp va=0x140d74390 symbol=ResetNetworkSlot_140D74390 status=cleaned name=CParticleSystem::ResetNetworkSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetNetworkSlot_140D74390(u8* entity)
{
    Reset_140CF9FD0(entity);
    if (entity[0xb11])
        Set(entity, 0xb20, u8(0));
}

// @decomp va=0x140d743f0 symbol=ActivateNetworkSlot_140D743F0 status=cleaned name=ActivateNetworkSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateNetworkSlot_140D743F0(u8* entity)
{
    if (entity[0xb20] == 0)
    {
        EntityList* globals = g_entityList;
        float& start = *reinterpret_cast<float*>(entity + 0xb2c);
        if (start != globals->time)
        {
            float time = globals->time;
            int index = *reinterpret_cast<u16*>(entity + 0x58);
            if ((short)index != -1)
            {
                _InterlockedOr16(globals->flags + (short)index + 32, 0x200);
                time = globals->time;
                globals = g_entityList;
            }
            start = time;
        }
        if (entity[0xb20] != 1)
        {
            int index = *reinterpret_cast<u16*>(entity + 0x58);
            if ((short)index != -1)
                _InterlockedOr16(globals->flags + (short)index + 32, 0x200);
            entity[0xb20] = 1;
        }
        Update_140D74710(entity);
    }
}
