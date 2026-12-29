// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_BaseViewModel__OnNewModel.
// ---------------------------------------------------------------------------

namespace ViewModelInit
{
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Settings
{
    byte pad[0x328];
    char primary[0x1a0];
    char secondary[0x6d2-0x4c8];
    u16 alternate,normal;
    byte pad2[0x6e4-0x6d6];
    char strings[1];
};
struct Weapon { byte pad[0x16b8]; Settings *data; };
struct Player
{
    struct Table
    {
        void *pad[151];
        bool (*IsPlayer)(Player*);
    } *vt;
    byte pad[0xf0c-8];
    int sequence;
    byte pad2[0x3a92-0xf10];
    bool local;
};
struct Entry { void *entity; unsigned serial; byte pad[20]; };
struct Handle
{
    unsigned value;
    FORCEINLINE void *Get() const;
};
struct Vector { float x,y,z; };
struct ViewModel
{
    byte pad[16];
    Renderable render;
    byte pad2[0xe44-24];
    volatile int skin;
    byte pad3[0xf0c-0xe48];
    int sequence;
    byte pad4[0xf34-0xf10];
    float poses[24];
    byte pad5[0x1042-0xf94];
    byte flags;
    byte pad6[0x10e0-0x1043];
    void *studio;
    byte pad7[0x1300-0x10e8];
    int mode;
    byte pad8[0x16c0-0x1304];
    int sprint,velocity,charge;
    byte pad9[0x16d8-0x16cc];
    Handle owner;
    byte pad10[0x1a58-0x16dc];
    const char *prefix,*suffix;
    int count,frame;
    volatile float uv[2];
    Vector position;
    byte pad11[12];
    float transform[12];
    int reserved;
    Handle weapon;
    byte pad12[16];
    int ads,crouch,oneHand,pitch,yaw;
    int ref,camera,cameraBase,hand;
    int pad13[2];
    int normal,ammo,reserved2,projectile,body,alternate,heat;
    byte pad14[0x1bf0-0x1b20];
    int primary,secondary,current;
    byte pad15[0x4c00-0x1bfc];
    bool ready;

    FORCEINLINE void *GetStudio();
    FORCEINLINE int Attachment(const char*);
    FORCEINLINE int Group(const char*);
};
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern Vector g_Zero_167215060;
    extern volatile float g_DefaultUV_167F50938[];
    void BaseChanged_1405FC7D0(ViewModel*);
    void SetMode_140600780(ViewModel*,int);
    void UpdateStudio_1407CA870(ViewModel*);
    int StudioPoseIndex(void*,const char*);
    int Find_1401D7070(void*,const char*);
    int Lookup_1405F8440(Renderable*,const char*);
    void UpdateHands_1406838D0(Player*);
    int FindBody_1407CABC0(ViewModel*,const char*);
    void Warning_1408DDB70(const char*,...);
}
FORCEINLINE void *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}
FORCEINLINE void *ViewModel::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}
FORCEINLINE int ViewModel::Attachment(const char *name)
{
    void *model = GetStudio();
    if (!model)
        return 0;
    return Find_1401D7070(model,name) + 1;
}
static DECOMP_NOINLINE int Compare_140466D30(const char *a,const char *b)
{
    for (;; ++a,++b)
    {
        int ca = byte(*a), cb = byte(*b);
        if (ca >= 'A' && ca <= 'Z')
            ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z')
            cb += 'a' - 'A';
        if (ca != cb || !ca)
            return ca - cb;
    }
}
static DECOMP_NOINLINE int FindGroup_140B41B10(void *model,const char *name)
{
    struct Part { int offset, count, base, models; };
    struct Header { byte pad[0xec]; int count, offset; };
    struct Studio { void *vt; Header *header; };
    Header *header = static_cast<Studio*>(model)->header;
    auto parts = reinterpret_cast<Part*>(reinterpret_cast<byte*>(header) + header->offset);
    for (int i = 0; i < header->count; ++i)
        if (!Compare_140466D30(name,reinterpret_cast<char*>(parts+i) + parts[i].offset))
            return i;
    return -1;
}
FORCEINLINE int ViewModel::Group(const char *name)
{
    void *model = GetStudio();
    if (!model)
    {
        Warning_1408DDB70("FindBodygroupByName %s on entity with no model\n",name);
        return -1;
    }
    return FindGroup_140B41B10(model,name);
}
static DECOMP_NOINLINE int LookupPose_1405FA2B0(ViewModel*,void *studio,const char *name)
{
    return StudioPoseIndex(studio,name);
}

// @decomp va=0x140628660 symbol=OnNewModel_140628660 status=cleaned name=C_BaseViewModel__OnNewModel subsys=client_entities
extern "C" void OnNewModel_140628660(ViewModel *self)
{
    BaseChanged_1405FC7D0(self);
    Weapon *weapon = static_cast<Weapon*>(self->weapon.Get());
    Settings *data = weapon ? weapon->data : nullptr;
    if (self->mode != 2)
        SetMode_140600780(self,2);
    memset(self->poses,0,sizeof(self->poses));
    void *studio = self->GetStudio();
    self->ads = LookupPose_1405FA2B0(self,studio,"ads_blend");
    self->crouch = LookupPose_1405FA2B0(self,studio,"crouchFraction");
    self->oneHand = LookupPose_1405FA2B0(self,studio,"oneHandFraction");
    self->pitch = LookupPose_1405FA2B0(self,studio,"aimPitch");
    self->yaw = LookupPose_1405FA2B0(self,studio,"aimYaw");
    self->sprint = LookupPose_1405FA2B0(self,studio,"sprintfrac");
    self->velocity = LookupPose_1405FA2B0(self,studio,"velocity");
    self->charge = LookupPose_1405FA2B0(self,studio,"chargeFraction");
    _ReadWriteBarrier();
    self->ref = self->Attachment("REF");
    _ReadWriteBarrier();
    self->camera = self->Attachment("CAMERA");
    _ReadWriteBarrier();
    self->cameraBase = self->Attachment("CAMERA_BASE");
    _ReadWriteBarrier();
    self->hand = self->Attachment("r_hand");
    Player *player = static_cast<Player*>(self->owner.Get());
    self->sequence = player->sequence;
    if (player->vt->IsPlayer(player) && player->local)
        UpdateHands_1406838D0(player);

    self->normal = -1;
    self->ammo = -1;
    self->projectile = -1;
    self->body = -1;
    self->alternate = -1;
    self->heat = -1;
    if (studio)
    {
        if (data)
        {
            if (data->normal)
                self->normal = FindBody_1407CABC0(self,data->strings + data->normal);
            if (data->alternate)
                self->alternate = FindBody_1407CABC0(self,data->strings + data->alternate);
        }
        self->ammo = self->Group("ammo");
        self->projectile = self->Group("projectile");
        self->body = self->Group("MAINBODY");
        self->heat = self->Group("heat_charge");
    }
    self->primary = -1;
    self->secondary = -1;
    if (weapon)
    {
        self->primary = Lookup_1405F8440(&self->render,data->primary);
        self->secondary = Lookup_1405F8440(&self->render,data->secondary);
    }
    self->current = 0;
    _ReadWriteBarrier();
    self->prefix = "";
    self->suffix = "";
    self->skin = -1;
    self->uv[0] = g_DefaultUV_167F50938[0];
    self->uv[1] = g_DefaultUV_167F50938[1];
    self->count = 0;
    memset(self->transform,0,sizeof(self->transform));
    self->transform[0] = 1.0f;
    self->transform[5] = 1.0f;
    self->transform[10] = 1.0f;
    _ReadWriteBarrier();
    self->position.x = g_Zero_167215060.x;
    _ReadWriteBarrier();
    self->position.y = g_Zero_167215060.y;
    _ReadWriteBarrier();
    self->position.z = g_Zero_167215060.z;
    _ReadWriteBarrier();
    self->flags |= 2;
    self->frame = -1;
    self->ready = false;
}
}
