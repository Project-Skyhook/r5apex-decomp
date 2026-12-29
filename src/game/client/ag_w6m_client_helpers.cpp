// Client entity linked-handle bounds forwarder, kbutton KeyUp helper, and input key timestamp recorder.
#include "tier0/platform.h"

namespace AgW6mClientHelpers
{

struct EntHandleEntry
{
    u8* ptr;
    u32 serial;
    u8 pad0C[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

struct LinkedEnt
{
    u8 pad00[0x1380];
    u32 hLinked;
};

struct kbutton_t
{
    s32 down[2];
    s32 state;
};

struct CCommand
{
    s32 keyCode;
    s32 argc;
    u8 pad08[0x410 - 0x08];
    const char* argv0;
};

struct NetOverride
{
    struct Vtbl
    {
        u8 p00[0x108];
        bool (*IsOverride)(void*);
    }* vtbl;
};

extern "C"
{
    extern EntHandleEntry g_EntList_141F33F58[];
    void WorldSpaceSurroundingBounds_1407F1400(void*, void*, void*);

    extern kbutton_t g_kbutton_1681A0FF0;
    void KeyUpCb_1407A1770(const char*);

    extern NetOverride* g_pNet_167F508D8;
    extern s32 g_KeyMap_168590E90[];
    extern u8* g_SlotPtrs_14D4152A0[3];
    u32 Plat_MSTime_140466C70();
}

} // namespace AgW6mClientHelpers

using namespace AgW6mClientHelpers;

extern "C"
{

// @decomp va=0x140648c60 symbol=ClientEnt_QueryLinkedBounds_140648C60 status=cleaned name=sub_140648c60 subsys=client_entities
DECOMP_NOINLINE void ClientEnt_QueryLinkedBounds_140648C60(LinkedEnt* self, void* outMins, void* outMaxs)
{
    u32 h = self->hLinked;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntList_141F33F58[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            WorldSpaceSurroundingBounds_1407F1400(e->ptr + 0x458, outMins, outMaxs);
    }
}

// @decomp va=0x1407001e4 symbol=IN_KeyUp_1407001E4 status=cleaned name=sub_1407001e4 subsys=client_entities
DECOMP_NOINLINE void IN_KeyUp_1407001E4(const CCommand* args, const char* cmd)
{
    s32 k = args->keyCode;
    if (k == -1)
    {
        g_kbutton_1681A0FF0.state = 4;
        g_kbutton_1681A0FF0.down[0] = 0;
        g_kbutton_1681A0FF0.down[1] = 0;
        return;
    }
    s32 d0 = g_kbutton_1681A0FF0.down[0];
    if (d0 == k)
    {
        g_kbutton_1681A0FF0.down[0] = 0;
    }
    else if (g_kbutton_1681A0FF0.down[1] == k)
    {
        g_kbutton_1681A0FF0.down[1] = 0;
    }
    else
    {
        KeyUpCb_1407A1770(cmd);
        return;
    }
    if (g_kbutton_1681A0FF0.down[0] || g_kbutton_1681A0FF0.down[1])
        return;
    if (g_kbutton_1681A0FF0.state & 1)
    {
        g_kbutton_1681A0FF0.state &= ~1;
        g_kbutton_1681A0FF0.state |= 4;
    }
}

// @decomp va=0x140701ec0 symbol=Cmd701_RecordTime_140701EC0 status=cleaned name=sub_140701ec0 subsys=client_entities
DECOMP_NOINLINE void Cmd701_RecordTime_140701EC0(void*, bool active, s32 key)
{
    if (!active)
        return;
    if (!g_pNet_167F508D8)
        return;
    if (!g_pNet_167F508D8->vtbl->IsOverride(g_pNet_167F508D8) && static_cast<u32>(key - 0x73) <= 0xc1u)
        return;
    s32 idx = g_KeyMap_168590E90[key];
    if (idx < 0)
        return;
    for (s32 i = 0; i < 3; ++i)
    {
        if (g_SlotPtrs_14D4152A0[i])
            *reinterpret_cast<u32*>(g_SlotPtrs_14D4152A0[i] + static_cast<s64>(idx) * 4 + 0xddc) = Plat_MSTime_140466C70();
    }
}

} // extern "C"
