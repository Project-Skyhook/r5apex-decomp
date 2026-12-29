// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from ce2_modelipra_large.cpp ---
namespace src_u0 {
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
} // namespace src_u0

// --- Merged from ce2_viewposes2_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ViewModelPoses.
// ---------------------------------------------------------------------------

namespace ViewModelPoses
{
struct Header { byte pad[0x134]; int count; };
struct VirtualModel { byte pad[0x60]; int count; };
struct Studio
{
    void *vt;
    Header *header;
    VirtualModel *model;
    FORCEINLINE int Count()
    {
        if (!model)
            return header ? header->count : 0;
        return model->count;
    }
};
struct Pose { int name,flags; float start,end; };
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Player
{
    byte pad[0x1a44];
    int elapsed;
    byte pad2[0x262c-0x1a48];
    int state;
    byte pad3[0x2698-0x2630];
    float oneHand,pitch,yaw;
    byte pad4[0x2815-0x26a4];
    bool fast;
};
struct Entry { void *entity; unsigned serial; byte pad[20]; };
struct ViewModel
{
    byte pad[16];
    Renderable render;
    byte pad2[0x10e0-24];
    Studio *studio;
    byte pad3[0x16c8-0x10e8];
    int charge;
    byte pad4[0x1ac4-0x16cc];
    unsigned weapon;
    byte pad5[16];
    int ads,crouch,oneHand,pitch,yaw;
    FORCEINLINE Studio *GetStudio();
};
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    void UpdateStudio_1407CA870(ViewModel*);
    Pose *GetPose_14033DD80(Studio*,int);
    float Ads_140865D90(Player*);
    float Normalize_14042FFB0(float);
    float Charge_140A50AA0(void*);
    void SetPose_1405FA340(ViewModel*,Studio*,int,float);
}
FORCEINLINE Studio *ViewModel::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}
static FORCEINLINE float Smooth(float t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return (3.0f - 2.0f*t) * (t*t);
}
static DECOMP_NOINLINE float Crouch_140869500(Player *player)
{
    switch (player->state)
    {
    case 1: return 1.0f - Smooth(player->elapsed / (player->fast ? 200.0f : 400.0f));
    case 2: return 1.0f;
    case 3: return Smooth(player->elapsed / 200.0f);
    default: return 0.0f;
    }
}
static FORCEINLINE void *Resolve(unsigned value)
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)value];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x140628f20 symbol=ViewModelPoses_140628F20 status=cleaned name=ViewModelPoses subsys=client_entities
extern "C" void ViewModelPoses_140628F20(ViewModel *self,Player *player)
{
    Studio *studio = self->GetStudio();
    if (!studio)
        return;
    void *weapon = Resolve(self->weapon);
    if (!weapon)
        return;
    if (self->ads >= 0)
    {
        int index = self->ads;
        Studio *model = self->GetStudio();
        float low,high;
        if (model && index >= 0 && index < model->Count())
        {
            Pose *pose = GetPose_14033DD80(model,index);
            low = pose->start;
            high = pose->end;
        }
        else
        {
            low = 0.0f;
            high = 1.0f;
        }
        float value = Ads_140865D90(player);
        float t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value),_mm_set_ss(low)));
        t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t),_mm_set_ss(high)));
        SetPose_1405FA340(self,studio,self->ads,t);
    }
    if (self->crouch >= 0)
        SetPose_1405FA340(self,studio,self->crouch,Crouch_140869500(player));
    if (self->oneHand >= 0)
        SetPose_1405FA340(self,studio,self->oneHand,player->oneHand);
    if (self->pitch >= 0)
    {
        int index = self->pitch;
        SetPose_1405FA340(self,studio,index,Normalize_14042FFB0(player->pitch));
    }
    if (self->yaw >= 0)
    {
        int index = self->yaw;
        SetPose_1405FA340(self,studio,index,Normalize_14042FFB0(player->yaw));
    }
    if (self->charge >= 0)
    {
        int index = self->charge;
        SetPose_1405FA340(self,studio,index,Charge_140A50AA0(weapon));
    }
}
}
} // namespace src_u1
