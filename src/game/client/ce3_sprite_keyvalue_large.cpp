// @decomp-ltcg
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_SpriteOriented::vfunc_29 (SetOrientedSpriteKeyValue).
// ---------------------------------------------------------------------------

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Sprite
{
    byte pad00[0x30];
    const char* model;
    byte pad38[0xa20 - 0x38];
    float frameRate;
    float frame;
    byte padA28[0x10];
    float scale;
    byte padA3C[8];
    float glowProxySize;
    float hdrColorScale;
};
extern "C" char g_ModelNames_1647CCF48;
extern "C" const char* InternSpriteModelName_14047BDA0(void*, const char*);
extern "C" double ParseSpriteNumber_1411B2F0C(const char*);
extern "C" int ParseSpriteMode_1411ADD80(const char*);
extern "C" void SetSpriteRenderMode_140622FB0(Sprite*, int);
extern "C" bool SetBaseEntityKeyValue_1407D59C0(Sprite*, const char*, const char*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x1406cc150 symbol=SetOrientedSpriteKeyValue_1406CC150 status=cleaned name=C_SpriteOriented::vfunc_29 subsys=client_entities
extern "C" bool SetOrientedSpriteKeyValue_1406CC150(Sprite* sprite, const char* key, const char* value)
{
    if (Compare_140466D30(key, "scale") == 0) {
        sprite->scale = static_cast<float>(ParseSpriteNumber_1411B2F0C(value));
        return true;
    }
    if (Compare_140466D30(key, "framerate") == 0) {
        sprite->frameRate = static_cast<float>(ParseSpriteNumber_1411B2F0C(value));
        return true;
    }
    if (Compare_140466D30(key, "GlowProxySize") == 0) {
        sprite->glowProxySize = static_cast<float>(ParseSpriteNumber_1411B2F0C(value));
        return true;
    }
    if (Compare_140466D30(key, "frame") == 0) {
        sprite->frame = static_cast<float>(ParseSpriteNumber_1411B2F0C(value));
        return true;
    }
    if (Compare_140466D30(key, "HDRColorScale") == 0) {
        sprite->hdrColorScale = static_cast<float>(ParseSpriteNumber_1411B2F0C(value));
        return true;
    }
    if (Compare_140466D30(key, "rendermode") == 0) {
        SetSpriteRenderMode_140622FB0(sprite, ParseSpriteMode_1411ADD80(value));
        return true;
    }
    if (Compare_140466D30(key, "model") == 0) {
        if (value && *value)
            sprite->model = InternSpriteModelName_14047BDA0(&g_ModelNames_1647CCF48, value);
        else
            sprite->model = nullptr;
        return true;
    }
    return SetBaseEntityKeyValue_1407D59C0(sprite, key, value);
}
