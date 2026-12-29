#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>

namespace {
struct SpriteProperties {
    byte pad000[8];
    uint32 handle;
    byte pad00c[0x50 - 0xc];
    byte colorR, colorG;
    byte colorB;
    byte alpha;
    byte pad054[0x441 - 0x54];
    byte renderMode;
    byte pad442[0x451 - 0x442];
    byte materialMode;
    byte pad452[0x742 - 0x452];
    uint16 renderIndex;
    byte pad744[0xa08 - 0x744];
    float parameter;
    float animation[6];
    uint32 animationMode;
    byte pada28[0xa3c - 0xa28];
    uint32 colorAnimation[4];
};
struct Animated {
    byte pad000[0x8b8];
    uint32 sprite;
};
struct Ragdoll {
    byte pad000[0x1304];
    float spriteParameter;
};
struct EntitySlot {
    SpriteProperties* entity;
    uint32 serial;
    byte pad00c[20];
};
struct RenderMetadata {
    union {
        uint32 flags;
        struct {
            byte lowFlags[3];
            byte alpha;
        };
    };
    byte pad004[12];
};
struct RenderList {
    byte pad000[0xa2c40];
    RenderMetadata nodes[65536];
};
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" RenderList g_RenderList_16434FF20;
extern "C" const byte g_BaseAnimatingType_142889A88[];
extern "C" const byte g_ClientRagdollType_1428898D0[];
extern "C" Ragdoll* DynamicCast_14119FA5C(Animated*, int, const void*, const void*, int);
extern "C" SpriteProperties* AttachRagdollGlow_14090BE80(Ragdoll*, float, bool);
extern "C" void SetSpriteRenderMode_140622FF0(SpriteProperties*, int, float, float);
extern "C" void OnSpriteChanged_140631CC0(void*, int);

static FORCEINLINE SpriteProperties* ResolveSprite(uint32 handle) {
    if (handle == uint32(-1))
        return nullptr;
    const EntitySlot& slot = g_EntitySlots_141F33F58[static_cast<uint16>(handle)];
    if (slot.serial != (handle >> 16))
        return nullptr;
    return slot.entity;
}

static FORCEINLINE void SetAlpha(SpriteProperties* sprite, RenderList* renderList, byte alpha) {
    if (sprite->alpha != alpha) {
        RenderMetadata& state = renderList->nodes[sprite->renderIndex];
        sprite->alpha = alpha;
        state.alpha = alpha;
    }
}
}

// @decomp va=0x14090bff0 symbol=CopyRagdollSprite status=cleaned name=CopyRagdollSprite subsys=client_entities
extern "C" void CopyRagdollSprite(Animated* destination, const Animated* source) {
    SpriteProperties* oldSprite = ResolveSprite(source->sprite);
    if (!oldSprite)
        return;
    Ragdoll* ragdoll = DynamicCast_14119FA5C(destination, 0, g_BaseAnimatingType_142889A88, g_ClientRagdollType_1428898D0, 0);
    if (!ragdoll)
        return;
    const float parameter = oldSprite->parameter;
    ragdoll->spriteParameter = parameter;
    SpriteProperties* newSprite = AttachRagdollGlow_14090BE80(ragdoll, parameter, false);
    if (!newSprite)
        return;
    const int mode = oldSprite->materialMode;
    const int currentMode = newSprite->materialMode;
    RenderList* renderList = &g_RenderList_16434FF20;

    if (mode != currentMode) {
        u64 scaled;
        _addcarry_u64(0, newSprite->renderIndex, newSprite->renderIndex, &scaled);
        newSprite->materialMode = static_cast<byte>(mode);
        u32& flags = *reinterpret_cast<u32*>(reinterpret_cast<byte*>(renderList->nodes) + 8 * scaled);
        flags &= ~0x1e0u;
        flags |= (mode & 0xf) << 5;
    }
    SetSpriteRenderMode_140622FF0(newSprite, oldSprite->renderMode, FLT_MAX, 0.0f);
    newSprite->colorR = 255;
    newSprite->colorG = 255;
    newSprite->colorB = 255;
    SetAlpha(newSprite, renderList, 0xff);
    SetAlpha(oldSprite, renderList, 0);
    newSprite->colorAnimation[0] = oldSprite->colorAnimation[0];
    newSprite->colorAnimation[1] = oldSprite->colorAnimation[1];
    newSprite->colorAnimation[2] = oldSprite->colorAnimation[2];
    newSprite->animationMode = oldSprite->animationMode;
    newSprite->colorAnimation[3] = oldSprite->colorAnimation[3];
    newSprite->animation[0] = oldSprite->animation[0];
    newSprite->animation[1] = oldSprite->animation[1];
    newSprite->animation[2] = oldSprite->animation[2];
    newSprite->animation[3] = oldSprite->animation[3];
    newSprite->animation[4] = oldSprite->animation[4];
    newSprite->animation[5] = oldSprite->animation[5];
    OnSpriteChanged_140631CC0(reinterpret_cast<byte*>(newSprite) + 0x18, 1);
}
