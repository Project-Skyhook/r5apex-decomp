// @decomp-flags /O1
#include "tier0/index_bits.h"
#include <cstddef>
#include "game/client/local_player_handle.h"

namespace
{
struct HudElement;
struct HudMethods {
    void* reserved[13];
    int (*Priority)(HudElement*);
};
struct HudContext {
    char reserved[0xa4];
    bool visible;
};
struct HudElement {
    HudMethods* methods;
    char pad08[4];
    int hideBits;
    char pad10[0x18];
    const unsigned* categories;
    char pad30[0x10];
    int categoryCount;
    char pad44[4];
    HudContext* context;
};
struct Player {
    char pad00[0x3e0];
    int health;
    char pad3e4[0x1a40 - 0x3e4];
    int hideBits;
    char pad1a44[0x3ad8 - 0x1a44];
    unsigned char status;
};
struct HudSettings {
    char pad00[0x6c];
    int hideBits;
};
struct ClientMode {
    struct Methods {
        void* pad00[0x818 / 8];
        bool (*SuppressHud)(ClientMode*);
    }* methods;
};
struct Category {
    bool blocked;
    HudElement** items;
    char pad10[0x10];
    int itemCount;
};
struct CategoryEntry {
    char pad00[0x10];
    Category* category;
};
struct CategoryTree {
    void* pad00;
    CategoryEntry* entries;
};
extern "C" HudSettings* g_HudSettings_1422D5568;
extern "C" ClientMode* g_ClientMode_14D415040;
extern "C" CategoryTree g_HudCategories_1422CAE80;
extern "C" uint16_t FindHudCategory_140709420(CategoryTree*, const unsigned*);
}

// @decomp va=0x1406f0d40 symbol=HudElementShouldDraw_1406F0D40 status=cleaned name=CHudElement::ShouldDraw subsys=client_entities
extern "C" bool HudElementShouldDraw_1406F0D40(HudElement* hud)
{
    bool draw;
    {
        auto* context = hud->context;
        if (!context)
            goto hidden;
        const int elementBits = hud->hideBits;
        if (!context->visible)
            goto hidden;

        const volatile auto& camera = ClientHandles::g_LocalPlayer_14172E9CC;
        const u32 handle = camera.value;
        if (handle == 0xffffffff)
            goto hidden;
        const auto& slot = ClientHandles::g_ClientEntList_141F33F58[static_cast<u16>(handle)];
        if (slot.serial != camera.fields.serial)
            goto hidden;
        auto* actor = reinterpret_cast<Player*>(slot.entity);
        if (!actor)
            goto hidden;

        const int globalBits = g_HudSettings_1422D5568->hideBits;
        const int playerBits = actor->hideBits;
        const int hideBits = globalBits == 0 ? playerBits : globalBits;
        if (hideBits & 2)
            goto hidden;
        auto* clientMode = g_ClientMode_14D415040;
        if (clientMode->methods->SuppressHud(clientMode))
            goto hidden;
        if ((elementBits & 0x20) && (actor->status & 1))
            goto hidden;
        if ((elementBits & 8) && actor->health <= 0)
            goto hidden;
        if (elementBits & hideBits)
            goto hidden;

        const ptrdiff_t count = hud->categoryCount;
        draw = true;
        if (count > 0)
        {
            ptrdiff_t i = 0;
            do
            {
                const unsigned category = hud->categories[i];
                unsigned keyCopy = category;
                unsigned key = category;
                if (FindHudCategory_140709420(&g_HudCategories_1422CAE80, &key) == 0xffff)
                    goto nextCategory;
                {
                    const unsigned index = IndexOps::ThroughCarry<unsigned>(
                        FindHudCategory_140709420(&g_HudCategories_1422CAE80, &keyCopy));
                    const Category* item = g_HudCategories_1422CAE80.entries[index].category;
                    if (!item)
                        goto nextCategory;
                    if (item->blocked)
                        return false;
                    if (item->itemCount)
                    {
                        auto* element = item->items[0];
                        if (element != hud)
                        {
                            const int otherPriority = element->methods->Priority(element);
                            if (otherPriority > hud->methods->Priority(hud))
                                return false;
                        }
                    }
                }
            nextCategory:
                ++i;
            } while (i < count);
        }
        goto done;
    }

hidden:
    draw = false;
done:
    return draw;
}
