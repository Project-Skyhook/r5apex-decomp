#pragma once
#include "tier0/platform.h"

namespace ServerNetworkVars
{
struct NetworkVariable
{
    u64 key;
    int category;
    int type;
    int index;
    byte reserved[0x0c];
};
static_assert(sizeof(NetworkVariable) == 0x20, "Network variable stride");

extern "C" NetworkVariable g_NetworkVariables_169509820[250];
extern "C" int FindNetworkVariable_140C18A70(const char* name, u64 key, int category, int alternateCategory, bool* primary);
}
