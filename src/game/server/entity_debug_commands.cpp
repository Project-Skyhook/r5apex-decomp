#include "tier0/platform.h"

namespace
{
struct Command
{
    int reserved;
    int count;
    byte gap[0x410 - 8];
    const char* args[64];
};

struct PlayerEntity
{
    byte pad[0x6300];
    int state;
};

struct ServerSlots
{
    byte pad[0x3c040];
    PlayerEntity* players[0x8000];
};

struct ServerGlobals
{
    byte pad[0x34];
    int maxClients;
    byte gap[0x40];
    ServerSlots* slots;
};

extern "C" int client_14D4ECBF4;
extern "C" ServerGlobals* g_server_14D4EC368;

static FORCEINLINE PlayerEntity* Player(int index)
{
    if (index > 0)
    {
        PlayerEntity* current = nullptr;
        if (index <= g_server_14D4EC368->maxClients)
        {
            if (short(index) == -1)
                return nullptr;
            current = g_server_14D4EC368->slots->players[short(index)];
            if (!current || current->state == 2)
                return nullptr;
        }
        return current;
    }
    return nullptr;
}

extern "C" void UTIL_SetDebugBits_140D309F0(PlayerEntity* player, const char* name, u32 bits);

static FORCEINLINE void SetOverlay(const Command& args, u32 bits)
{
    const char* name = "";
    if (args.count > 1)
        name = args.args[1];
    UTIL_SetDebugBits_140D309F0(Player(client_14D4ECBF4 + 1), name, bits);
}
}

// @decomp va=0x140cfdd60 size=104 symbol=SetEntityOverlay_140CFDD60 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFDD60(const Command& args)
{
    SetOverlay(args, 0x2u);
}

// @decomp va=0x140cfddd0 size=104 symbol=SetEntityOverlay_140CFDDD0 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFDDD0(const Command& args)
{
    SetOverlay(args, 0x1u);
}

// @decomp va=0x140cfe140 size=104 symbol=SetEntityOverlay_140CFE140 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE140(const Command& args)
{
    SetOverlay(args, 0x4u);
}

// @decomp va=0x140cfe1b0 size=104 symbol=SetEntityOverlay_140CFE1B0 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE1B0(const Command& args)
{
    SetOverlay(args, 0x20u);
}

// @decomp va=0x140cfe220 size=104 symbol=SetEntityOverlay_140CFE220 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE220(const Command& args)
{
    SetOverlay(args, 0x40u);
}

// @decomp va=0x140cfe290 size=104 symbol=SetEntityOverlay_140CFE290 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE290(const Command& args)
{
    SetOverlay(args, 0x100u);
}

// @decomp va=0x140cfe300 size=104 symbol=SetEntityOverlay_140CFE300 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE300(const Command& args)
{
    SetOverlay(args, 0x20000000u);
}

// @decomp va=0x140cfe370 size=104 symbol=SetEntityOverlay_140CFE370 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140CFE370(const Command& args)
{
    SetOverlay(args, 0x40000000u);
}

// @decomp va=0x140d00330 size=104 symbol=SetEntityOverlay_140D00330 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140D00330(const Command& args)
{
    SetOverlay(args, 0x10u);
}

// @decomp va=0x140d003c0 size=104 symbol=SetEntityOverlay_140D003C0 status=cleaned subsys=server_and_world
extern "C" void SetEntityOverlay_140D003C0(const Command& args)
{
    SetOverlay(args, 0x8u);
}

namespace
{
struct OverlayEntity
{
    void** methods;
    u32 handle;
    byte gap[0x350 - 12];
    u32 solidFlags;
    byte solidType;
    byte gap2[0x5e0 - 0x355];
    u32 overlays;
};

struct Entry
{
    OverlayEntity* entity;
    byte gap[16];
    Entry* next;
    byte tail[16];
};

struct OverlayVar
{
    byte pad[0x6c];
    int value;
};

extern "C" OverlayVar* g_showSolids_1423A4258;
extern "C" Entry* g_first_14271F1A8;
extern "C" Entry g_entries_14241F1A8[];

static FORCEINLINE OverlayEntity* Next(OverlayEntity* previous)
{
    Entry* entry;
    if (!previous)
    {
        entry = g_first_14271F1A8;
        return entry ? entry->entity : nullptr;
    }
    else
    {
        u32 index = previous->handle == ~0u ? 0xffffu : previous->handle & 0xffffu;
        entry = &g_entries_14241F1A8[index];
        if (!entry)
            return nullptr;
        entry = entry->next;
    }
    return entry ? entry->entity : nullptr;
}
}

// @decomp va=0x140cf9500 size=150 symbol=UpdateSolidOverlays_140CF9500 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateSolidOverlays_140CF9500()
{
    int mode = g_showSolids_1423A4258->value;
    for (OverlayEntity* entity = Next(nullptr); entity; entity = Next(entity))
    {
        if (mode == 1 && entity->solidType && !(entity->solidFlags & 0x44))
            entity->overlays |= 0x80u;
        else if (mode == 2)
            entity->overlays |= 0x80u;
        else
            entity->overlays &= ~0x80u;
    }
}

// @decomp va=0x140cfea30 size=85 symbol=VisitDebugEntities_140CFEA30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VisitDebugEntities_140CFEA30(const Command& args)
{
    if (args.count < 2)
        return;
    OverlayEntity* entity = nullptr;
    while ((entity = Next(entity)) != nullptr)
    {
    }
}

namespace
{
using EntityCallback = void (*)(void*);

extern "C" void ForEachDebugEntity_140D78150(EntityCallback);
extern "C" void ApplyEntityCommand_140D788B0(const Command&, EntityCallback);
extern "C" void ShowDebugOverlays_140D78220(void*);
extern "C" void EmptyCallback_1401B3280(void*);
extern "C" void DescribeEntity_140D78740(void*);
extern "C" void Entity_TogglePhysFlag8000_140D78850(void*);
}

// @decomp va=0x140d78230 symbol=ShowEntityOverlays_140D78230 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShowEntityOverlays_140D78230()
{
    ForEachDebugEntity_140D78150(ShowDebugOverlays_140D78220);
}

// @decomp va=0x140d78240 symbol=VisitDebugEntities_140D78240 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VisitDebugEntities_140D78240()
{
    ForEachDebugEntity_140D78150(EmptyCallback_1401B3280);
}

// @decomp va=0x140d78d20 symbol=DescribeEntityCommand_140D78D20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DescribeEntityCommand_140D78D20(const Command& args)
{
    ApplyEntityCommand_140D788B0(args, DescribeEntity_140D78740);
}

// @decomp va=0x140d78d30 symbol=ToggleEntityPhysicsCommand_140D78D30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleEntityPhysicsCommand_140D78D30(const Command& args)
{
    ApplyEntityCommand_140D788B0(args, Entity_TogglePhysFlag8000_140D78850);
}
