// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_Player::vfunc_75 (PlayerModelChanged).
// ---------------------------------------------------------------------------

namespace PlayerModel
{
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
        void *pad2[14];
        int (*Lookup)(Renderable*,const char*);
    } *vt;
    FORCEINLINE int Find(const char *name) { return vt->Lookup(this,name); }
};
struct Header { byte pad[0x134]; int count; };
struct VirtualModel { byte pad[0x60]; int count; };
struct Studio
{
    void *vt;
    Header *header;
    VirtualModel *model;
    FORCEINLINE int Count() { if (!model) return header ? header->count : 0; return model->count; }
};
struct Settings { byte pad[0x95c]; bool holsters; byte pad2[0x1ac8-0x95d]; };
struct AnimState { byte pad[24]; bool active; };
struct Player
{
    struct Table
    {
        void *pad[151];
        bool (*IsPlayer)(Player*);
        void *pad2[27];
        bool (*IsNPC)(Player*);
    } *vt;
    void *handle;
    Renderable render;
    byte pad[0xe78-24];
    int propGun,propGunAlt;
    byte pad2[0xf34-0xe80];
    float poses[24];
    byte pad3[0x10e0-0xf94];
    Studio *studio;
    byte pad4[0x173c-0x10e8];
    int muzzle, muzzle2, rifle, sidearm, antiTitan;
    byte pad5[0x18c8-0x1750];
    int rightHand, leftHand, head, chest;
    byte pad6[0x1a34-0x18d8];
    int settings;
    byte pad7[0x3068-0x1a38];
    AnimState *anim;
    FORCEINLINE Studio *GetStudio();
    FORCEINLINE int FindAttachment(const char *name);
    FORCEINLINE void LookupPose(const char *name);
};
extern "C"
{
    extern Settings *g_Settings_16570C5C0;
    void BaseChanged_1405FC7D0(Player*);
    void UpdateStudio_1407CA870(Player*);
    void Reset_14091D8A0(AnimState*);
    int StudioPoseIndex(Studio*,const char*);
    void *PoseDesc_14033DD80(Studio*,int);

    void SetPose_1401D4800(Studio*,int,float,float*);
    void Changed_1407D7E40(Player*,int);
    int Find_1401D7070(Studio*,const char*);
}
static DECOMP_NOINLINE int PoseCount_14033DD60(Studio *studio)
{
    return studio->Count();
}
static DECOMP_NOINLINE int LookupPose_1405FA2B0(Player*, Studio *studio, const char *name)
{
    return StudioPoseIndex(studio,name);
}
FORCEINLINE Studio *Player::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}
FORCEINLINE int Player::FindAttachment(const char *name)
{
    Studio *model = GetStudio();
    if (!model)
        return 0;
    return Find_1401D7070(model,name) + 1;
}
FORCEINLINE void Player::LookupPose(const char *name)
{
    int index = LookupPose_1405FA2B0(this,GetStudio(),name);
    Studio *model = GetStudio();
    if (model && index >= 0 && index < model->Count())
        PoseDesc_14033DD80(model,index);
}

// @decomp va=0x140680c60 symbol=PlayerModelChanged_140680C60 status=cleaned name=C_Player::vfunc_75 subsys=client_entities
extern "C" void PlayerModelChanged_140680C60(Player *self)
{
    BaseChanged_1405FC7D0(self);
    if (self->GetStudio())
    {
        bool player = self->vt->IsPlayer(self);
        bool npc = self->vt->IsNPC(self);
        if (player || (npc && g_Settings_16570C5C0[(self->vt->IsNPC(self) ? self : nullptr)->settings].holsters))
        {
            self->rifle = self->render.Find("RIFLE_HOLSTER");
            self->sidearm = self->render.Find("SIDEARM_HOLSTER");
            self->antiTitan = self->render.Find("ANTI_TITAN_HOLSTER");
        }
        if (player || npc)
        {
            int first = self->render.Find("muzzle_flash");
            self->muzzle = !first ? -1 : first;
            if (self->muzzle != -1)
            {
                int second = self->render.Find("muzzle_flash2");
                self->muzzle2 = !second ? -1 : second;
            }
        }
        self->propGun = self->render.Find("PROPGUN");
        self->propGunAlt = self->render.Find("PROPGUN_ALT");
    }
    else
    {
        self->propGun = -1;
        self->propGunAlt = -1;
    }
    if (auto anim = self->anim)
    {
        anim->active = false;
        Reset_14091D8A0(anim);
    }

    self->LookupPose("head_yaw");
    self->LookupPose("head_pitch");
    if (Studio *studio = self->GetStudio())
    {
        for (int i = 0; i < PoseCount_14033DD60(studio); ++i)
        {
            if (i < 0)
                continue;
            float value;
            SetPose_1401D4800(studio,i,0.0f,&value);
            if (self->poses[i] != value)
            {
                self->poses[i] = value;
                Changed_1407D7E40(self,8);
            }
        }
    }
    self->rightHand = self->FindAttachment("R_HAND");
    _ReadWriteBarrier();
    self->leftHand = self->FindAttachment("L_HAND");
    _ReadWriteBarrier();
    self->chest = self->FindAttachment("CHESTFOCUS");
    _ReadWriteBarrier();
    self->head = self->FindAttachment("HEADFOCUS");
}
}
