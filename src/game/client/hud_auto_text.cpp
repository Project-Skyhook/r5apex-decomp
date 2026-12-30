#include "tier0/platform.h"
namespace
{
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* arg;
    if (count)
        arg = *args;
    SetText_1404FEE10(label->text, token, count ? &arg : nullptr, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Hud
{
    byte pad[32];
    Label* label;
    int slot;
    int last;
};

struct Player;
struct Entry
{
    Player* player;
    int serial;
    byte pad[20];
};
union Handle
{
    unsigned raw;
    struct { u16 index, serial; };
};
struct Weapon
{
    byte reserved[0x1334];
    int clip;
    byte pad[0x1B58 - 0x1338];
    int maximum;
};

extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" Weapon* GetWeapon_1407CF710(Player*, int);
extern "C" Weapon* GetAlternateWeapon_1407CFAB0(Player*, int);
extern "C" int GetAmmoType_140A5A6A0(Weapon*);
extern "C" int GetMagazineCount_140A5A8D0(Weapon*, int);

static FORCEINLINE Player* GetLocalPlayer()
{
    unsigned handle = local_14172E9CC.raw;
    if (handle == ~0u)
        return nullptr;
    auto& entry = entries_141F33F58[u16(handle)];
    return entry.serial == static_cast<volatile Handle&>(local_14172E9CC).serial ? entry.player : nullptr;
}

static FORCEINLINE Weapon* GetWeapon(Player* player, const Hud* self)
{
    Weapon* weapon = GetWeapon_1407CF710(player, self->slot);
    if (!weapon)
        weapon = GetAlternateWeapon_1407CFAB0(player, self->slot);
    return weapon;
}

static FORCEINLINE void SetAmmo(Hud* self, const char* token, int ammo)
{
    if (self->last == ammo)
        return;
    self->last = ammo;
    if (ammo == 0x7fffffff)
        Update(self->label, "", nullptr, 0);
    else
    {
        char text[10];
        Format_14047CBE0(text, sizeof(text), "%d", ammo);
        const char* arg = text;
        Update(self->label, token, &arg, 1);
    }
}
}

// @decomp va=0x140971310 symbol=Hud_UpdateClipAmmo_140971310 status=cleaned name=HudAutoText::UpdateClipAmmo subsys=hud_and_rui
extern "C" void Hud_UpdateClipAmmo_140971310(Hud* self)
{
    Player* player = GetLocalPlayer();
    if (!player)
        return;
    Weapon* weapon = GetWeapon(player, self);
    int ammo = 0x7fffffff;
    if (weapon)
        ammo = weapon->clip;
    SetAmmo(self, "#HudAutoText_ActiveWeaponClipAmmo", ammo);
}

// @decomp va=0x140971490 symbol=Hud_UpdateMaxAmmo_140971490 status=cleaned name=HudAutoText::UpdateMaxAmmo subsys=hud_and_rui
extern "C" void Hud_UpdateMaxAmmo_140971490(Hud* self)
{
    Player* player = GetLocalPlayer();
    if (!player)
        return;
    Weapon* weapon = GetWeapon(player, self);
    int ammo = 0x7fffffff;
    if (weapon)
        ammo = (weapon->maximum > 0 ? weapon->maximum : 0);
    SetAmmo(self, "#HudAutoText_ActiveWeaponMaxAmmo", ammo);
}

// @decomp va=0x140971610 symbol=Hud_UpdateMagazineCount_140971610 status=cleaned name=HudAutoText::UpdateMagazineCount subsys=hud_and_rui
extern "C" void Hud_UpdateMagazineCount_140971610(Hud* self)
{
    Player* player = GetLocalPlayer();
    if (!player)
        return;
    Weapon* primary = GetWeapon_1407CF710(player, self->slot);
    Weapon* weapon = primary ? primary : GetAlternateWeapon_1407CFAB0(player, self->slot);
    int ammo = weapon ? GetMagazineCount_140A5A8D0(weapon, GetAmmoType_140A5A6A0(weapon)) : 0x7fffffff;
    SetAmmo(self, "#HudAutoText_ActiveWeaponMagazineCount", ammo);
}

namespace
{
struct Text
{
    byte reserved[0x20];
    Label* label;
};
struct EngineClient
{
    struct Methods
    {
        void* slots0[113];
        int (*SearchState)(EngineClient*, int*, int*, int*);
        void* slots1[83];
        bool (*IsConnected)(EngineClient*);
    }* methods;
};
extern "C" EngineClient* g_Engine_14D415040;
}

// @decomp va=0x140972e00 symbol=Hud_MatchmakingError_140972E00 status=cleaned name=HudAutoText::UpdateMatchmakingError subsys=hud_and_rui
extern "C" void Hud_MatchmakingError_140972E00(Text* self)
{
    auto engine = g_Engine_14D415040;
    if (engine->methods->IsConnected(engine))
        return;
    engine = g_Engine_14D415040;
    int serverIndex, serverCount, error;
    int state = engine->methods->SearchState(engine, &serverIndex, &serverCount, &error);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
        Update(self->label, "", nullptr, 0);
        break;
    case 2:
    case 3:
        char text[32];
        if (error < 0)
            Format_14047CBE0(text, sizeof(text), "0x%x", error);
        else
            Format_14047CBE0(text, sizeof(text), "%i", error);
        const char* arg = text;
        Update(self->label, "#MATCHMAKING_ERRORCODE", &arg, 1);
        break;
    }
}
