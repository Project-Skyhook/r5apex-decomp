#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct HudLabel
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(HudLabel*);
        void* slots1[66];
        void (*InvalidateLayout)(HudLabel*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(HudLabel*, u16);
        void* slots3[15];
        u16 (*SetText)(HudLabel*, const wchar_t*);
        u16 (*SetTextToken)(HudLabel*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Weapon
{
    byte reserved[0x1334];
    int ammo;
};

struct Player
{
    byte reserved1[0x16dc];
    u32 offhand[2];
    byte reserved2[0xb5c];
    byte* scriptData;
};

struct EntityEntry
{
    void* entity;
    u32 serial;
    byte reserved[0x14];
};

struct EntityHandle
{
    u16 index;
    volatile u16 serial;
};

struct HudAmmoText
{
    byte reserved[0x20];
    HudLabel* label;
    int lastAmmo;
};

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" EntityHandle g_LocalPlayerHandle_14172E9CC;
extern "C" EntityEntry g_EntityEntries_141F33F58[];
extern "C" u32 g_PlayerClassDataOffset_1423880E0;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

// Keep the two formatting branches separate when inlining the label update.
extern "C" void SetPilotText_1404FEE10(void*, const char*, const char**, int);

static const char TitanToken_141497F98[] = "#HudAutoText_TitanOffhandWeaponAmmo0";
static const char PilotToken_141497F70[] = "#HudAutoText_PilotOffhandWeaponAmmo0";
static const char TitanToken_141497ED0[] = "#HudAutoText_TitanOffhandWeaponAmmo1";
static const char PilotToken_141497EA8[] = "#HudAutoText_PilotOffhandWeaponAmmo1";

template <unsigned Slot>
static FORCEINLINE void Update(HudAmmoText* text, const char* titanToken, const char* pilotToken)
{
    union
    {
        unsigned handle;
        struct { unsigned entityIndex : 16; unsigned serial : 16; };
    };
    handle = *reinterpret_cast<const u32*>(&g_LocalPlayerHandle_14172E9CC);
    if (handle == 0xffffffff)
        return;
    auto& playerEntry = g_EntityEntries_141F33F58[size_t(entityIndex)];
    if (playerEntry.serial != g_LocalPlayerHandle_14172E9CC.serial)
        return;
    auto player = static_cast<Player*>(playerEntry.entity);
    if (!player)
        return;

    constexpr int unknownAmmo = 0x7fffffff;
    int ammo;
    auto weaponHandle = player->offhand[Slot];
    if (weaponHandle == 0xffffffff)
        ammo = unknownAmmo;
    else
    {
        auto& entry = g_EntityEntries_141F33F58[static_cast<u16>(weaponHandle)];
        auto weapon = entry.serial == (weaponHandle >> 16) ? static_cast<Weapon*>(entry.entity) : nullptr;
        ammo = unknownAmmo;
        if (weapon)
            ammo = weapon->ammo;
    }
    if (text->lastAmmo == ammo)
        return;
    text->lastAmmo = ammo;

    HudLabel* label;
    union
    {
        const HudLabel::Methods* methods;
        const void* table;
    };
    u16 textIndex;
    if (ammo == unknownAmmo)
    {
        label = text->label;
        SetText_1404FEE10(label->image, "", nullptr, 0);
        auto emptyMethods = label->methods;
        textIndex = emptyMethods->SetTextToken(label, "");
        _ReadWriteBarrier();
        methods = emptyMethods;
    }
    else
    {
        char number[10];
        Format_14047CBE0(number, sizeof(number), "%d", ammo);
        const char* args[] = { number };
        unsigned offset = g_PlayerClassDataOffset_1423880E0;
        int mode = *reinterpret_cast<const int*>(offset + player->scriptData);
        bool titan = mode == 1 || mode == 3;
        label = text->label;
        void* image = label->image;
        const char* token;
        if (titan)
        {
            SetText_1404FEE10(image, titanToken, args, 1);
            _ReadWriteBarrier();
            token = Slot == 0 ? TitanToken_141497F98 : TitanToken_141497ED0;
        }
        else
        {
            SetPilotText_1404FEE10(image, pilotToken, args, 1);
            _ReadWriteBarrier();
            token = Slot == 0 ? PilotToken_141497F70 : PilotToken_141497EA8;
        }
        auto localize = g_Localize_14D40B388;
        methods = label->methods;
        textIndex = methods->SetText(label, localize->methods->Find(localize, token));
    }

    methods->SetTextIndex(label, textIndex);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}
}

// @decomp va=0x140971b00 symbol=HudAutoText_UpdateOffhandAmmo0_140971B00 status=cleaned name=HudAutoText_OffhandWeaponAmmo0::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandAmmo0_140971B00(HudAmmoText* text)
{
    Update<0>(text, "#HudAutoText_TitanOffhandWeaponAmmo0", "#HudAutoText_PilotOffhandWeaponAmmo0");
}

// @decomp va=0x140971cc0 symbol=HudAutoText_UpdateOffhandAmmo1_140971CC0 status=cleaned name=HudAutoText_OffhandWeaponAmmo1::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandAmmo1_140971CC0(HudAmmoText* text)
{
    Update<1>(text, "#HudAutoText_TitanOffhandWeaponAmmo1", "#HudAutoText_PilotOffhandWeaponAmmo1");
}


