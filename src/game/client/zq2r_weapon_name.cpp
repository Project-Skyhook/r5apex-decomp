#include <intrin.h>
#include "tier0/platform.h"

namespace
{
template<class T>
static FORCEINLINE T* Address(T* p)
{
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &result);
    return reinterpret_cast<T*>(result);
}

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
        u16 (*SetTextAnsi)(HudLabel*, const char*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte pad[0x69];
    bool initialX, currentX, initialY, currentY;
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

struct Entity
{
    byte reserved[8];
    unsigned handle;
    byte reserved2[0x16f4 - 12];
    unsigned weapons[4];
    byte reserved3[0x1870 - 0x1704];
    const char* names[2];
    byte reserved4[0x2240 - 0x1880];
    byte* state;
};

struct EntitySlot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" unsigned g_PlayerHandle_14172E9CC;
extern "C" u16 g_PlayerSerial_14172E9CE;
extern "C" unsigned g_StateOffset_1423880E0;
extern "C" Entity* GetWeaponInSlot_1407CF710(Entity*, unsigned);
extern "C" const char* StringGet_14047FB40(void*);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

struct Text
{
    byte reserved[0x20];
    HudLabel* label;
    unsigned weapon, slot;
    void* format;
};

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntitySlot& slot = g_EntitySlots_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE void SetLabel(HudLabel* label, void* image, const char* token, const char** args, int count)
{
    SetText_1404FEE10(image, token, args, count);
    auto methods = label->methods;
    u16 index = *token == '#' ? methods->SetText(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token)) : methods->SetTextAnsi(label, token);
    Address(methods)->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

template<int Name>
static FORCEINLINE void UpdateName(Text* self)
{
    unsigned handle = g_PlayerHandle_14172E9CC;
    if (handle == ~0u)
        return;
    EntitySlot& playerSlot = g_EntitySlots_141F33F58[u16(handle)];
    if (playerSlot.serial != g_PlayerSerial_14172E9CE)
        return;
    Entity* player = playerSlot.entity;
    if (!player)
        return;
    Entity* weapon = GetWeaponInSlot_1407CF710(player, self->slot);
    if (!weapon)
        weapon = Resolve(player->weapons[self->slot]);
    if (Resolve(self->weapon) == weapon)
        return;
    self->weapon = weapon ? weapon->handle : ~0u;
    if (weapon)
    {
        const char* name = weapon->names[Name];
        const char* format = StringGet_14047FB40(&self->format);
        SetLabel(self->label, self->label->image, format, &name, 1);
    }
    else
    {
        unsigned offset = g_StateOffset_1423880E0;
        _ReadWriteBarrier();
        int mode = *reinterpret_cast<int*>(offset + player->state);
        bool titan = mode == 1 || mode == 3;
        HudLabel* label = self->label;
        void* image = label->image;
        _ReadBarrier();
        if (titan)
            SetLabel(label, image, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
        else
            SetLabel(label, image, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
    }
}
}

// @decomp va=0x140970e90 symbol=UpdateActiveWeaponName_140970E90 status=cleaned name=HudAutoText_ActiveWeaponName::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateActiveWeaponName_140970E90(Text* self)
{
    UpdateName<0>(self);
}

// @decomp va=0x1409710d0 symbol=UpdateActiveWeaponShortName_1409710D0 status=cleaned name=HudAutoText_ActiveWeaponShortName::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateActiveWeaponShortName_1409710D0(Text* self)
{
    UpdateName<1>(self);
}

