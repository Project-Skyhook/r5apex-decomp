#include "tier0/platform.h"
#include <stdint.h>
namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;       // 0x10
    uint8_t pad_0014[0x20];
    int32_t maxClients;  // 0x34
    uint8_t pad_0038[0x40];
    uint8_t* pEdicts;    // 0x78
};
struct EdictTable
{
    uint8_t pad_0000[0x40];
    int16_t flags[1]; // 0x40
    uint8_t pad_0042[0x3c006];
    uint8_t* pPlayer; // 0x3c048
};
struct ScriptCtx
{
    uint8_t pad_0000[0x4];
    int32_t m_argc;      // 0x04
    uint8_t pad_0008[0x50];
    void* m_pArgs;       // 0x58
    void* m_pVM; // 0x60
    uint8_t pad_0068[0x3b0];
    const char* m_strArg; // 0x418
};
extern "C" {
    extern ServerGlobals* gpGlobals_Server_14D4EC368;
    extern uint8_t g_EmptyStr_141324120[];
    void* FindItem_140B544E0(void*, const char*);
    int32_t FindSlot_140B54810(void*, void*);
    void ItemFallback_140BE3840(void*, int32_t, u8, bool);
    void ItemApply_140B534A0(void*, int32_t, void*, bool);
}
}

// @decomp va=0x140fffba0 symbol=Server_CmdWeaponItem_140FFFBA0 status=cleaned name=sub_140fffba0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_CmdWeaponItem_140FFFBA0(ScriptCtx* ctx)
{
    int32_t argc = ctx->m_argc;
    if (argc < 1)
        return;
    ServerGlobals* globals = gpGlobals_Server_14D4EC368;
    if (globals->maxClients < 1)
        return;
    uint8_t* player = reinterpret_cast<EdictTable*>(globals->pEdicts)->pPlayer;
    if (!player || *reinterpret_cast<int32_t*>(player + 0x6300) == 2)
        return;
    const char* name;
    if (argc <= 1) name = reinterpret_cast<const char*>(g_EmptyStr_141324120);
    else name = ctx->m_strArg;
    void* item = FindItem_140B544E0(player + 0x1688, name);
    if (!item)
        return;
    int32_t kind = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(item) + 0x2750);
    if ((static_cast<uint32_t>(kind) - 1u) > 4u)
    {
        u8 slot = static_cast<u8>(FindSlot_140B54810(player, item));
        ItemFallback_140BE3840(player, 0, slot, 0);
        return;
    }
    ItemApply_140B534A0(player, *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(item) + 0x2754), item, 0);
}
