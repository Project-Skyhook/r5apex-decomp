// @decomp-ltcg
// Refresh the model attachment, pose parameter, and focus bone indices.
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerModelAttachments
{
struct Model { void* reserved; void* header; };
struct Animation
{
    byte pad[0x140];
    int sequence;
};
struct Player
{
    void** methods;
    byte pad[0xde - 8];
    short modelIndex;
    byte gap[0xfd8 - 0xe0];
    Model* model;
    byte gap2[0x178c - 0xfe0];
    int heldAttachment;
    int alternateAttachment;
    byte gap3[0x5a78 - 0x1794];
    int rightHand;
    int leftHand;
    int headFocus;
    int chestFocus;
    byte gap4[0x6c84 - 0x5a88];
    int pitchParameter;
    byte gap5[0x7238 - 0x6c88];
    Animation* animation;
};
struct Models
{
    struct Table
    {
        void* reserved;
        void* (*Get)(Models*, int);
    }* table;
};
extern "C" Models* models_14D4EC360;
extern "C" void ResetModel_140CC9790(Player*);
extern "C" void ApplyAnimationGroup_140DD8480(Player*, int, int);
extern "C" void InitializeView_140BE1E40(Player*);
extern "C" void LoadModel_140B4F170(Player*);
extern "C" void UpdatePlayerModel_140B528E0(Player*);
extern "C" int FindPoseImpl_140CC6DD0(void*, Model*, const char*);
extern "C" int FindBone_1401D7070(Model*, const char*);

static DECOMP_NOINLINE int FindPose_140CC6DD0(void*, Model* model, const char* name)
{
    return FindPoseImpl_140CC6DD0(nullptr, model, name);
}

static FORCEINLINE Model* ModelHeader(Player* player)
{
    if (!player->model && models_14D4EC360->table->Get(models_14D4EC360, player->modelIndex))
        LoadModel_140B4F170(player);
    Model* model = player->model;
    if (!model || !model->header)
        return nullptr;
    return model;
}

static FORCEINLINE int Bone(Player* player, Model*& model, const char* name)
{
    if (!model && models_14D4EC360->table->Get(models_14D4EC360, player->modelIndex))
        LoadModel_140B4F170(player);
    model = player->model;
    if (!model || !model->header)
        return 0;
    int index = FindBone_1401D7070(model, name);
    model = player->model;
    return index + 1;
}
}
using namespace PlayerModelAttachments;

// @decomp va=0x140dbc080 symbol=RefreshPlayerModelAttachments_140DBC080 status=matched name=CPlayer::vfunc_9 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshPlayerModelAttachments_140DBC080(Player* player)
{
    ResetModel_140CC9790(player);

    using FindAttachment = int (*)(Player*, const char*);
    player->heldAttachment = reinterpret_cast<FindAttachment>(player->methods[0x1b0 / 8])(player, "PROPGUN");
    player->alternateAttachment = reinterpret_cast<FindAttachment>(player->methods[0x1b0 / 8])(player, "PROPGUN_ALT");
    if (player->animation && player->animation->sequence > -1)
        ApplyAnimationGroup_140DD8480(player, 0x16, -1);
    InitializeView_140BE1E40(player);
    Model* body = ModelHeader(player);
    // Keep the name argument at the optimized pose lookup call site.
    u64 poseName;
    _addcarry_u64(0, 0, reinterpret_cast<u64>("body_pitch"), &poseName);
    player->pitchParameter = FindPose_140CC6DD0(player, body, reinterpret_cast<const char*>(poseName));
    UpdatePlayerModel_140B528E0(player);
    Model* model = player->model;
    player->rightHand = Bone(player, model, "R_HAND");
    player->leftHand = Bone(player, model, "L_HAND");
    player->chestFocus = Bone(player, model, "CHESTFOCUS");
    player->headFocus = Bone(player, model, "HEADFOCUS");
}



