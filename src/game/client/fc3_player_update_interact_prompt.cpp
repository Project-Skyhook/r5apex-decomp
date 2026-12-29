// Updates active player interaction prompt target via script hook and entity queries.
// @decomp-flags: /fp:precise
#include "tier0/platform.h"

namespace
{
struct ScriptObject
{
    u64 val;
    u32 pad_08;
    u16 flags;
    s16 type;
};

struct ScriptCallDesc
{
    void* name;
    u32 pad_08;
    u32 flags;
};

struct ClientMode
{
    struct VTable
    {
        void* pad[0x7b0 / 8];
        bool (*IsPromptBlocked)(ClientMode*);
    }* vtable;
};

struct InteractTarget
{
    struct VTable
    {
        void* pad0[0x4e0 / 8];
        bool (*IsFlag4E0)(InteractTarget*);
        void* pad1[(0x4f0 - 0x4e8) / 8];
        bool (*IsFlag4F0)(InteractTarget*);
    }* vtable;
    byte pad_08[0x9e0];
    u64 m_InteractMask; // +0x9e8
};

struct C_Player
{
    struct VTable
    {
        void* pad[0x4b8 / 8];
        bool (*IsAlive)(C_Player*);
    }* vtable;
    byte pad_08[0x44a];
    byte m_b452;        // +0x452
    byte pad_453[0x2dd];
    byte m_b730;        // +0x730
    byte pad_731[0x2b7];
    u64 m_InteractMask; // +0x9e8
    byte pad_9f0[0x2554];
    u32 m_hPromptEnt;   // +0x2f44
    byte pad_2f48[0xb4a];
    byte m_b3a92;       // +0x3a92
    byte m_b3a93;       // +0x3a93
};

extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" byte g_PromptMgr_1423356E0[];
extern "C" void* g_pScriptVM_14D4D9700;
extern "C" void* g_pScriptHook_141721C88;

extern "C" void Prompt_Clear_14099E470(void* mgr, C_Player* player, int a, int b);
extern "C" void Prompt_Set_14099EA50(C_Player* player, InteractTarget* target, int mode);
extern "C" bool Player_Check66CE30_14066CE30(C_Player* player);
extern "C" bool Player_HasScriptHook_1408683C0(C_Player* player);
extern "C" void* Player_GetScriptHandle_1407D9330(C_Player* player);
extern "C" void ScriptVM_Call_141055BF0(void* vm, void* hook, ScriptCallDesc* desc, int nargs, ScriptObject* ret, void* unused);
extern "C" void ScriptVM_Release_141057590(void* vm, ScriptObject* obj);
extern "C" InteractTarget* Player_FindPrimaryTarget_1409D9DB0(C_Player* player);
extern "C" InteractTarget* Player_FindFallbackTarget_14085E8C0(C_Player* player, bool one);
}

// @decomp va=0x140681aa0 symbol=Player_UpdateInteractPrompt_140681AA0 status=cleaned name=sub_140681aa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Player_UpdateInteractPrompt_140681AA0(C_Player* player)
{
    if (!player)
        return;

    if (!player->vtable->IsAlive(player) || !player->m_b3a92)
        return;

    if (player->m_b730 || !player->m_b3a93)
    {
        Prompt_Clear_14099E470(g_PromptMgr_1423356E0, player, 0, 0);
        player->m_hPromptEnt = 0xffffffff;
        return;
    }

    if (Player_Check66CE30_14066CE30(player) || player->m_b452 == 0xc)
    {
        Prompt_Clear_14099E470(g_PromptMgr_1423356E0, player, 0, 0);
        player->m_hPromptEnt = 0xffffffff;
        return;
    }

    InteractTarget* target = nullptr;
    int mode = 0;
    bool overridePrompt = false;

    if (!g_pClientMode_14D415040->vtable->IsPromptBlocked(g_pClientMode_14D415040)
        && Player_HasScriptHook_1408683C0(player))
    {
        void* hook = g_pScriptHook_141721C88;
        if (hook)
        {
            ScriptObject ret;
            ret.flags = 0;
            ret.type = 0;
            ret.val = 0;
            ScriptCallDesc desc;
            desc.name = Player_GetScriptHandle_1407D9330(player);
            desc.flags = 0x230000;
            ScriptVM_Call_141055BF0(g_pScriptVM_14D4D9700, hook, &desc, 1, &ret, nullptr);

            switch (ret.type)
            {
            case 0:
                overridePrompt = false;
                break;
            case 1:
                overridePrompt = (*reinterpret_cast<float*>(&ret.val) != 0.0f);
                break;
            case 5:
                overridePrompt = (static_cast<u32>(ret.val) != 0);
                break;
            case 6:
                overridePrompt = *reinterpret_cast<bool*>(&ret.val);
                break;
            default:
                break;
            }
            ScriptVM_Release_141057590(g_pScriptVM_14D4D9700, &ret);

            if (overridePrompt)
            {
                mode = 2;
                goto apply_prompt;
            }
        }
    }

    target = Player_FindPrimaryTarget_1409D9DB0(player);
    if (target)
    {
        mode = 3;
    }
    else
    {
        target = Player_FindFallbackTarget_14085E8C0(player, true);
        if (!target)
            goto apply_prompt;

        if (!target->vtable->IsFlag4F0(target) && !target->vtable->IsFlag4E0(target))
            mode = 1;
    }

    if (!(player->m_InteractMask & target->m_InteractMask))
    {
        Prompt_Clear_14099E470(g_PromptMgr_1423356E0, player, 0, 0);
        player->m_hPromptEnt = 0xffffffff;
        return;
    }

apply_prompt:
    Prompt_Set_14099EA50(player, target, mode);
}
