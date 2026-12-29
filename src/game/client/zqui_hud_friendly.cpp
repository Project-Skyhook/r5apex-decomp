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
struct Hud {
    byte pad[32];
    Label* label;
    int last;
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
extern "C" bool active_168590B18[];
extern "C" Scores scores_1681A0F30[];
static FORCEINLINE Team* Find(int id)
{
    for (int i = 0; i < count_16447CB30; ++i)
        if (teams_16447CB18[i]->id == id)
            return teams_16447CB18[i];
    return nullptr;
}
}

// @decomp va=0x140970360 symbol=Hud_Friendly_140970360 status=cleaned name=HudAutoText::UpdateFriendlyTeamScore subsys=hud_and_rui
extern "C" void Hud_Friendly_140970360(Hud* self)
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return;
    int localTeam = entry.player->team;
    int score = 0x7fffffff;
    _ReadWriteBarrier();
    if (auto team = Find(localTeam))
    {
        int id = team->id;
        int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
        if (self->alternate)
            score = unsigned(id) <= 3 && active_168590B18[slot] ? scores_1681A0F30[slot].alternate : team->alternate;
        else
            score = unsigned(id) <= 3 && active_168590B18[slot] ? scores_1681A0F30[slot].score : team->score;
    }
    if (self->last == score)
        return;
    self->last = score;
    if (score == 0x7fffffff)
        Update(self->label, "", nullptr, 0);
    else
    {
        char text[10];
        Format_14047CBE0(text, sizeof(text), "%d", score);
        const char* arg = text;
        Update(self->label, "#HudAutoText_FriendlyTeamScore", &arg, 1);
    }
}
