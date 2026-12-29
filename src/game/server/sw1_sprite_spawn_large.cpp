// Server CSprite sprite spawn.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerSprites
{
struct Sprite;
struct Info;
struct Angles { float x, y, z; };
struct Methods
{
    void* pad[24];
    void (*Precache)(Sprite*);
};
struct InfoMethods
{
    void* pad;
    void* (*GetModel)(Info*, int);
    void* gap[9];
    int (*GetFrameCount)(Info*, void*);
};
struct Info { InfoMethods* methods; };
struct Globals
{
    u8 pad[0x78];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Info* g_models_14D4EC360;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetMoveType_140CFA4A0(Sprite*, int, int);
extern "C" void SetModel_140B61AB0(Sprite*, const char*);
extern "C" void AddEffects_140B59DB0(Sprite*, int);
extern "C" void SetThinkTime_140B5CEC0(Sprite*, float, const char*);
extern "C" void TurnOn_140C32590(Sprite*);
extern "C" void SetLocalAngles_140D02300(Sprite*, const Angles*);
extern "C" void SetScale_140C32520(Sprite*, float);

struct Sprite
{
    Methods* methods;
    u8 pad[0x50];
    short index;
    u8 gap[14];
    const char* modelName;
    u8 pad2[0x6e];
    short modelIndex;
    u8 color[3];
    u8 alpha;
    u8 pad3[0x154];
    const char* name;
    u8 gap2[0xe8];
    u8 collision[0x238];
    Angles angles;
    u8 pad4[0x48];
    int spawnFlags;
    u8 pad5[0x564];
    float frame;
    u8 gap3[8];
    int brightness;
    float brightnessTime;
    float scale;
    float scaleTime;
    u8 gap4[4];
    float glowProxy;
    u8 gap5[8];
    float maxFrame;

    template<class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            field = value;
        }
    }
};

template<class T, class L, class H>
static inline T ClampValue(const T& value, const L& low, const H& high)
{
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}

static DECOMP_NOINLINE void SetBrightness_140C324A0(Sprite* sprite, int value, float duration)
{
    sprite->Set(sprite->brightness, value);
    sprite->Set(sprite->brightnessTime, duration);
}
}
using namespace ServerSprites;

// @decomp va=0x140c31a90 symbol=SpriteSpawn_140C31A90 status=cleaned name=CSprite::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpriteSpawn_140C31A90(Sprite* sprite)
{
    SetSolid_140B72690(sprite->collision, 0);
    SetMoveType_140CFA4A0(sprite, 0, 0);
    sprite->Set(sprite->frame, 0.0f);
    sprite->methods->Precache(sprite);
    SetModel_140B61AB0(sprite, sprite->modelName ? sprite->modelName : "");
    void* model = g_models_14D4EC360->methods->GetModel(g_models_14D4EC360, sprite->modelIndex);
    sprite->maxFrame = float(g_models_14D4EC360->methods->GetFrameCount(g_models_14D4EC360, model)) - 1.0f;
    AddEffects_140B59DB0(sprite, 0x50);
    if (sprite->glowProxy > 64.0f)
        sprite->Set(sprite->glowProxy, 64.0f);
    if (sprite->name && !(sprite->spawnFlags & 1))
    {
        AddEffects_140B59DB0(sprite, 0x20);
        SetThinkTime_140B5CEC0(sprite, -1.0f, nullptr);
    }
    else
        TurnOn_140C32590(sprite);
    if (sprite->angles.y != 0 && sprite->angles.z == 0)
    {
        Angles angles = sprite->angles;
        angles.z = angles.y;
        angles.y = 0;
        SetLocalAngles_140D02300(sprite, &angles);
    }
    float scale = sprite->scale;
    if (scale < 0 || scale > 64.0f)
        scale = ClampValue(sprite->scale, 0, 64.0f);
    SetBrightness_140C324A0(sprite, sprite->alpha, 0.0f);
    sprite->Set(sprite->scaleTime, 0.0f);
    SetScale_140C32520(sprite, scale);
}
