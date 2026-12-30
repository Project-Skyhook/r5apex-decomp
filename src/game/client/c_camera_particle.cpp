#include "tier0/platform.h"

namespace CameraFX
{
struct Command
{
    int source, argc;
    byte buffer[0x408];
    const char *argv[64];
};

struct Effects
{
    struct VTable
    {
        void *pad[8];
        void (*Precache)(Effects*, int, const char*, int, void*);
        int (*Index)(Effects*, const char*);
    } *vt;
};

struct Renderable
{
    struct VTable
    {
        void *pad[26];
        int (*LookupAttachment)(Renderable*, const char*);
    } *vt;
};

struct Player
{
    byte pad[0x2F40];
    unsigned viewModel;
};

struct Entry
{
    void *entity;
    unsigned serial;
    byte pad[20];
};

struct Vector { float x,y,z; };

extern "C"
{
    extern Effects *g_Effects_14D414768;
    extern Entry g_Entities_141F33F58[];
    union Handle { unsigned value; struct { u16 index, serial; }; };
    extern Handle g_LocalPlayer_14172E9CC;
    extern Vector g_Zero_167215060;
    void ScriptError_1408DDB70(const char*, ...);
    int SpawnEffect_1407F9D20(Player*, int, int, int, Vector*, void*, int, int, bool);
    void ActivateEffect_1407FA4B0(int, bool);
}

static FORCEINLINE void *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x140647260 symbol=CameraParticle_140647260 status=cleaned name=CameraParticle subsys=client_entities
extern "C" void CameraParticle_140647260(const Command& args)
{
    if (args.argc <= 1)
        return;
    const char *name = args.argv[1];
    if (!name || !*name)
        return;
    g_Effects_14D414768->vt->Precache(g_Effects_14D414768, 0, name, -1, nullptr);
    int id;
    if (*name)
    {
        id = g_Effects_14D414768->vt->Index(g_Effects_14D414768, name);
        if (id == 0xffff)
        {
            ScriptError_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
            id = 0;
        }
    }
    else
        id = 0;
    // This camera command requires an active local player.
    Player *player;
    if (g_LocalPlayer_14172E9CC.value != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[g_LocalPlayer_14172E9CC.value & 0xffffu];
        if (entry.serial == g_LocalPlayer_14172E9CC.serial)
            player = static_cast<Player*>(entry.entity);
        else
            player = nullptr;
    }
    else
        player = nullptr;
    auto model = static_cast<byte*>(Resolve(player->viewModel));
    if (model)
    {
        Vector origin = g_Zero_167215060;
        auto render = reinterpret_cast<Renderable*>(model + 16);
        int effect = SpawnEffect_1407F9D20(player, id, 7, render->vt->LookupAttachment(render, "CAMERA"), &origin, nullptr, 11, -1, true);
        ActivateEffect_1407FA4B0(effect, true);
    }
}
}
