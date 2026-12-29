// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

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
