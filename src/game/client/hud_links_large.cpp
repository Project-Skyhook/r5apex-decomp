// @decomp-flags /std:c++17 /volatile:iso
#include "tier0/platform.h"
#include <utility>

// ---------------------------------------------------------------------------
// Source Engine client HUD lifecycle helper: shuts down HUD element link tables.
// ---------------------------------------------------------------------------

namespace hud_links {
struct HudLink {
    HudLink* prev;
    HudLink* next;
    void* value;

    __forceinline void Unlink() {
        if (prev)
            prev->next = next;
        if (next)
            next->prev = prev;
        value = nullptr;
    }
};

template<size_t N, size_t... I>
__forceinline void UnlinkReverse(HudLink (&links)[N], std::index_sequence<I...>) {
    (links[N - 1 - I].Unlink(), ...);
}
}

using hud_links::HudLink;

extern "C" {
    extern char g_Hud_16A2EC8E0[];
    void ShutdownHud_140963A50(void*);
    extern void* g_Hud_16A2F3A38;
    extern void* g_Hud_16A2F3A10;
    extern HudLink g_HudLinks_16A2F3888[15];
    extern HudLink g_HudLinks_16A2F3500[29];
    extern HudLink g_HudLinks_16A2EC900[1152];
}

// @decomp va=0x140965ec0 symbol=Hud_ShutdownLinks_965EC0 status=cleaned name=Hud_ShutdownLinks subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_ShutdownLinks_965EC0()
{
    ShutdownHud_140963A50(g_Hud_16A2EC8E0);
    g_Hud_16A2F3A38 = nullptr;
    g_Hud_16A2F3A10 = nullptr;
    hud_links::UnlinkReverse(g_HudLinks_16A2F3888, std::make_index_sequence<15>());
    hud_links::UnlinkReverse(g_HudLinks_16A2F3500, std::make_index_sequence<29>());

    // Only the large pool uses a counted loop. Reload prev after updating its neighbor.
    auto* end = g_HudLinks_16A2EC900 + 1152;
    size_t count = 1152;
    do {
        --end;
        --count;
        if (auto* prev = end->prev)
            prev->next = end->next;
        if (auto* next = end->next)
            next->prev = static_cast<HudLink* volatile&>(end->prev);
        end->value = nullptr;
    } while (count);
}
