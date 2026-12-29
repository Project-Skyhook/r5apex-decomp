// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace HandEffects
{
struct Vector
{
    float x, y, z;
};
struct Entry
{
    byte pad[32];
    void *particle;
};
struct Effects
{
    byte pad[16];
    Entry *entries;
    byte pad2[16];
    int count;

    FORCEINLINE bool Contains(void *particle) const
    {
        if (particle)
            for (int i = 0; i < count; ++i)
                if (particle == entries[i].particle)
                    return true;
        return false;
    }
};

struct Player
{
    byte pad[0x820];
    Effects effects;
    byte pad2[0x9e8 - 0x820 - sizeof(Effects)];
    u64 mask;
    byte pad3[0x19d8 - 0x9f0];
    void *effect;
    char attachment[64];
    int index;
};

extern "C"
{
    extern Vector g_Zero_167215060;
    extern void **g_Particles_14D4E6D68;
    void ScriptError_1408DDB70(const char*, ...);
    void Stop_1409048D0(Effects*, void*);
    u16 Find_140B1C900(void*, const char*);
    void *Get_140B1C8A0(void*, u16);
    void *Create_140903FC0(Effects*, void*, int, int, Vector, u64, bool, void*);
    void Attach_1406838D0(Player*);
    void Update_140683150(Player*);
}

static FORCEINLINE void *CreateEffect(Effects *effects, const char *name, Vector origin, u64 mask)
{
    void *library = g_Particles_14D4E6D68[32];
    u16 id = Find_140B1C900(library, name);
    void *definition = id == 0xffff ? nullptr : Get_140B1C8A0(library, id);
    if (!definition)
        return nullptr;
    return Create_140903FC0(effects, definition, 0, -1, origin, mask, false, nullptr);
}

// @decomp va=0x140683ab0 symbol=StartEffectOnPlayerHands_140683AB0 status=cleaned name=StartEffectOnPlayerHands subsys=client_entities
extern "C" void StartEffectOnPlayerHands_140683AB0(Player *player, const char *effect, const char *attachment)
{
    if (!*effect)
    {
        ScriptError_1408DDB70("No Effect name provided for StartEffectOnPlayerHands( effectName, attachmentName )\n");
        player->index = -1;
        player->attachment[0] = 0;
        return;
    }

    if (player->effects.Contains(player->effect))
    {
        Stop_1409048D0(&player->effects, player->effect);
        player->index = -1;
        player->attachment[0] = 0;
    }
    player->effect = CreateEffect(&player->effects, effect, g_Zero_167215060, player->mask);
    if (*attachment)
    {
        // Copy the attachment name, including its terminator.
        char* dest = player->attachment;
        do { *dest = *attachment++; } while (*dest++);
        Attach_1406838D0(player);
    }
    Update_140683150(player);
}
}
