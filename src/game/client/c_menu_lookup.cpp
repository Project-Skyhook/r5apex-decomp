// @decomp-flags /d2SSAOptimizerCFG-
#include "game/client/menu_lookup.h"
#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct MenuPair
{
    u8 name[0x20];
    u8 value[0x20];
};

struct Menu
{
    u8 pad00[0x400];
    MenuPair pairs[32];
    int count;
};

struct PanelNode786
{
    u8 pad00[0x18];
    PanelNode786* parent;
};

struct PanelInner786
{
    u8 pad00[0xa8];
    PanelNode786* root;
};

struct PanelData786
{
    u8 pad00[0x28];
    void* result;
};

struct PanelHolder786
{
    u8 pad00[0x48];
    PanelInner786* inner;
    PanelData786* data;
};

struct PanelArg786
{
    u32 flags;
    u32 pad04;
    PanelHolder786* holder;
};

extern "C" u8 g_Sentinel786_142337A70;

}

// @decomp va=0x1407861b0 linkage=internal caller=AddMenuPair_140788D60 symbol=FindMenu_1407861B0 status=cleaned name=FindMenu subsys=client_entities
DECOMP_NOINLINE void* FindMenu_1407861B0(void* object)
{
    auto* arg = static_cast<PanelArg786*>(object);
    if (!arg || !(arg->flags & 0x408000u))
        return nullptr;
    PanelHolder786* holder = arg->holder;
    PanelData786* data = holder->data;
    if (!data)
        return nullptr;
    PanelNode786* node = holder->inner->root;
    PanelNode786* sent = reinterpret_cast<PanelNode786*>(&g_Sentinel786_142337A70);
    if (node == sent)
        goto found;
    if ((reinterpret_cast<u64>(node) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (PanelNode786* p = node->parent; p; p = p->parent)
    {
        if (p == sent)
            goto found;
    }
    return nullptr;
found:
    return data->result;
}

namespace
{
struct MenuString;
extern "C" void SetMenuStringDirect_14047FA30(MenuString*, const u8*, s64);

static FORCEINLINE void SetString(u8* target, const char* text)
{
    const s64 length = text ? static_cast<s64>(std::strlen(text) + 1) : 0;
    SetMenuStringDirect_14047FA30(reinterpret_cast<MenuString*>(target), reinterpret_cast<const u8*>(text), length);
}
}

// @decomp va=0x140788d60 symbol=AddMenuPair_140788D60 status=cleaned name=AddMenuPair subsys=client_entities
extern "C" DECOMP_NOINLINE void AddMenuPair_140788D60(PanelArg786* arg, const char* name, const char* value)
{
    auto* menu = static_cast<Menu*>(FindMenu_1407861B0(arg));
    if (!menu)
        return;
    SetString(menu->pairs[menu->count].name, name);
    SetString(menu->pairs[menu->count].value, value);
    ++menu->count;
}

namespace
{
template<typename T> FORCEINLINE const T& Field(const byte* p, size_t offset)
{
    return *reinterpret_cast<const T*>(p + offset);
}
extern "C" void UpdateToggle_1409AC890(byte*, bool);
}

// @decomp va=0x140789110 symbol=UpdateVideoResolutionStatus_140789110 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateVideoResolutionStatus_140789110(PanelArg786* arg)
{
    byte* state = static_cast<byte*>(FindMenu_1407861B0(arg));
    const auto* settings = Field<const byte*>(state, 0x3f0);
    const s64 index = Field<s32>(settings, 0x4a8);
    const bool enabled = static_cast<const volatile u32&>(Field<u32>(state + index * 20, 0x524)) * 2u < 0x4000u &&
                         static_cast<const volatile u32&>(Field<u32>(state + index * 20, 0x528)) * 2u < 0x4000u;
    const auto* mode = Field<const byte*>(state, 0x448);
    state[0x7a8] = enabled;
    const u32 shifted = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<u32>(mode, 0x460) >> 5));
    const bool suppressed = shifted & 1;
    if (!suppressed)
        UpdateToggle_1409AC890(state, enabled);
}
