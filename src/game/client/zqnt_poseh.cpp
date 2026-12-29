// @decomp-ltcg
#include "tier0/platform.h"

namespace WeaponPose
{
struct Renderable
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Animating
{
    byte pad[0xf0c];
    int sequence;
};
struct Owner
{
    struct Functions
    {
        void *pad[34];
        Animating *(*GetAnimating)(Owner*);
    } *vt;
};
struct Handle
{
    unsigned value;
    Owner *Get() const;
};
struct Weapon
{
    byte pad[0x1300];
    Handle owner;
};
struct Entry
{
    Owner *entity;
    unsigned serial;
    byte pad[20];
};
struct Clone
{
    void *vt;
    unsigned handle;
    int reserved;
    Renderable render;
    byte pad[0xf0c - 24];
    int sequence;
    byte pad2[0x10e0 - 0xf10];
    void *studio;
    byte pad3[0x1338 - 0x10e8];
    Weapon *weapon;
    byte pad4[0x1374 - 0x1340];
    bool usesPose;
    int ads, crouch, oneHand, pitch, yaw, charge;
};


extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern byte g_Manager_1422C1330[];
    void BaseUpdate_1405FC7D0(Clone*);
    void UpdateStudio_1407CA870(Clone*);
    int StudioPoseIndex(void*, const char*);
    void Schedule_1405D6990(void*, unsigned*, float);
}

static DECOMP_NOINLINE int LookupPose_1405FA2B0(Clone*, void *studio, const char *name)
{
    return StudioPoseIndex(studio, name);
}

FORCEINLINE Owner *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    int index = value == ~0u ? 65535 : int(value & 65535);
    Entry *entry = &g_Entities_141F33F58[index];
    return entry->serial == (value >> 16) ? entry->entity : nullptr;
}

// @decomp va=0x14062cd40 symbol=UpdateClonePose_14062CD40 status=cleaned name=C_CombatWeaponClone::vfunc_75 subsys=client_entities
extern "C" void UpdateClonePose_14062CD40(Clone *self)
{
    BaseUpdate_1405FC7D0(self);
    if (!self->studio && self->render.vt->GetModel(&self->render))
        UpdateStudio_1407CA870(self);
    auto studio = self->studio;
    if (studio)
    {
        self->ads = LookupPose_1405FA2B0(self, studio, "ads_blend");
        self->crouch = LookupPose_1405FA2B0(self, studio, "crouchFraction");
        self->oneHand = LookupPose_1405FA2B0(self, studio, "oneHandFraction");
        self->pitch = LookupPose_1405FA2B0(self, studio, "aimPitch");
        self->yaw = LookupPose_1405FA2B0(self, studio, "aimYaw");
        self->charge = LookupPose_1405FA2B0(self, studio, "chargeFraction");
        if (auto owner = self->weapon->owner.Get())
            if (auto anim = owner->vt->GetAnimating(owner))
                self->sequence = anim->sequence;
        self->usesPose = self->ads >= 0 || self->crouch >= 0 || self->oneHand >= 0 ||
                         self->pitch >= 0 || self->yaw >= 0 || self->charge >= 0;
        unsigned handle = self->handle;
        Schedule_1405D6990(g_Manager_1422C1330, &handle, 0.0f);
    }
    else
    {
        self->ads = -1;
        self->crouch = -1;
        self->oneHand = -1;
        self->pitch = -1;
        self->yaw = -1;
        self->charge = -1;
        self->usesPose = false;
    }
}
}
