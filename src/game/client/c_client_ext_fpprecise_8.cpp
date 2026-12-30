// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

// --- Merged from ce4_hud_menu_state.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMenu::vfunc_6, CHudMenu::vfunc_106, and 2 more.
// ---------------------------------------------------------------------------

namespace
{
struct MenuPanel
{
    byte reserved[0x2a8];
    bool showingHint;
    byte hintPadding[0x17];
    float hintStartTime;
    byte menuPadding[0x24];
    int validSlots;
    s64 textHandle;
    bool displayed;
    int pendingSlots;
    float shutoffTime;
    int selection;
    int itemCount;
    bool waitingForMore;
};

struct MessagePanel
{
    byte reserved[0x4c0];
    bool hasMessages;
    byte messagePadding[0x37];
    int activeTitles;
};

struct ClientTime
{
    double realTime;
    double frameTime;
    float currentTime;
};

extern "C" ClientTime* g_ClientTime_14171F448;
extern "C" bool g_MenuActive_14D46CBE0;
extern "C" bool HudElement_ShouldDraw_1406F0D40(void*);
}

// @decomp va=0x140724830 symbol=HudMenu_Reset_140724830 status=cleaned name=CHudMenu::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMenu_Reset_140724830(MenuPanel* menu)
{
    g_MenuActive_14D46CBE0 = false;
    menu->selection = 0;
}

// @decomp va=0x140724850 symbol=HudMenu_UpdateHint_140724850 status=cleaned name=CHudMenu::vfunc_106 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMenu_UpdateHint_140724850(MenuPanel* menu)
{
    if (menu->showingHint && g_ClientTime_14171F448->currentTime - menu->hintStartTime > 5.0f)
        menu->showingHint = false;
}

// @decomp va=0x140724880 symbol=HudMenu_ShouldDraw_140724880 status=cleaned name=CHudMenu::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool HudMenu_ShouldDraw_140724880(MenuPanel* menu)
{
    if (!HudElement_ShouldDraw_1406F0D40(menu) || !menu->displayed)
        return false;

    if (menu->shutoffTime > 0.0f && g_ClientTime_14171F448->realTime >= menu->shutoffTime)
    {
        menu->displayed = false;
        return false;
    }

    return true;
}

// @decomp va=0x140726a00 symbol=HudMessage_ShouldDraw_140726A00 status=cleaned name=CHudMessage::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool HudMessage_ShouldDraw_140726A00(MessagePanel* panel)
{
    if (HudElement_ShouldDraw_1406F0D40(panel) && (panel->hasMessages || panel->activeTitles))
        return true;
    return false;
}
} // namespace src_u0

// --- Merged from ce4_hud_message_alpha.cpp ---
namespace src_u1 {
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
} // namespace src_u1

// --- Merged from ce4_hud_message_position_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: HudMessage_XPosition, HudMessage_YPosition.
// ---------------------------------------------------------------------------

namespace
{
struct ScreenSize { int width, height; };
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

template<bool horizontal>
static FORCEINLINE int Dimension(int& width, int& height)
{
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, width, height);
    return horizontal ? width : height;
}
}

// @decomp va=0x140725ef0 symbol=HudMessage_XPosition_140725EF0 status=cleaned name=HudMessage_XPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int HudMessage_XPosition_140725EF0(ScreenSize scratch, float x, int width, int totalWidth)
{
    int pos;
    int w1, w2, w4, h1, h2, h3, h4;
    if (x == -1)
        pos = (Dimension<true>(w1, h1) - width) / 2;
    else if (x < 0)
        pos = int((1.0 + x) * Dimension<true>(w2, h2) - totalWidth);
    else
        pos = int(x * Dimension<true>(scratch.width, h3));

    if (pos + width > Dimension<true>(w4, h4))
        return Dimension<true>(w1, w2) - width;
    return pos < 0 ? 0 : pos;
}

// @decomp va=0x140726020 symbol=HudMessage_YPosition_140726020 status=cleaned name=HudMessage_YPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int HudMessage_YPosition_140726020(ScreenSize scratch, float y, int height)
{
    int pos;
    int h1, h2, h4, w1, w2, w3, w4;
    if (y == -1)
        pos = int((Dimension<false>(w1, h1) - height) * 0.5);
    else if (y < 0)
        pos = int((1.0 + y) * Dimension<false>(w2, h2) - height);
    else
        pos = int(y * Dimension<false>(w3, scratch.width));

    if (pos + height > Dimension<false>(w4, h4))
        return Dimension<false>(h2, h1) - height;
    return pos < 0 ? 0 : pos;
}
} // namespace src_u2

// --- Merged from ce4_loading_disc_progress.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CLoadingDisc::UpdateProgressBar.
// ---------------------------------------------------------------------------

namespace
{
struct ProgressBar
{
    struct Methods
    {
        void* slots[239];
        void (*SetProgress)(ProgressBar*, float);
    }* methods;
    byte reserved0[0x27c];
    float progress;
    byte reserved1[8];
    int mode;
};

struct LoadingPanel
{
    struct Methods
    {
        void* slots[39];
        bool (*IsVisible)(LoadingPanel*);
    }* methods;
    byte reserved[0x2d0];
    ProgressBar* progressBar;
};

struct LoadingDisc
{
    void* methods;
    LoadingPanel* panel;
};
}

// @decomp va=0x14074e1a0 symbol=LoadingDisc_UpdateProgressBar_14074E1A0 status=cleaned name=CLoadingDisc::UpdateProgressBar subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadingDisc_UpdateProgressBar_14074E1A0(LoadingDisc* disc, float progress)
{
    LoadingPanel* panel = disc->panel;
    if (panel && panel->methods->IsVisible(panel))
    {
        panel = disc->panel;
        panel->progressBar->mode = 2;
        ProgressBar* bar = panel->progressBar;
        const float previous = bar->progress;
        bar->methods->SetProgress(bar, progress);
        if (panel->progressBar->progress != previous)
            return true;
    }
    return false;
}
} // namespace src_u3

// --- Merged from ce4_physics_prop_clone.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_PhysPropClientside::vfunc_261 (CreatePhysicsPropClone).
// ---------------------------------------------------------------------------

namespace
{
struct Vec
{
    float x;
    float y;
    float z;
};

struct PhysicsObject
{
    struct Methods
    {
        void* reserved[0x150 / 8];
        void (*SetVelocity)(PhysicsObject*, const Vec*, const Vec*);
    }* methods;
};

struct EntityNetwork
{
    struct Methods
    {
        void* reserved[2];
        void (*Release)(EntityNetwork*);
    }* methods;
};

struct PhysicsProp
{
    void* methods;
    unsigned handle;
    byte reservedBeforeNetwork[0x18 - 0x0c];
    EntityNetwork network;
    byte reservedBeforeModel[0x30 - 0x20];
    const char* modelName;
    byte reservedBeforeFlags[0x98 - 0x38];
    unsigned entityFlags;
    byte reservedBeforePosition[0x158 - 0x9c];
    Vec position;
    Vec angles;
    byte reservedBeforeRenderingMode[0x3e0 - 0x170];
    int renderingMode;
    byte reservedBeforeSource[0x43c - 0x3e4];
    unsigned source;
    byte reservedBeforeRenderEffect[0x4d8 - 0x440];
    int renderEffect;
    byte reservedBeforeRenderFlag[0x754 - 0x4dc];
    byte renderFlag;
    byte reservedBeforePhysics[0x778 - 0x755];
    PhysicsObject* physics;
    byte reservedBeforeSkin[0xe48 - 0x780];
    unsigned skin;
    byte reservedBeforeCollisionMode[0x1310 - 0xe4c];
    int collisionMode;
    byte reservedBeforePropFlags[0x1320 - 0x1314];
    unsigned propFlags;
    byte reservedBeforeParameters[0x1334 - 0x1324];
    unsigned parameterA;
    unsigned parameterB;
    unsigned parameterC;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*Float)(RandomStream*, float, float);
    }* methods;
};

extern "C" RandomStream g_PhysicsRandom_141739BF8;
extern "C" PhysicsProp* AllocatePhysicsProp_1407388A0();
extern "C" const char* GetModelName_1407DBD40(PhysicsProp*);
extern "C" void SetPropTransform_14061F1A0(PhysicsProp*, const Vec*, const Vec*);
extern "C" bool InitializePhysicsProp_140738D30(PhysicsProp*);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, unsigned);
}

// @decomp va=0x1407395e0 symbol=CreatePhysicsPropClone_1407395E0 status=cleaned name=C_PhysPropClientside::vfunc_261 subsys=client_entities
extern "C" DECOMP_NOINLINE void CreatePhysicsPropClone_1407395E0(PhysicsProp* parent, const Vec* velocity)
{
    auto* clone = AllocatePhysicsProp_1407388A0();
    if (!clone)
        return;

    clone->propFlags = parent->propFlags & ~8u;
    clone->parameterA = parent->parameterA;
    clone->parameterB = parent->parameterB;
    clone->parameterC = parent->parameterC;
    clone->modelName = GetModelName_1407DBD40(parent);
    SetPropTransform_14061F1A0(clone, &parent->position, &parent->angles);
    clone->source = parent->handle;
    _ReadWriteBarrier();

    if (!clone->collisionMode)
        clone->collisionMode = 3;
    if (InitializePhysicsProp_140738D30(clone))
    {
        SetPropSkin_1405F9DE0(clone, parent->skin);
        const auto mode = parent->renderingMode;
        clone->renderingMode = mode;
        if (!mode)
        {
            clone->entityFlags &= ~0x800u;
            clone->renderFlag = static_cast<byte>(mode);
            if (clone->renderEffect != mode)
                clone->renderEffect = mode;
        }

        auto* physics = clone->physics;
        if (physics)
        {
            const float fraction = g_PhysicsRandom_141739BF8.methods->Float(
                &g_PhysicsRandom_141739BF8, -0.025f, 0.025f);
            const volatile Vec& original = *velocity;
            const float x = original.x;
            const float y = original.y;
            const float z = original.z;
            const Vec adjusted = {x * fraction + x, y * fraction + y, z * fraction + z};
            physics->methods->SetVelocity(physics, &adjusted, nullptr);
            return;
        }
    }

    clone->network.methods->Release(&clone->network);
}
} // namespace src_u4

// --- Merged from ce4_player_position_proxy.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CPlayerSpeedProxy::vfunc_1, CPlayerPositionProxy::vfunc_1.
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Player
{
    struct Methods
    {
        void* slots[78];
        const Vector* (*GetPosition)(Player*, Vector*);
    }* methods;
    byte padding[0x414];
    Vector velocity;
};

struct EntitySlot
{
    Player* player;
    unsigned serial;
    byte reserved[20];
};

union PlayerHandle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

struct Material
{
    struct Methods
    {
        void* slots[122];
        void (*SetVector)(Material*, unsigned short, const Vector*);
    }* methods;
};

struct Proxy
{
    void* methods;
    Material* material;
    unsigned short variable;
    byte reserved[14];
    float scale;
};

extern "C" volatile PlayerHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void MaterialProxy_SetFloat_1406E7A50(Proxy*, float);

static FORCEINLINE Player* GetLocalPlayer()
{
    const int handle = g_LocalPlayer_14172E9CC.value;
    if (handle != -1)
    {
        const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (slot.serial == g_LocalPlayer_14172E9CC.parts.serial)
            return slot.player;
    }
    return nullptr;
}
}

// @decomp va=0x14073ae70 symbol=PlayerSpeedProxy_Bind_14073AE70 status=cleaned name=CPlayerSpeedProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerSpeedProxy_Bind_14073AE70(Proxy* proxy)
{
    Player* player = GetLocalPlayer();
    if (player)
    {
        const Vector& velocity = player->velocity;
        float y = velocity.y;
        float x = velocity.x;
        float z = velocity.z;
        y = y * y;
        x = x * x;
        z = z * z;
        const float sum = x + y + z;
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
        MaterialProxy_SetFloat_1406E7A50(proxy, speed * proxy->scale);
    }
}

// @decomp va=0x14073afa0 symbol=PlayerPositionProxy_Bind_14073AFA0 status=cleaned name=CPlayerPositionProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerPositionProxy_Bind_14073AFA0(Proxy* proxy)
{
    Player* player = GetLocalPlayer();
    if (player)
    {
        Vector position;
        const float scale = proxy->scale;
        const Vector& origin = *player->methods->GetPosition(player, &position);
        Vector result = {scale * origin.x, scale * origin.y, scale * origin.z};
        proxy->material->methods->SetVector(proxy->material, proxy->variable, &result);
    }
}
} // namespace src_u5

// --- Merged from ce4_player_proximity_proxy.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CPlayerProximityProxy::vfunc_1 (PlayerProximityProxy_Bind).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Player
{
    struct Methods
    {
        void* slots[78];
        const Vector* (*GetPosition)(Player*, Vector*);
    }* methods;
};

struct RenderEntity
{
    struct Methods
    {
        void* slots[6];
        Player* (*GetPlayer)(RenderEntity*);
    }* methods;
};

struct MaterialBind
{
    struct Methods
    {
        void* reserved;
        RenderEntity* (*GetRenderEntity)(MaterialBind*);
    }* methods;
};

struct EntitySlot
{
    Player* player;
    unsigned serial;
    byte reserved[20];
};

struct Proxy
{
    byte reserved[0x20];
    float scale;
};

extern "C" int g_LocalPlayer_14172E9CC;
extern "C" unsigned short g_LocalPlayerSerial_14172E9CE;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];

extern "C" void MaterialProxy_SetFloat_1406E7A50(Proxy*, float);

}

// @decomp va=0x14073a980 symbol=PlayerProximityProxy_Bind_14073A980 status=cleaned name=CPlayerProximityProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerProximityProxy_Bind_14073A980(Proxy* proxy, MaterialBind* binding)
{
    if (!binding)
        return;
    RenderEntity* renderEntity = binding->methods->GetRenderEntity(binding);
    Player* player = renderEntity->methods->GetPlayer(renderEntity);
    const int handle = g_LocalPlayer_14172E9CC;
    if (handle != -1)
    {
        const unsigned serial = g_LocalPlayerSerial_14172E9CE;
        const EntitySlot& slot = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (slot.serial == serial)
        {
            Player* local = slot.player;
            if (local)
            {
                Vector origins[2];
                const Vector& localOrigin = *local->methods->GetPosition(local, &origins[0]);
                const Vector& playerOrigin = *player->methods->GetPosition(player, &origins[1]);
                const float x = playerOrigin.x - localOrigin.x;
                const float y = playerOrigin.y - localOrigin.y;
                const float z = playerOrigin.z - localOrigin.z;
                const float distanceSquared = y * y + x * x + z * z;
                const float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distanceSquared)));
                MaterialProxy_SetFloat_1406E7A50(proxy, distance * proxy->scale);
            }
        }
    }
}
} // namespace src_u6

// --- Merged from ce4_script_screen_blur.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_SetBlurAmount.
// ---------------------------------------------------------------------------

namespace
{
struct BlurMode
{
    int active;
    int interpolation;
};

struct ClientGlobals
{
    byte reserved[0x10];
    float time;
};

extern "C" int g_BlurEasing_16859AC30;
extern "C" BlurMode g_BlurMode_16859AC34;
extern "C" float g_BlurDuration_16859AC3C;
extern "C" float g_BlurInitialAmount_16859AC40;
extern "C" float g_BlurTargetChange_16859AC44;
extern "C" float g_BlurAmount_14D4152B8;
extern "C" float g_BlurStart_14D474E04;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" void Script_Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140771c60 symbol=Script_SetBlurAmount_140771C60 status=cleaned name=Script_SetBlurAmount subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetBlurAmount_140771C60(float amount, float duration, int easing)
{
    if (0.0f > amount || amount > 1.0f)
    {
        Script_Error_1408DDB70("Blur amount must be between 0 and 1. Value is %f\n", double(amount));
        return;
    }

    const float initialAmount = g_BlurAmount_14D4152B8;
    const ClientGlobals* globals = g_ClientGlobals_14171F448;
    g_BlurInitialAmount_16859AC40 = initialAmount;
    g_BlurDuration_16859AC3C = duration;
    g_BlurMode_16859AC34.active = 1;
    g_BlurMode_16859AC34.interpolation = 0;
    g_BlurEasing_16859AC30 = easing;
    g_BlurTargetChange_16859AC44 = amount - initialAmount;
    g_BlurStart_14D474E04 = globals->time;
}
} // namespace src_u7

// --- Merged from ce4_view_beams_create.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_18, CViewRenderBeams::vfunc_20, and 5 more.
// ---------------------------------------------------------------------------

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntityRender
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(EntityRender*);
    }* methods;
};

struct EntityRef
{
    byte reserved[8];
    unsigned handle;
    EntityRender renderable;
};

struct BeamInfo
{
    int type;
    EntityRef* entity;
    int attachment;
    EntityRef* endEntity;
    int endAttachment;
    Vec3 start, end;
    int modelIndex;
    const char* modelName;
    int haloIndex;
    const char* haloName;
    float haloScale;
    float life;
    byte reserved2[0x14];
    float speed;
    int frame;
    float frameRate;
    Vec3 color;
    byte reserved3[8];
    unsigned flags;
    Vec3 center;
    float startRadius;
    float endRadius;
};

struct Beam
{
    byte reserved0[0x50];
    int type;
    unsigned flags;
    byte reserved1[0x1c];
    Vec3 center;
    byte reserved5[0x80];
    Vec3 color;
    byte reserved2[8];
    float frameRate;
    float frame;
    byte reserved3[4];
    unsigned start;
    unsigned end;
    byte reserved4[0x20];
    int attachment;
    int endAttachment;
    byte reserved6[0x240];
    float startRadius;
    float endRadius;
};

struct ModelInfo
{
    struct Methods
    {
        void* slots[2];
        int (*LookupModelIndex)(ModelInfo*, const char*);
    }* methods;
};

struct ViewRenderBeams;
extern "C" const Vec3 g_VectorZero_167215060;
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" unsigned ViewRenderBeams_IsVisible_14076A490(ViewRenderBeams*, const Vec3*, const Vec3*);
extern "C" Beam* ViewRenderBeams_CreateBeam_14076A5E0(ViewRenderBeams*, BeamInfo*);
extern "C" void ViewRenderBeams_UpdateBeam_14076BAC0(unsigned, Beam*, float, unsigned);
static FORCEINLINE unsigned ApplyFrameInfo(Beam* beam, const BeamInfo* info)
{
    beam->frame = float(info->frame);
    beam->frameRate = info->frameRate;
    unsigned flags = info->flags | beam->flags;
    beam->flags = flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    if (info->life == 0.0f)
        beam->flags = flags |= 0x4000u;
    return flags;
}
}

// @decomp va=0x14076b1e0 symbol=ViewRenderBeams_CreateCustom_14076B1E0 status=cleaned name=CViewRenderBeams::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateCustom_14076B1E0(ViewRenderBeams* renderer, BeamInfo* info)
{
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = info->type;
    ApplyFrameInfo(beam, info);
    return beam;
}

// @decomp va=0x14076b3a0 symbol=ViewRenderBeams_CreateFollow_14076B3A0 status=cleaned name=CViewRenderBeams::vfunc_20 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateFollow_14076B3A0(ViewRenderBeams* renderer, BeamInfo* info)
{
    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    info->speed = 1.0f;

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 4;
    beam->flags = 1;
    const unsigned handle = info->entity ? info->entity->handle : ~0u;
    beam->start = handle;
    beam->attachment = info->attachment;
    info->frameRate = 1.0f;
    info->frame = 0;
    beam->frame = 0.0f;
    beam->frameRate = info->frameRate;
    beam->flags |= info->flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    ViewRenderBeams_UpdateBeam_14076BAC0(handle, beam, 0.0f, 0);

    return beam;
}

// @decomp va=0x14076afb0 symbol=ViewRenderBeams_CreatePoints_14076AFB0 status=cleaned name=CViewRenderBeams::vfunc_12 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreatePoints_14076AFB0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f && !ViewRenderBeams_IsVisible_14076A490(renderer, &info->start, &info->end))
        return nullptr;
    if (info->modelName && info->modelIndex == -1)
        info->modelIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->modelName);
    if (info->haloName && info->haloIndex == -1)
        info->haloIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->haloName);

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    ApplyFrameInfo(beam, info);
    return beam;
}
// @decomp va=0x14076a8d0 symbol=ViewRenderBeams_CreateEntities_14076A8D0 status=cleaned name=CViewRenderBeams::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntities_14076A8D0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (!start || !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (!end || !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = info->type < 0 ? 0 : info->type;
    beam->flags = 3;
    beam->start = info->entity ? info->entity->handle : ~0u;
    beam->attachment = info->attachment;
    beam->end = info->endEntity ? info->endEntity->handle : ~0u;
    beam->endAttachment = info->endAttachment;
    _ReadWriteBarrier();
    const unsigned flags = ApplyFrameInfo(beam, info);
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}
// @decomp va=0x14076b5c0 symbol=ViewRenderBeams_CreateRingPoint_14076B5C0 status=cleaned name=CViewRenderBeams::vfunc_16 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateRingPoint_14076B5C0(ViewRenderBeams* renderer, BeamInfo* info)
{
    info->start.x = info->center.x;
    info->start.y = info->center.y;
    info->start.z = info->center.z;
    _ReadWriteBarrier();
    info->end.x = info->center.x;
    info->end.y = info->center.y;
    info->end.z = info->center.z;

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;
    beam->type = 7;
    beam->startRadius = info->startRadius;
    beam->endRadius = info->endRadius;
    beam->center.x = info->center.x;
    beam->center.y = info->center.y;
    beam->center.z = info->center.z;
    ApplyFrameInfo(beam, info);
    return beam;
}
// @decomp va=0x14076aca0 symbol=ViewRenderBeams_CreateEntityPoints_14076ACA0 status=cleaned name=CViewRenderBeams::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntityPoints_14076ACA0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (start && !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (end && !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    if (info->modelName && info->modelIndex == -1)
        info->modelIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->modelName);
    if (info->haloName && info->haloIndex == -1)
        info->haloIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->haloName);

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 0;
    beam->flags = 0;
    const unsigned invalid = ~0u;
    const volatile Vec3& origin = g_VectorZero_167215060;
    if (info->entity)
    {
        beam->flags = 1;
        beam->start = info->entity ? info->entity->handle : invalid;
        beam->attachment = info->attachment;
        info->start.x = origin.x;
        info->start.y = origin.y;
        info->start.z = origin.z;
    }
    if (info->endEntity)
    {
        beam->flags |= 2;
        beam->end = info->endEntity ? info->endEntity->handle : invalid;
        beam->endAttachment = info->endAttachment;
        info->end.x = origin.x;
        info->end.y = origin.y;
        info->end.z = origin.z;
    }

    beam->frame = float(info->frame);
    beam->frameRate = info->frameRate;
    unsigned flags = info->flags | beam->flags;
    beam->flags = flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    if (info->life == 0.0f)
        beam->flags = flags |= 0x4000u;
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}

// @decomp va=0x14076b860 symbol=ViewRenderBeams_CreateEntityRing_14076B860 status=cleaned name=CViewRenderBeams::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntityRing_14076B860(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (!start || !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (!end || !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 5;
    beam->flags = 3;
    beam->start = info->entity ? info->entity->handle : ~0u;
    beam->attachment = info->attachment;
    beam->end = info->endEntity ? info->endEntity->handle : ~0u;
    beam->endAttachment = info->endAttachment;
    _ReadWriteBarrier();
    const unsigned flags = ApplyFrameInfo(beam, info);
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}
} // namespace src_u8

// --- Merged from ce4_view_beams_legacy.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_7, CViewRenderBeams::vfunc_13.
// ---------------------------------------------------------------------------

namespace
{
struct Entity;
struct EntitySlot
{
    struct Networkable
    {
        struct Methods
        {
            void* slots[6];
            Entity* (*GetBaseEntity)(Networkable*);
        }* methods;
    };

    void* entity;
    Networkable* networkable;
    byte reserved[0x10];
};

struct Vec3
{
    float x, y, z;
};

struct BeamInfo
{
    int type;
    Entity* startEntity;
    int startAttachment;
    Entity* endEntity;
    int endAttachment;
    Vec3 start;
    Vec3 end;
    int modelIndex;
    const char* modelName;
    int haloIndex;
    const char* haloName;
    float haloScale;
    float life;
    float width;
    float endWidth;
    float fadeLength;
    float amplitude;
    float brightness;
    float speed;
    int startFrame;
    float frameRate;
    Vec3 color;
    bool renderable;
    int segments;
    unsigned flags;
    Vec3 center;
    float startRadius;
    float endRadius;
};

struct Beam;
struct ViewRenderBeams
{
    struct Methods
    {
        void* prefix[8];
        Beam* (*CreateEntities)(ViewRenderBeams*, BeamInfo*);
        void* slots[5];
        Beam* (*CreateRing)(ViewRenderBeams*, BeamInfo*);
        void* slots15[5];
        Beam* (*CreateFollow)(ViewRenderBeams*, BeamInfo*);
    }* methods;
};

extern "C" EntitySlot g_EntitySlots_141F33F50[];

static FORCEINLINE Entity* GetEntity(int index)
{
    auto* networkable = g_EntitySlots_141F33F50[index & 0xfff].networkable;
    return networkable ? networkable->methods->GetBaseEntity(networkable) : nullptr;
}
}

// @decomp va=0x14076a730 symbol=ViewRenderBeams_CreateLegacyEntities_14076A730 status=cleaned name=CViewRenderBeams::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateLegacyEntities_14076A730(ViewRenderBeams* renderer,
    int start, int end, int modelIndex, int haloIndex, float haloScale, float life, float width,
    float endWidth, float fadeLength, float amplitude, float brightness, float speed, int frame,
    float frameRate, float r, float g, float b, int type)
{
    BeamInfo info;
    info.segments = -1;
    info.type = type;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    info.startEntity = GetEntity(start);
    info.startAttachment = (start >> 12) & 0xf;
    info.endEntity = GetEntity(end);
    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    info.endAttachment = (end >> 12) & 0xf;
    info.modelIndex = modelIndex;
    return renderer->methods->CreateEntities(renderer, &info);
}

// @decomp va=0x14076b270 symbol=ViewRenderBeams_CreateLegacyFollow_14076B270 status=cleaned name=CViewRenderBeams::vfunc_19 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateLegacyFollow_14076B270(ViewRenderBeams* renderer,
    int start, int modelIndex, int haloIndex, float haloScale, float life, float width,
    float endWidth, float fadeLength, float r, float g, float b, float brightness)
{
    BeamInfo info;
    info.segments = -1;
    info.type = 0;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    info.startEntity = GetEntity(start);
    info.startAttachment = (start >> 12) & 0xf;
    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.brightness = brightness;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    info.modelIndex = modelIndex;
    info.haloIndex = haloIndex;
    info.amplitude = life;
    return renderer->methods->CreateFollow(renderer, &info);
}

// @decomp va=0x14076b6c0 symbol=ViewRenderBeams_CreateLegacyRing_14076B6C0 status=cleaned name=CViewRenderBeams::vfunc_13 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateLegacyRing_14076B6C0(ViewRenderBeams* renderer,
    int start, int end, int modelIndex, int haloIndex, float haloScale, float life, float width,
    float endWidth, float fadeLength, float amplitude, float brightness, float speed, int frame,
    float frameRate, float r, float g, float b, unsigned flags)
{
    BeamInfo info;
    info.segments = -1;
    info.type = 0;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    info.startEntity = GetEntity(start);
    info.startAttachment = (start >> 12) & 0xf;
    info.endEntity = GetEntity(end);
    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.flags = flags;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    info.endAttachment = (end >> 12) & 0xf;
    info.modelIndex = modelIndex;
    return renderer->methods->CreateRing(renderer, &info);
}
} // namespace src_u9

// --- Merged from ce4_view_shake.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ViewEffects_GetLongestShake.
// ---------------------------------------------------------------------------

namespace
{
struct Shake
{
    byte reserved0[8];
    float duration;
    byte reserved1[0x30];
};

struct ViewEffects
{
    byte reserved0[0x30];
    Shake activeShakes[16];
    intptr_t shakeCount;
};
}

// @decomp va=0x140770350 symbol=ViewEffects_GetLongestShake_140770350 status=cleaned name=ViewEffects_GetLongestShake subsys=client_entities
extern "C" DECOMP_NOINLINE Shake* ViewEffects_GetLongestShake_140770350(ViewEffects* effects)
{
    const intptr_t count = effects->shakeCount;
    if (!count)
        return nullptr;
    Shake* longest = effects->activeShakes;
    for (int i = 0; i < count; ++i)
    {
        Shake* current = &effects->activeShakes[i];
        if (current->duration > longest->duration)
            longest = current;
    }
    return longest;
}
} // namespace src_u10

// --- Merged from ce4_weapon_charge_material_proxy.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: WeaponChargeFractionProxy::vfunc_1 (BindWeaponChargeMaterialProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Entity;
struct Proxy;
struct Networkable;
struct Source;
struct ChargeState
{
    byte paddingBeforeFraction[0x1d34];
    float chargeFraction;
    byte paddingBeforeChargeTime[0x1de8 - 0x1d38];
    float chargeTime;
    byte paddingBeforeEnabled[0x1df5 - 0x1dec];
    bool enabled;
};

struct Networkable
{
    struct Methods
    {
        void* reserved[0x30 / 8];
        Entity* (*GetEntity)(Networkable*);
    }* methods;
};

struct Source
{
    struct Methods
    {
        void* reserved;
        Networkable* (*GetNetworkable)(Source*);
    }* methods;
};

extern "C" ChargeState* GetChargeState_14073CC10(Entity*);
extern "C" float ReadChargeFraction_140A50850(ChargeState*);
extern "C" void SetValue_1406E7A50(Proxy*, float);

FORCEINLINE bool HasCharge(const ChargeState* state, float fraction)
{
    return fraction != 0.0f || (state->chargeTime > 0.0f && state->enabled);
}

FORCEINLINE float CosineEase(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}

}

// @decomp va=0x14073cd40 symbol=BindWeaponChargeMaterialProxy_14073CD40 status=cleaned name=WeaponChargeFractionProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindWeaponChargeMaterialProxy_14073CD40(Proxy* proxy, Source* source)
{
    if (!source)
        return;

    auto* networkable = source->methods->GetNetworkable(source);
    auto* state = GetChargeState_14073CC10(networkable->methods->GetEntity(networkable));
    if (!state)
        return SetValue_1406E7A50(proxy, 0.0f);

    const float current = state->chargeFraction;
    if (!HasCharge(state, current))
        return;

    float fraction = 0.0f;
    if (HasCharge(state, current))
    {
        const auto charge = _mm_set_ss(ReadChargeFraction_140A50850(state));
        fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(charge, _mm_setzero_ps()), _mm_set_ss(1.0f)));
    }

    SetValue_1406E7A50(proxy, CosineEase(fraction));
}
} // namespace src_u11
