#pragma once

#include "tier0/platform.h"

namespace ClientStatusEffects
{
struct Entity;
struct Methods
{
    void* reserved[118];
    Entity* (*Next)(Entity*);
    void* gap[19];
    const char* (*ClassName)(Entity*);
    void* gap1[12];
    bool (*IsPlayer)(Entity*);
    void* gap2;
    bool (*HasInlineEffects)(Entity*);
    void* gap3[25];
    bool (*IsNPC)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte reserved[0x9d0 - 8];
    Entity* plugin;
};
struct Effect
{
    void* methods;
    u32 id;
};

struct Timed
{
    void* methods;
    u32 id;
    float end, easeOut, remaining;
};

extern "C" void ReportError_1408DDB70(const char*, ...);
struct Effects
{
    Timed* timed;
    Effect* endless;
    size_t timedCount, endlessCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1d20);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1e10);
        }
        else if (entity->methods->IsNPC(entity))
        {
            timedCount = 3;
            endlessCount = 6;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1940);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1988);
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xa10);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0xb00);
        }
        else
        {
            timedCount = 1;
            endlessCount = 1;
            Entity* plugin = entity->plugin;
            if (!plugin)
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xa00);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(plugin) + 0xa18);
        }
        return true;
    }
};

struct Manager { byte pad[0xa30]; unsigned serial; };
extern "C" Manager* g_Manager_168160A78;
extern "C" int g_Count_14D4D96B4;
extern "C" bool Validate_14089CB30(const char*, Entity*);
extern "C" void Notify_1405BE1D0(byte*, int, byte*);
}
