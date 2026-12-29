// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from ce2_newmodelordered_large.cpp ---
namespace src_u0 {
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
} // namespace src_u0

// --- Merged from ce2_renderlist_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AddToRenderList.
// ---------------------------------------------------------------------------

namespace Breakable
{
constexpr u16 Invalid = 0xffff;
struct Panel
{
    signed char x, y, side, edge, style;
    u16 prev, next;
};

struct List
{
    Panel *nodes;
    s64 capacity, growth;
    u16 head, tail, free, count, total, last;

    FORCEINLINE bool Valid(u16 i)
    {
        return i < (u16)capacity && i <= last && (nodes[i].prev != i || nodes[i].next == i);
    }

    DECOMP_NOINLINE void Unlink(u16 i)
    {
        if (!Valid(i) || nodes[i].prev == i)
            return;
        Panel& node = nodes[i];
        if (node.prev == Invalid)
            head = node.next;
        else
            nodes[node.prev].next = node.next;
        if (node.next == Invalid)
            tail = node.prev;
        else
            nodes[node.next].prev = node.prev;
        node.prev = node.next = i;
        --count;
    }

    FORCEINLINE void Remove(u16 i)
    {
        Unlink(i);
        nodes[i].next = free;
        free = i;
    }
};
struct Surface
{
    byte pad[0xa58];
    List panels;
    byte pad2[0xc88 - 0xa58 - sizeof(List)];
    byte bits[16][16];
};
struct Random
{
    struct Functions
    {
        void *pad[3];
        int (*Next)(Random*, int, int);
    } *vt;
};
extern "C" Random *g_Random_14D415020;
extern "C" u16 InsertAfter_14069AD70(List*, u16);
extern "C" u16 Allocate_1406B3510(List*);

static FORCEINLINE u16 AddToTail(List& list)
{
    u16 i = Allocate_1406B3510(&list);
    if (i == Invalid)
        return Invalid;
    list.Unlink(i);
    Panel& node = list.nodes[i];
    node.next = Invalid;
    u16 previous = list.tail;
    node.prev = previous;
    list.tail = i;
    if (previous == Invalid)
        list.head = i;
    else
        list.nodes[previous].next = i;
    ++list.count;
    return i;
}

static FORCEINLINE u16 FindPanel(Surface *surface, int x, int y, int side)
{
    for (u16 i = surface->panels.head; i != Invalid; i = surface->panels.nodes[i].next)
    {
        Panel& panel = surface->panels.nodes[i];
        if (panel.side == side && panel.x == x && panel.y == y)
            return i;
    }
    return Invalid;
}

static FORCEINLINE u16 FindTexture(Surface *surface, int edge, int style)
{
    for (u16 i = surface->panels.head; i != Invalid; i = surface->panels.nodes[i].next)
    {
        Panel& panel = surface->panels.nodes[i];
        if (panel.style == style && panel.edge == edge)
            return i;
    }
    return Invalid;
}

// @decomp va=0x14063a220 symbol=AddToRenderList_14063A220 status=cleaned name=AddToRenderList subsys=client_entities
extern "C" void AddToRenderList_14063A220(Surface *surface, int x, int y, int side, int edge, int forced)
{
    int old = FindPanel(surface, x, y, side);
    List& list = surface->panels;
    int style;
    if (list.Valid(old))
    {
        style = surface->panels.nodes[old].style;
        list.Remove(old);
    }
    else
        style = g_Random_14D415020->vt->Next(g_Random_14D415020, 0, 2);
    if (forced != -1)
        style = forced;
    if (edge == -1)
        return;

    u16 previous = FindTexture(surface, edge, style);
    u16 index = list.Valid(previous) ? InsertAfter_14069AD70(&list, previous) : AddToTail(list);
    list.nodes[index].y = (char)y;
    list.nodes[index].x = (char)x;
    list.nodes[index].edge = (char)edge;
    list.nodes[index].side = (char)side;
    list.nodes[index].style = (char)style;
    surface->bits[x][y] &= 0xf0;
    surface->bits[x][y] |= (byte)(style << 2);
}
}
} // namespace src_u1

// --- Merged from ce2_spawn3_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Spawn.
// ---------------------------------------------------------------------------

namespace ClientGibSpawn
{
struct Vector { float x,y,z; };
struct Physics
{
    struct Table
    {
        void *pad[17];
        void (*SetFlags)(Physics*,u16);
        u16 (*GetFlags)(Physics*);
        void *pad2[2];
        void (*SetCallbackFlags)(Physics*,u16);
        u16 (*GetCallbackFlags)(Physics*);
        void *pad3[3];
        float (*GetMass)(Physics*);
        void *pad4[23];
        void (*ApplyForceOffset)(Physics*, const Vector&, const Vector&);
        void (*ApplyTorque)(Physics*, const Vector&);
        void *pad5[5];
        void (*Enable)(Physics*,int);
    } *vt;
};
struct Gib
{
    struct Table
    {
        void *pad[8];
        const Vector &(*GetOrigin)(Gib*);
        void *pad2[84];
        bool (*Init)(Gib*,const char*,int);
        void *pad3[22];
        void (*SetNextThink)(Gib*,float);
    } *vt;
    byte pad[16];
    struct Networkable
    {
        struct Table
        {
            void *pad[2];
            void (*Release)(Networkable*);
        } *vt;
    } network;
    byte pad2[0xa8-32];
    short modelIndex;
    byte pad3[0x4d8-0xaa];
    int solidType;
    byte pad4[0x778-0x4dc];
    Physics *physics;
};
struct ModelInfo
{
    struct Table
    {
        void *pad[5];
        void *(*GetModel)(ModelInfo*,int);
    } *vt;
};
struct Solid { byte data[0x660]; };
struct Globals { byte pad[16]; float curtime; };

extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern ModelInfo *g_ModelInfo_14D413E20;
    void SetAbsOrigin_14061E9A0(Gib*,const Vector&);
    void SetAbsAngles_14061ECA0(Gib*,const Vector&);
    void InitSolid_140852B80(Solid*,Gib*,void*);
    Physics *CreatePhysics(Gib*,int,int,Solid*);
}

extern "C" DECOMP_NOINLINE Physics *CreatePhysics_1407D7750(Gib *self,int,int flags,int asleep,Solid *solid)
{
    return CreatePhysics(self,flags,asleep,solid);
}

static_assert(sizeof(Solid) == 0x660, "solid size");

extern "C" __declspec(dllexport) Physics *InitGibPhysics(Gib *self, int flags, int asleep, Solid *solid)
{
    return self->physics = CreatePhysics_1407D7750(self,1,flags,asleep,solid);
}

// @decomp va=0x14063c6d0 symbol=Spawn_14063C6D0 status=cleaned name=Spawn subsys=client_entities
extern "C" bool Spawn_14063C6D0(Gib *self, const char *model, const Vector &origin, const Vector &angles,
                                const Vector &velocity, const Vector &angularVelocity, float lifetime)
{
    if (self->vt->Init(self,model,0))
    {
        SetAbsOrigin_14061E9A0(self,origin);
        SetAbsAngles_14061ECA0(self,angles);
        if (self->solidType != 1)
            self->solidType = 1;
        Solid solid;
        if (void *modelData = g_ModelInfo_14D413E20->vt->GetModel(g_ModelInfo_14D413E20,self->modelIndex))
            InitSolid_140852B80(&solid,self,modelData);
        self->physics = CreatePhysics_1407D7750(self,1,0,0,&solid);
        if (Physics *phys = self->physics)
        {
            u16 flags = phys->vt->GetFlags(phys);
            flags |= 0x8008;
            phys->vt->SetFlags(phys, flags);
            self->physics->vt->Enable(self->physics,true);
            float mass = self->physics->vt->GetMass(self->physics);
            Vector force = { velocity.x * mass, velocity.y * mass, velocity.z * mass };
            self->physics->vt->ApplyForceOffset(self->physics,force,self->vt->GetOrigin(self));
            self->physics->vt->ApplyTorque(self->physics,angularVelocity);
            self->physics->vt->SetCallbackFlags(self->physics,self->physics->vt->GetCallbackFlags(self->physics) | 12);
            self->vt->SetNextThink(self,gpGlobals_14171F448->curtime + lifetime);
            return true;
        }
    }
    self->network.vt->Release(&self->network);
    return false;
}
}
} // namespace src_u2

// --- Merged from ce2_surface_releaselt_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroySurface.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
extern "C" void* g_Materials_14D40B378;
struct Material
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Material*);
    }* methods;
};
struct MaterialRef
{
    Material* material;
    bool borrowed;
    void* context;
    FORCEINLINE ~MaterialRef() { Shutdown(this); }
    static FORCEINLINE void Shutdown(MaterialRef* __restrict ref)
    {
        if (ref->material && g_Materials_14D40B378)
        {
            if (!ref->borrowed)
                ref->material->methods->Release(ref->material);
            ref->material = nullptr;
        }
    }
};
struct Node
{
    byte data[6];
    u16 prev, next;
};
struct Materials
{
    MaterialRef first, second, materials[12];
};
struct Surface
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte base[0xa00 - 0x30];
    void* listener;
    byte extra[0x50];
    Node* nodes;
    s64 capacity, growth;
    u16 head, tail, freeHead, count, total, last;
    byte pad[0xd88 - 0xa7c];
    Materials refs;
};
extern "C" void DestroyBase_140616890(Surface*);
extern "C" void* g_Table_1413D3528[];
extern "C" void* g_Table_1413E0CC8[];
extern "C" void* g_Table_1413E4E38[];
extern "C" void* g_Table_1413E21B8[];
extern "C" void* g_Table_1413D6268[];
extern "C" void* g_Table_1413DEF78[];
}

// @decomp va=0x1406391d0 symbol=DestroySurface_1406391D0 status=cleaned name=DestroySurface subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroySurface_1406391D0(Surface* self)
{
    self->table = g_Table_1413D3528;
    self->interfaces[0] = g_Table_1413E0CC8;
    self->interfaces[1] = g_Table_1413E4E38;
    self->interfaces[2] = g_Table_1413E21B8;
    self->interfaces[3] = g_Table_1413D6268;
    self->listener = g_Table_1413DEF78;

    self->refs.~Materials();

    if (self->last != 0xffff)
    {
        for (u16 i = self->head; i != 0xffff; )
        {
            Node& node = self->nodes[i];
            u16 next = node.next;
            _ReadWriteBarrier();
            node.prev = i;
            node.next = next == 0xffff ? self->freeHead : next;
            i = next;
        }
        if (self->head != 0xffff)
            self->freeHead = self->head;
        self->head = self->tail = 0xffff;
        self->count = 0;
    }
    if (self->growth >= 0)
    {
        if (self->nodes)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->nodes);
            self->nodes = nullptr;
        }
        self->capacity = 0;
    }
    DestroyBase_140616890(self);
}
} // namespace src_u3
