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

struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Text
{
    byte reserved[0x20];
    HudLabel* label;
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
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void SetText_1404FEE10(void*, const char*, const char**, int);

static FORCEINLINE void FinishLabel(HudLabel* label, const char* token)
{
    auto localize = g_Localize_14D40B388;
    auto methods = label->methods;
    const u16 index = methods->SetText(label, localize->methods->Find(localize, token));
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

}

// @decomp va=0x140972bc0 symbol=HudAutoText_UpdateMatchmakingSearch_140972BC0 status=cleaned name=HudAutoText_MatchmakingEmptyServerSearchState::Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAutoText_UpdateMatchmakingSearch_140972BC0(Text* text)
{
    auto engine = g_Engine_14D415040;
    if (engine->methods->IsConnected(engine))
        return;
    engine = g_Engine_14D415040;
    int serverIndex, serverCount, unavailable;
    const int state = engine->methods->SearchState(engine, &serverIndex, &serverCount, &unavailable);
    HudLabel* label;

    static const char inactive[] = "#MATCHMAKING_SEARCHINACTIVE";
    static const char noServers[] = "#MATCHMAKING_NOSERVERS";
    static const char serverError[] = "#MATCHMAKING_SERVERERROR";
    static const char localError[] = "#MATCHMAKING_LOCALERROR";
    static const char gettingList[] = "#MATCHMAKING_GETTINGLIST";
    static const char connecting[] = "#MATCHMAKING_CONNECTING";
    switch (state)
    {
        case 0:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_SEARCHINACTIVE", nullptr, 0);
            return FinishLabel(label, inactive);
        case 1:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_NOSERVERS", nullptr, 0);
            return FinishLabel(label, noServers);
        case 2:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_SERVERERROR", nullptr, 0);
            return FinishLabel(label, serverError);
        case 3:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_LOCALERROR", nullptr, 0);
            return FinishLabel(label, localError);
        case 4:
            label = text->label;
            SetText_1404FEE10(label->image, "#MATCHMAKING_GETTINGLIST", nullptr, 0);
            return FinishLabel(label, gettingList);
        case 5:
        {
            char current[32], total[32];
            Format_14047CBE0(current, sizeof(current), "%i", serverIndex + 1);
            Format_14047CBE0(total, sizeof(total), "%i", serverCount);
            label = text->label;
            const char* params[2];
            params[0] = current;
            *static_cast<const char* volatile*>(&params[1]) = total;
            SetText_1404FEE10(label->image, "#MATCHMAKING_CONNECTING",
                reinterpret_cast<const char**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(params)))), 2);
            return FinishLabel(label, connecting);
        }
        default:
            return;
    }
}
