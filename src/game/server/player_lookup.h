#pragma once

#include "tier0/platform.h"

namespace ServerPlayers
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float curtime;  // +0x10
    u8 pad14[0x20];
    s32 maxClients; // +0x34
    u8 pad38[0x40];
    u8* pEdicts;    // +0x78
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

static FORCEINLINE u8* GetPlayerByIndex(s32 idx)
{
    if (idx <= 0 || idx > gpGlobals_14D4EC368->maxClients)
        return nullptr;
    s16 si = static_cast<s16>(idx);
    if (si == -1)
        return nullptr;
    return *reinterpret_cast<u8**>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(si) * 8 + 0x3C040);
}
}
