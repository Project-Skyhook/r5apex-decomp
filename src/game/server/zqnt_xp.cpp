// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
}


struct Engine
{
    struct Methods
    {
        void* pad[0x5c8 / 8];
        void (*Lookup)(Engine*, int, const char*, s64*);
        void* pad2[2];
        int (*Read)(Engine*, int, s64);
        void* pad3[6];
        void (*Write)(Engine*, int, s64, int);
    }* methods;
};
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

static FORCEINLINE void Lookup(int player, const char* name, s64& key)
{
    g_Engine_14D4EC388->methods->Lookup(g_Engine_14D4EC388, player, name, &key);
}

static FORCEINLINE int Read(int player, s64 key)
{
    return g_Engine_14D4EC388->methods->Read(g_Engine_14D4EC388, player, key);
}

static FORCEINLINE void Write(int player, s64 key, int value)
{
    g_Engine_14D4EC388->methods->Write(g_Engine_14D4EC388, player, key, value);
}
}

// @decomp va=0x140dd7ca0 symbol=AddMatchExperience status=cleaned name=AddMatchExperience subsys=server_and_world
extern "C" void AddMatchExperience(u8* self, int amount, int category)
{
    int player = *reinterpret_cast<short*>(self + 0x58) - 1;
    s64 key = -1;
    Lookup(player, "xp", key);
    int prior = Read(player, key);
    _ReadWriteBarrier();
    int xp = amount + prior;
    int& current = *reinterpret_cast<int*>(self + 0x634c);
    if (current != xp)
    {
        NetworkStateChanged(self);
        current = xp;
    }
    Write(player, key, current);
    char name[256];
    Format_14047CBE0(name, sizeof(name), "xp_match[%d]", category);
    Lookup(player, name, key);
    int total = Read(player, key) + _mm_cvtsi128_si32(_mm_cvtsi32_si128(amount));
    Write(player, key, total);
    Format_14047CBE0(name, sizeof(name), "xp_match_count[%d]", category);
    Lookup(player, name, key);
    int count = Read(player, key) + 1;
    Write(player, key, count);
}
