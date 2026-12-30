// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* vtbl;
};
struct Studio;
struct Player
{
    byte reserved[16];
    Renderable render;
    byte gap[0x10e0 - 24];
    Studio* studio;
};
extern "C" void UpdateStudio_1407CA870(Player*);
extern "C" void SetPose_1405FA340(Player*, Studio*, int, float);
extern "C" int StudioPoseIndex(Studio*, const char*);

static DECOMP_NOINLINE int LookupPose_1405FA2B0(Player*, Studio* studio, const char* name)
{
    return StudioPoseIndex(studio, name);
}
}

// @decomp va=0x1405eccb0 symbol=SetPoseParameter_1405ECCB0 status=cleaned name=SetPoseParameter subsys=client_entities
extern "C" DECOMP_NOINLINE void SetPoseParameter_1405ECCB0(Player* self, const char* name, float weight)
{
    if (!self->studio && self->render.vtbl->GetModel(&self->render))
        UpdateStudio_1407CA870(self);
    Studio* studio = self->studio;
    if (studio)
    {
        const int index = LookupPose_1405FA2B0(self, studio, name);
        SetPose_1405FA340(self, studio, index, weight);
    }
}

namespace
{
struct NamedPlayer
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*HasName)(NamedPlayer*);
    }* vtbl;
    byte reserved[0x30];
    int index;
};
extern "C" void* g_PlayerNames_14D414740;
extern "C" const char* LookupPlayerName(void*, int);

static DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return LookupPlayerName(g_PlayerNames_14D414740, index);
}
}

// @decomp va=0x14071bd60 symbol=GetPlayerName_14071BD60 status=cleaned name=GetPlayerName subsys=client_entities
extern "C" DECOMP_NOINLINE void GetPlayerName_14071BD60(NamedPlayer* self, void*, const char** outName)
{
    if (self && self->vtbl->HasName(self))
    {
        if (g_PlayerNames_14D414740)
            *outName = PlayerName_14068DB80(self, self->index);
        else
            *outName = "";
    }
}

namespace
{
extern "C" void Sq_Error_1408DDB70(const char*, ...);
extern "C" int Snprintf_14047CBE0(char*, size_t, const char*, ...);
extern "C" char* ToLower_1411C1878(char*);
extern "C" bool CacheImage(const char*);

static DECOMP_NOINLINE bool PrecacheImage_1405BDC20(void*, const char* path)
{
    return CacheImage(path);
}
}

// @decomp va=0x1408b2800 symbol=PrecacheImage_1408B2800 status=cleaned name=PrecacheImage subsys=client_entities
extern "C" DECOMP_NOINLINE void PrecacheImage_1408B2800(const char* path)
{
    if (!path || !path[0])
    {
        Sq_Error_1408DDB70("Empty image name.\n");
        return;
    }
    if (path[0] == '.')
    {
        Sq_Error_1408DDB70("Path started with .\n");
        return;
    }
    char buf[0x100];
    Snprintf_14047CBE0(buf, sizeof(buf), "%s", path);
    if (!PrecacheImage_1405BDC20(buf, ToLower_1411C1878(buf)))
        Sq_Error_1408DDB70("Couldn't precache '%s'.\n", path);
}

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

static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}

struct CachedName
{
    const char* text;
    u64 capacity, grow, length;
};

struct CompetitorHud
{
    byte pad[32];
    Label* label;
    CachedName last;
};

extern "C" NamedPlayer* GetTopCompetitor_1409709E0();
extern "C" void AssignName_14047FA30(CachedName*, const char*, u64);
}

// @decomp va=0x140970b40 symbol=UpdateTopCompetitorName_140970B40 status=cleaned name=UpdateTopCompetitorName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateTopCompetitorName_140970B40(CompetitorHud* self)
{
    const char* argument = "";
    auto player = GetTopCompetitor_1409709E0();
    const char* text = "";
    if (player)
    {
        if (g_PlayerNames_14D414740)
            text = PlayerName_14068DB80(player, player->index);
        argument = text;
    }
    const char* previous = self->last.length ? self->last.text : "";
    if (!strcmp(previous, text))
        return;
    AssignName_14047FA30(&self->last, text, text ? strlen(text) + 1 : 0);
    Update(self->label, "#HudAutoText_TopCompetitorName", &argument, 1);
}
