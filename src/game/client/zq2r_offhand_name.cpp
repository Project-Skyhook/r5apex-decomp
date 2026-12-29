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
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
};

struct Weapon
{
    byte reserved[8];
    u32 handle;
    byte pad[0x1864];
    const char* name;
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

struct HudWeaponNameText
{
    byte reserved[0x20];
    HudLabel* label;
    u32 lastWeapon;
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
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

static FORCEINLINE Weapon* ResolveWeapon(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const EntityEntry& entry = g_EntityEntries_141F33F58[static_cast<u16>(handle)];
        if (entry.serial == (handle >> 16))
            return static_cast<Weapon*>(entry.entity);
    }
    return nullptr;
}

static FORCEINLINE void FinishLabel(HudLabel* label, const char* token)
{
    auto localize = g_Localize_14D40B388;
    auto methods = label->methods;
    const u16 textIndex = methods->SetText(label, localize->methods->Find(localize, token));
    methods->SetTextIndex(label, textIndex);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

template <unsigned Slot>
static FORCEINLINE void Update(HudWeaponNameText* text, const char* weaponToken, const char* weaponLookup)
{
    union { unsigned handle; struct { unsigned entityIndex : 16; unsigned serial : 16; }; };
    handle = *reinterpret_cast<const u32*>(&g_LocalPlayerHandle_14172E9CC);
    if (handle == 0xffffffff)
        return;
    const auto& playerEntry = g_EntityEntries_141F33F58[size_t(entityIndex)];
    if (playerEntry.serial != g_LocalPlayerHandle_14172E9CC.serial)
        return;
    auto player = static_cast<Player*>(playerEntry.entity);
    if (!player)
        return;

    union { u32 current; struct { u16 index; u16 version; }; };
    current = player->offhand[Slot];
    union { Weapon* weapon; void* entity; };
    weapon = ResolveWeapon(current);
    union { u32 previous; struct {u16 slot; u16 generation; }; };
    previous = text->lastWeapon;
    union { Weapon* last; void* prevEntity; };
    last = ResolveWeapon(previous);
    if (last == weapon)
        return;

    u64 weaponAddress;
    _addcarry_u64(0, u64(weapon), 0, &weaponAddress);
    auto activeWeapon = reinterpret_cast<Weapon*>(weaponAddress);
    text->lastWeapon = weapon ? weapon->handle : 0xffffffff;
    auto label = text->label;
    static const char titanLookup[] = "#HudAutoText_TitanNoWeaponName";
    static const char pilotLookup[] = "#HudAutoText_PilotNoWeaponName";
    if (weapon)
    {
        const char* args[] = {activeWeapon->name};
        SetText_1404FEE10(label->image, weaponToken, args, 1);
        FinishLabel(label, weaponLookup);
    }
    else
    {
        const auto playerClass = *reinterpret_cast<const int*>(player->scriptData + g_PlayerClassDataOffset_1423880E0);
        bool titan = playerClass == 1 || playerClass == 3;
        void* image = label->image;
        if (titan)
        {
            SetText_1404FEE10(image, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
            FinishLabel(label, titanLookup);
        }
        else
        {
            SetText_1404FEE10(image, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
            FinishLabel(label, pilotLookup);
        }
    }
}
}

// @decomp va=0x1409717a0 symbol=HudAutoText_UpdateOffhandName0_1409717A0 status=cleaned name=HudAutoText_OffhandWeaponName0::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandName0_1409717A0(HudWeaponNameText* text)
{
    static const char lookup[] = "#HudAutoText_OffhandWeaponName0";
    Update<0>(text, "#HudAutoText_OffhandWeaponName0", lookup);
}

// @decomp va=0x140971950 symbol=HudAutoText_UpdateOffhandName1_140971950 status=cleaned name=HudAutoText_OffhandWeaponName1::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateOffhandName1_140971950(HudWeaponNameText* text)
{
    static const char lookup[] = "#HudAutoText_OffhandWeaponName1";
    Update<1>(text, "#HudAutoText_OffhandWeaponName1", lookup);
}

