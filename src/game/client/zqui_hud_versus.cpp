// @decomp-ltcg
#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"

namespace {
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
    const char* values[] = {args[0], args[1]};
    SetText_1404FEE10(label->text, token, values, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Hud {
    byte pad[32];
    Label* label;
    int last, enemy;
    bool alternate;
};
struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Team {
    byte pad[0xa00];
    int score, alternate;
    byte unused[12];
    int id;
};
struct Scores {
    int score, alternate;
    byte unused[16];
};
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" Team** teams_16447CB18;
extern "C" int count_16447CB30;
extern "C" byte __ImageBase;
extern "C" void Warn_140464C60(const char*, ...);
static DECOMP_NOINLINE s32 GetOverrideVal0_1406CE200(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[mode].score;
    return *reinterpret_cast<s32*>(self + 0xa00);
}

static DECOMP_NOINLINE s32 GetOverrideVal1_1406CE230(u8* self)
{
    s64 mode = *reinterpret_cast<s32*>(self + 0xa14);
    if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode])
        return reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[mode].alternate;
    return *reinterpret_cast<s32*>(self + 0xa04);
}

static FORCEINLINE Team* Find(int id)
{
    for (int i = 0; i < count_16447CB30; ++i)
        if (teams_16447CB18[i]->id == id)
            return teams_16447CB18[i];
    return nullptr;
}
}

// @decomp va=0x140970730 symbol=Hud_Friendly_140970730 status=cleaned name=HudAutoText::UpdateFriendlyVsEnemyTeamScore subsys=hud_and_rui
extern "C" void Hud_Friendly_140970730(Hud* self)
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return;
    int localTeam = entry.player->team;
    int enemy = 0x7fffffff;
    int score = 0x7fffffff;

    if (auto team = Find(localTeam))
    {
        int id = team->id;
        int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
        if (self->alternate)
            score = unsigned(id) <= 3 && (&__ImageBase + 0x28590b18)[slot] ? reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[slot].alternate : team->alternate;
        else
            score = unsigned(id) <= 3 && (&__ImageBase + 0x28590b18)[slot] ? reinterpret_cast<const Scores*>(&__ImageBase + 0x281a0f30)[slot].score : team->score;
    }
    int enemyTeam;
    if (localTeam == 2)
        enemyTeam = 3;
    else if (localTeam == 3)
        enemyTeam = 2;
    else
    {
        Warn_140464C60("%s called for team #%d. Can only handle #%d and #%d.\n", "GetBinaryEnemyTeam", localTeam, 2, 3);
        return;
    }
    if (auto team = Find(enemyTeam))
        enemy = self->alternate ? GetOverrideVal1_1406CE230((u8*)team) : GetOverrideVal0_1406CE200((u8*)team);
    if (self->last == score && self->enemy == enemy)
        return;
    self->last = score;
    self->enemy = enemy;
    char text[10], other[10];
    if (score == 0x7fffffff)
        text[0] = 0;
    else
        Format_14047CBE0(text, sizeof(text), "%d", score);
    if (enemy == 0x7fffffff)
        other[0] = 0;
    else
        Format_14047CBE0(other, sizeof(other), "%d", enemy);
    const char* args[] = { text, other };
    Update(self->label, "#HudAutoText_FriendlyVsEnemyTeamScore", args, 2);
}
