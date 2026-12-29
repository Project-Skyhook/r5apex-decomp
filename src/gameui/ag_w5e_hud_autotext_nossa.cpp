// @decomp-flags /d2SSAOptimizer-
// HUD auto-text elements requiring /d2SSAOptimizer-.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5eHudAutoNossa {

struct Label;
struct LabelMethods {
    void* slots0[5];
    void (*Repaint)(Label*);                         // +0x28
    void* slots1[66];
    void (*Layout)(Label*, bool, bool);              // +0x240
    void* slots2[183];
    void (*SetHotkey)(Label*, u16);                  // +0x800
    void* slots3[15];
    u16 (*FindWide)(Label*, const wchar_t*);         // +0x880
    u16 (*FindNarrow)(Label*, const char*);          // +0x888
};

struct Localize {
    struct Table {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*); // +0x58
    }* methods;
};

struct Image;
struct Label {
    LabelMethods* methods;
    byte pad08[0x280];
    Image* text;                                     // +0x288
    byte pad290[0x69];
    bool wrap;                                       // +0x2F9
    bool currentWrap;                                // +0x2FA
    bool center;                                     // +0x2FB
    bool currentCenter;                              // +0x2FC
};

struct Entity {
    u8 pad00[0x3F0];
    s32 team;                                        // +0x3F0
};

struct Team {
    u8 pad00[0xA00];
    s32 score;                                       // +0xA00
    s32 altScore;                                    // +0xA04
    u8 padA08[12];
    s32 id;                                          // +0xA14
};

struct TeamScoreOvr {
    s32 score;
    s32 altScore;
    u8 pad[16];
}; // size 0x18

struct HudScore {
    u8 pad00[0x20];
    Label* label;
    s32 last;
};

extern "C" {
    byte __ImageBase;
    Entity* GetTopCompetitor_9709e0_han(void*);
    Team** g_teams_han;
    s32 g_teamCount_han;
    Localize* g_localize_han;
    s32 Format_47cbe0_han(char*, size_t, const char*, ...);
    void SetText_4fee10_han(Image*, const char*, const char**, s32);
}

static FORCEINLINE void UpdateOne(Label* label, const char* token, const char** args, s32 count) {
    const char* arg;
    if (count) {
        arg = *args;
    }
    SetText_4fee10_han(label->text, token, count ? &arg : nullptr, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_localize_han->methods->Find(g_localize_han, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}

static FORCEINLINE Team* FindTeam(s32 id) {
    for (s32 i = 0; i < g_teamCount_han; ++i) {
        if (g_teams_han[i]->id == id) {
            return g_teams_han[i];
        }
    }
    return nullptr;
}

} // namespace AgW5eHudAutoNossa

using namespace AgW5eHudAutoNossa;

// @decomp va=0x140970c70 size=394 status=cleaned symbol=HudAutoText_TopCompetitorScore__Update_han
extern "C" DECOMP_NOINLINE void HudAutoText_TopCompetitorScore__Update_han(HudScore* self) {
    s32 score = 0x7FFFFFFF;
    if (Entity* ply = GetTopCompetitor_9709e0_han(self)) {
        Team* team = FindTeam(ply->team);
        s64 mode = team->id;
        if (static_cast<u32>(mode) <= 3 && reinterpret_cast<const u8*>(&__ImageBase + 0x28590b18)[mode]) {
            score = reinterpret_cast<const TeamScoreOvr*>(&__ImageBase + 0x281a0f30)[mode].score;
        } else {
            score = team->score;
        }
    }
    if (self->last == score) {
        return;
    }
    self->last = score;
    if (score == 0x7FFFFFFF) {
        UpdateOne(self->label, "", nullptr, 0);
    } else {
        char text[10];
        Format_47cbe0_han(text, sizeof(text), "%d", score);
        const char* arg = text;
        UpdateOne(self->label, "#HudAutoText_TopCompetitorScore", &arg, 1);
    }
}
