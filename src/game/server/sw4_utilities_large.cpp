// Server util screen fade, util remove immediate, and util set model.
#include "tier0/platform.h"

namespace ServerUtilities
{
struct Entity;
struct Methods
{
    void* first;
    void (*Destroy)(Entity*, int);
    void* reserved[(0x430 - 16) / 8];
    void (*UpdateOnRemove)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte pad[0x50];
    short index;
    byte more[0x1e];
    const char* name;
    byte data[0x1b0];
    unsigned flags;
    const char* className;
};
struct Player;
struct Color { byte r, g, b, a; };
struct Fade { u16 duration, hold, flags; Color color; };
extern void SendFade_140E37D50(Fade*, Player*);

static FORCEINLINE u16 FadeTime(float seconds)
{
    int value = int(seconds * 64.0f);
    if (value < 0)
        value = 0;
    if (value > 65535)
        value = 65535;
    return u16(value);
}

static FORCEINLINE void BuildFade(Fade& fade, const Color& color, float duration, float hold, int flags)
{
    fade.duration = FadeTime(duration);
    fade.hold = FadeTime(hold);
    fade.color.r = color.r;
    fade.color.g = color.g;
    fade.color.b = color.b;
    fade.color.a = color.a;
    fade.flags = u16(flags);
}

extern int deferred_14D4ECC74;
extern void QueueRemoval_140E37010(void*);
extern void Warning_1408DDC70(const char*, ...);
struct ModelInfo;
struct ModelMethods
{
    void* reserved[2];
    int (*GetModelIndex)(ModelInfo*, const char*);
};
struct ModelInfo { ModelMethods* methods; };
extern ModelInfo* modelInfo_14D4EC360;
extern void SetModelIndex_140B61940(Entity*, int);
}
using namespace ServerUtilities;

// @decomp va=0x140e38250 symbol=UTIL_ScreenFade_140E38250 status=cleaned name=UTIL_ScreenFade subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_ScreenFade_140E38250(Player* player, const Color& color, float duration, float hold, int flags)
{
    Fade fade;
    BuildFade(fade, color, duration, hold, flags);
    if (player)
        SendFade_140E37D50(&fade, player);
}

// @decomp va=0x140e37170 symbol=UTIL_RemoveImmediate_140E37170 status=cleaned name=UTIL_RemoveImmediate subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_RemoveImmediate_140E37170(Entity* entity)
{
    if (!entity || *reinterpret_cast<byte*>(&entity->flags) & 1)
        return;
    if (deferred_14D4ECC74)
    {
        QueueRemoval_140E37010(reinterpret_cast<byte*>(entity) + 0x40);
        return;
    }
    entity->flags |= 1;
    entity->methods->UpdateOnRemove(entity);
    entity->methods->Destroy(entity, 1);
}

// @decomp va=0x140e38da0 symbol=UTIL_SetModel_140E38DA0 status=cleaned name=UTIL_SetModel subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_SetModel_140E38DA0(Entity* entity, const char* model)
{
    int index = modelInfo_14D4EC360->methods->GetModelIndex(modelInfo_14D4EC360, model);
    if (index < 0)
    {
        Warning_1408DDC70("%i/%s - %s:  UTIL_SetModel:  modelname '%s' is not precached\n",
                           entity->index != -1 ? entity->index : 0,
                           entity->className ? entity->className : "",
                           entity->name ? entity->name : "", model);
        return;
    }
    SetModelIndex_140B61940(entity, index);
}
