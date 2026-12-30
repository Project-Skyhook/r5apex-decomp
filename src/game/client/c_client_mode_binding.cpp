#include <string.h>
#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    void* entity;
    u32 serial;
    byte pad[20];
};

union EntHandle
{
    u32 raw;
    struct
    {
        u16 index;
        u16 serial;
    };
};

struct Globals
{
    byte pad[0x3c];
    int m_nMaxClients;
};

struct ClientMode
{
    struct VTable
    {
        void* pad0[0xe0 / 8];
        bool (*ShouldBlockInput)(ClientMode*);
        void* pad1[(0x108 - 0xe8) / 8];
        bool (*IsKeyAllowed)(ClientMode*);
        void* pad2[(0x150 - 0x110) / 8];
        int (*HandleBinding)(ClientMode*, int down, u32 key, const char* binding);
    }* vtable;
};

struct HudElement
{
    byte pad[0x2f0];
    int m_nState;
};

struct HudChat
{
    struct VTable
    {
        void* pad[0x140 / 8];
        bool (*IsActive)(HudChat*);
    }* vtable;
    byte pad_08[0x328];
    HudChat* next;
};

extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" Globals* g_pGlobals_14171F448;
extern "C" EntSlot g_EntList_141F33F58[];
extern "C" EntHandle g_LocalPlayer_141732B04;
extern "C" HudChat* g_HudChatList_14D415190;

extern "C" u32 MapControllerKey_1402298B0(u32 key);
extern "C" HudElement* GetHudMenu_1406F4CA0();
extern "C" void CloseHudMenu_1406F4250(HudElement* menu);
extern "C" int GetTeamId_14066D190(void* ent);
extern "C" int Q_stricmp_1411C3A50(const char* a, const char* b);
extern "C" void SetChatMode_1406F4320(HudChat* p, int team);
extern "C" void OpenChatInput_1406F4150(HudChat* p, int a, bool b);

// @decomp va=0x1405cd180 symbol=OpenActiveHudChat_1405CD180 status=cleaned name=OpenActiveHudChat subsys=client_entities linkage=internal
static DECOMP_NOINLINE void OpenActiveHudChat_1405CD180(ClientMode*, int team)
{
    for (HudChat* p = g_HudChatList_14D415190; p; p = p->next)
    {
        if (p->vtable->IsActive(p))
        {
            SetChatMode_1406F4320(p, team);
            OpenChatInput_1406F4150(p, 1, true);
            return;
        }
    }
}
}

// @decomp va=0x1405cd210 symbol=ClientModeShared_ExecuteBinding_1405CD210 status=cleaned name=ClientModeShared::ExecuteBinding subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientModeShared_ExecuteBinding_1405CD210(ClientMode* selfInput, bool down, u32 key, const char* binding)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    ClientMode* self = reinterpret_cast<ClientMode*>(selfBits);
    if (key >= 0x73 && key <= 0x134 && !self->vtable->IsKeyAllowed(self))
        return 0;

    if (g_pClientMode_14D415040->vtable->ShouldBlockInput(g_pClientMode_14D415040))
        return 1;

    if (key == 0x46 && down)
    {
        HudElement* menu = GetHudMenu_1406F4CA0();
        if (menu && menu->m_nState == 1)
        {
            CloseHudMenu_1406F4250(menu);
            return 0;
        }
    }
    else
    {
        if (binding)
        {
            if (strcmp(binding, "say") == 0)
            {
                if (down && (!g_pGlobals_14171F448 || g_pGlobals_14171F448->m_nMaxClients != 3))
                    OpenActiveHudChat_1405CD180(self, 0);
                return 0;
            }
            if (Q_stricmp_1411C3A50(binding, "say_team") == 0)
            {
                if (down && (!g_pGlobals_14171F448 || g_pGlobals_14171F448->m_nMaxClients != 3))
                    OpenActiveHudChat_1405CD180(self, 1);
                return 0;
            }
        }

        if (key >= 0x73 && key <= 0x134)
            key = MapControllerKey_1402298B0(key);
    }

    if (g_LocalPlayer_141732B04.raw != ~0u)
    {
        EntSlot& slot = g_EntList_141F33F58[g_LocalPlayer_141732B04.index];
        if (slot.serial == g_LocalPlayer_141732B04.serial && slot.entity && GetTeamId_14066D190(slot.entity) > 1)
        {
            if (!self->vtable->HandleBinding(self, down, key, binding))
                return 0;
        }
    }
    return 1;
}
