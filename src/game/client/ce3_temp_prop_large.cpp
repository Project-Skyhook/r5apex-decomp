#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CTempEnts::vfunc_11 (SpawnTemporaryProp).
// ---------------------------------------------------------------------------

namespace {
struct PhysicsProp;
struct Vec3 { float x, y, z; };
struct PropMethods {
    void* pad000[0x2e8 / 8];
    bool (*InitializeModel)(PhysicsProp*, const char*, int);
    void* pad2f0[(0x328 - 0x2f0) / 8];
    void (*OnColorChanged)(PhysicsProp*);
    void* pad330[(0x820 - 0x330) / 8];
    void (*NotifyCreated)(PhysicsProp*);
};
struct Renderable {
    struct Methods {
        void* pad00[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Networkable {
    struct Methods {
        void* pad00[2];
        void (*Release)(Networkable*);
    }* methods;
};
struct PhysicsObject {
    struct Methods {
        void* pad00[0x150 / 8];
        void (*SetVelocity)(PhysicsObject*, const Vec3*, const Vec3*);
    }* methods;
};
struct StudioData {
    char pad00[0xf0];
    int groupOffset;
};
struct StudioHeader {
    void* pad00;
    StudioData* data;
};
struct PhysicsProp {
    PropMethods* methods;
    void* pad08;
    Renderable renderable;
    Networkable networkable;
    char pad20[0x3e0 - 0x20];
    int health;
    char pad3e4[8];
    unsigned color;
    char pad3f0[0x4d8 - 0x3f0];
    int moveType;
    char pad4dc[0x778 - 0x4dc];
    PhysicsObject* physics;
    char pad780[0x10e0 - 0x780];
    StudioHeader* studioHeader;
    char pad10e8[0x1310 - 0x10e8];
    int collisionMode;
};
static_assert(offsetof(PhysicsProp, moveType) == 0x4d8, "");
static_assert(offsetof(PhysicsProp, studioHeader) == 0x10e0, "");
static_assert(offsetof(PhysicsProp, collisionMode) == 0x1310, "");

struct ModelInfo {
    struct Methods {
        void* pad00;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct RandomStream {
    struct Methods {
        void* pad00[3];
        int (*Int)(RandomStream*, int, int);
    }* methods;
};
extern "C" RandomStream g_PhysicsRandom_141739BF8;
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" PhysicsProp* AllocatePhysicsProp_1407388A0();
extern "C" const char* GetModelName_1407DBD40(PhysicsProp*);
extern "C" void SetPropModel_1407DBE00(PhysicsProp*, int);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, int);
extern "C" void SetPropOrigin_14061E9A0(PhysicsProp*, const Vec3*);
extern "C" void SetPropAngles_14061ECA0(PhysicsProp*, const Vec3*);
extern "C" void SetPropVelocity_14061EF30(PhysicsProp*, const Vec3*);
extern "C" void StartProp_140739060(PhysicsProp*);
extern "C" bool InitializePhysicsProp_140738D30(PhysicsProp*);
extern "C" void InitStudioHeader_1407CA870(PhysicsProp*);
extern "C" void SetPropBodygroup_1407CAC60(PhysicsProp*, int, int);
}

// @decomp va=0x1406d59f0 symbol=SpawnTemporaryProp_1406D59F0 status=cleaned name=CTempEnts::vfunc_11 subsys=client_entities
extern "C" void SpawnTemporaryProp_1406D59F0(void*, int modelIndex, int skin, const Vec3* position,
    const Vec3* angles, const Vec3* velocity, unsigned flags, unsigned color)
{
    auto* prop = AllocatePhysicsProp_1407388A0();
    if (!prop)
        return;
    auto* modelInfo = g_ModelInfo_14D413E20;
    if (!modelInfo->methods->GetModel(modelInfo, modelIndex))
        return;
    SetPropModel_1407DBE00(prop, modelIndex);
    SetPropSkin_1405F9DE0(prop, skin);
    SetPropOrigin_14061E9A0(prop, position);
    SetPropAngles_14061ECA0(prop, angles);
    if (!prop->collisionMode)
        prop->collisionMode = 3;
    if (color != prop->color) {
        prop->color = color;
        prop->methods->OnColorChanged(prop);
    }
    if (flags & 1) {
        if (prop->moveType != 17)
            prop->moveType = 17;
        SetPropVelocity_14061EF30(prop, velocity);
        auto* methods = prop->methods;
        if (methods->InitializeModel(prop, GetModelName_1407DBD40(prop), 0)) {
            StartProp_140739060(prop);
            auto* finalMethods = prop->methods;
            prop->health = 0;
            finalMethods->NotifyCreated(prop);
        }
        return;
    }
    if (InitializePhysicsProp_140738D30(prop)) {
        auto* physics = prop->physics;
        if (physics) {
            physics->methods->SetVelocity(physics, velocity, nullptr);
            if (flags & 2) {
                if (!prop->studioHeader && prop->renderable.methods->GetModel(&prop->renderable))
                    InitStudioHeader_1407CA870(prop);
                auto* data = prop->studioHeader->data;
                const int choices = *reinterpret_cast<const int*>(reinterpret_cast<char*>(data) + data->groupOffset + 4);
                const int selection = g_PhysicsRandom_141739BF8.methods->Int(&g_PhysicsRandom_141739BF8, 0, choices - 1);
                SetPropBodygroup_1407CAC60(prop, 0, selection);
            }
            return;
        }
    }
    prop->networkable.methods->Release(&prop->networkable);
}
