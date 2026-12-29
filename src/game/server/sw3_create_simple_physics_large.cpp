// Server create simple physics.
// @decomp-ltcg
#include <intrin.h>
namespace SimplePhysics
{
struct Vector { float x, y, z; };
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct ModelInfo
{
    struct Methods
    {
        void* pad;
        void* (*GetModel)(ModelInfo*, int);
        void* gap[10];
        int (*GetModelType)(ModelInfo*, void*);
    };
    Methods* methods;
};
extern ModelInfo* g_ModelInfo_14D4EC360;
struct Entity;
struct Object
{
    struct Methods
    {
        void* pad;
        bool (*IsStatic)(Object*);
        void* gap[10];
        void (*EnableMotion)(Object*, bool);
        void (*SetGameData)(Object*, Entity*);
        void* unused;
        void (*SetName)(Object*, const char*);
        void* gap2[7];
        void (*Wake)(Object*);
    };
    Methods* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[0xb8/8];
        void (*Spawn)(Entity*);
        void* gap[3];
        void (*KeyValue)(Entity*, const char*, const char*);
        void* gap2[(0x578 - 0xe0)/8];
        void (*SetObject)(Entity*, Object*);
        void (*InitObject)(Entity*, Object*);
    };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x68 - 0x5a];
    const char* model;
    char gap3[0xde - 0x70];
    short modelIndex;
    char gap4[0x230 - 0xe0];
    unsigned flags;
    char gap5[0x3a4 - 0x234];
    int collisionGroup;
    char gap6[0x3b8 - 0x3a8];
    Object* object;
    char gap7[0x450 - 0x3c0];
    Vector origin, angles;
    const char* Model() { return model ? model : ""; }
};
inline bool IsDirty(Entity* entity)
{
    unsigned bits = entity->flags >> 11;
    _ReadWriteBarrier();
    return bits & 1;
}
struct Networkable { void* methods; Entity* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
extern void Created_140D37B30(int, Entity*);
extern void CalcAbsolute_140D00790(Entity*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetAngles_140D018F0(Entity*, const Vector&);
extern void Attach_140B5D5E0(Entity*, Object*);
extern void InitNormal_140B5D850(Entity*, int, int, bool, void*, bool);
}
using namespace SimplePhysics;

// @decomp va=0x140d8d760 symbol=CreateSimplePhysics status=cleaned name=CreateSimplePhysics subsys=server_and_world
extern "C" Entity* CreateSimplePhysics(Entity* self, bool asleep, bool debris)
{
    int index = self->modelIndex;
    void* model = g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, index);
    Networkable* net;
    if (model && g_ModelInfo_14D4EC360->methods->GetModelType(g_ModelInfo_14D4EC360, model) == 1)
    {
        Factory* factory = Factories_140E36520();
        net = factory->methods->Create(factory, "simple_physics_brush");
    }
    else
    {
        Factory* factory = Factories_140E36520();
        net = factory->methods->Create(factory, "simple_physics_prop");
    }
    g_Index_141725748 = -1;
    Entity* ent;
    if (!net)
        ent = nullptr;
    else
    {
        ent = net->entity;
        Created_140D37B30(-1, ent);
    }
    ent->methods->KeyValue(ent, "model", self->Model());
    if (IsDirty(self))
        CalcAbsolute_140D00790(self);
    SetOrigin_140D01340(ent, self->origin);
    if (IsDirty(self))
        CalcAbsolute_140D00790(self);
    SetAngles_140D018F0(ent, self->angles);
    ent->methods->Spawn(ent);
    Object* obj = self->object;
    if (obj && !obj->methods->IsStatic(obj))
    {
        self->methods->SetObject(self, nullptr);
        Attach_140B5D5E0(ent, obj);
        obj->methods->SetGameData(obj, ent);
        obj->methods->SetName(obj, ent->Model());
        ent->methods->InitObject(ent, obj);
        obj->methods->EnableMotion(obj, true);
        if (!asleep)
            obj->methods->Wake(obj);
    }
    else
    {
        InitNormal_140B5D850(ent, 6, 0, asleep, nullptr, false);
        if (debris && ent->collisionGroup != 1)
        {
            if (ent->index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[ent->index], 0x200);
            ent->collisionGroup = 1;
        }
    }
    return ent;
}
