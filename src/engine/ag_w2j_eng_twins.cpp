// Engine core exact playlist mode counter and HTTP session reset helpers.
#include "tier0/platform.h"

namespace AgW2jEngTwins
{
struct KeyValues
{
    u8 name[3];
    u8 nameLow;
    u8 reserved[0x24];
    u8 type, flags;
    u16 nameHigh;
    u32 pad;
    KeyValues* next;
    KeyValues* child;
    KeyValues* chain;

    static FORCEINLINE KeyValues* first(KeyValues* key)
    {
        KeyValues* p = key ? key->child : nullptr;
        while (p && p->type) p = p->next;
        return p;
    }
    static FORCEINLINE KeyValues* after(KeyValues* key)
    {
        KeyValues* p = key ? key->next : nullptr;
        while (p && p->type) p = p->next;
        return p;
    }
};

struct HttpSlot
{
    u8 flag00;
    u8 pad01[0x47];
    char date[0x40];      // +0x48
    u8 empty88;           // +0x88
    u8 pad89[0x1F];
    s32 handleA8;         // +0xA8
};
static_assert(sizeof(HttpSlot) == 0xAC, "HttpSlot size");

extern "C"
{
    KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
    extern HttpSlot g_HttpSlots_141846CC8[2];
    void CloseHandle_14032A670(s32 h);
    void CopyStr_14047CBE0(char* dst, size_t maxLen, const char* src);
}
} // namespace AgW2jEngTwins

using namespace AgW2jEngTwins;

// @decomp va=0x1402793a0 size=141 status=cleaned symbol=PlaylistModeCount_1402793A0
extern "C" DECOMP_NOINLINE u8 PlaylistModeCount_1402793A0(KeyValues* playlist)
{
    auto* modes = FindKey_1404744E0(playlist, "gamemodesWithAncestor", false);
    if (!modes)
        modes = FindKey_1404744E0(playlist, "gamemodes", false);
    if (!modes)
        return 0;
    u8 count = 0;
    for (auto* p = KeyValues::first(modes); p; p = KeyValues::after(p))
        ++count;
    return count;
}

// @decomp va=0x1402009d0 size=84 status=cleaned symbol=ResetHttpSlots_1402009D0
extern "C" DECOMP_NOINLINE void ResetHttpSlots_1402009D0()
{
    HttpSlot* s = g_HttpSlots_141846CC8;
    for (int i = 0; i < 2; ++i, ++s)
    {
        if (s->flag00)
        {
            CloseHandle_14032A670(s->handleA8);
            CopyStr_14047CBE0(s->date, 0x40, "Thu, 01 Jan 1970 00:00:00 GMT");
            s->empty88 = 0;
        }
    }
}
