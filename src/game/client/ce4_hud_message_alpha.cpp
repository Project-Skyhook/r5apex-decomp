// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateHudMessageAlpha.
// ---------------------------------------------------------------------------

namespace
{
struct TextEffect
{
    int mode;
    byte reserved[0x10];
    float fadeIn;
    float fadeOut;
    float hold;
};

struct MessageRenderer
{
    byte reservedBeforeEffect[0x458];
    TextEffect* effect;
    float elapsed;
    byte reservedBeforeCharacter[0x480 - 0x464];
    int character;
    byte reservedBeforeAlpha[0x494 - 0x484];
    int alpha;
    int flickerOpacityBits;
    float fadeOutStart;
    const char* fontName;
    int font;
    byte reservedBeforeDefaultFont[0x4d8 - 0x4ac];
    int defaultFont;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

struct Scheme
{
    struct Methods
    {
        void* reserved[3];
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* reservedBeforeLookup[5];
        int (*GetScheme)(SchemeManager*, const char*);
        void* reservedBeforeGet[3];
        Scheme* (*GetSchemeInterface)(SchemeManager*, int);
    }* methods;
};

struct FontSurface
{
    struct Methods
    {
        void* reserved[4];
        void (*SetFont)(FontSurface*, int);
    }* methods;
};
}

extern "C" RandomStream g_MessageRandom_141739BF8;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" FontSurface* g_FontSurface_14D474DF8;

// @decomp va=0x140726150 symbol=UpdateHudMessageAlpha_140726150 status=cleaned name=UpdateHudMessageAlpha subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateHudMessageAlpha_140726150(MessageRenderer* message)
{
    const TextEffect* effect = message->effect;
    switch (effect->mode)
    {
    case 0:
    case 1:
    {
        const float fadeOutStart = effect->hold + effect->fadeIn;
        const float elapsed = message->elapsed;
        message->fadeOutStart = fadeOutStart;
        if (effect->fadeIn > elapsed)
            message->alpha = static_cast<int>((effect->fadeIn - elapsed) * (1.0 / effect->fadeIn) * 255.0);
        else if (elapsed > fadeOutStart)
        {
            if (effect->fadeOut > 0.0f)
                message->alpha = static_cast<int>((elapsed - fadeOutStart) / effect->fadeOut * 255.0f);
            else
                message->alpha = 255;
        }
        else
            message->alpha = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));

        message->flickerOpacityBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        if (effect->mode == 1 && g_MessageRandom_141739BF8.methods->RandomInt(&g_MessageRandom_141739BF8, _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)), 32767) % 100 < 10)
            message->flickerOpacityBits = 0x3f800000;
        break;
    }
    case 2:
    {
        const float fadeOutStart = static_cast<float>(message->character) * effect->fadeIn + effect->hold;
        const float elapsed = message->elapsed;
        message->fadeOutStart = fadeOutStart;
        if (elapsed > fadeOutStart && effect->fadeOut > 0.0f)
            message->alpha = static_cast<int>((elapsed - fadeOutStart) / effect->fadeOut * 255.0f);
        else
            message->alpha = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        break;
    }
    }

    const char* fontName = message->fontName;
    message->font = message->defaultFont;
    if (fontName && *fontName)
    {
        auto* manager = g_SchemeManager_14D40B3A8;
        const int handle = manager->methods->GetScheme(manager, "basemodui_scheme");
        manager = g_SchemeManager_14D40B3A8;
        Scheme* scheme = manager->methods->GetSchemeInterface(manager, handle);
        if (scheme)
        {
            const int font = scheme->methods->GetFont(scheme, fontName, true);
            auto* surface = g_FontSurface_14D474DF8;
            surface->methods->SetFont(surface, font);
            message->font = font;
        }
    }
}
