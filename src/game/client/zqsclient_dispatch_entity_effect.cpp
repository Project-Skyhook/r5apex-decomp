#include "tier0/platform.h"

namespace
{
struct Vec { float x,y,z; };
struct Matrix { float row[3][4]; };
struct Renderable
{
    struct Table
    {
        void* beforeModel[0x58/8];
        void* (*GetModel)(Renderable*);
        void* unused;
        int (*GetState)(Renderable*);
    }* table;
};
struct Entity
{
    struct Table
    {
        void* beforeOrigin[8];
        const Vec* (*Origin)(Entity*);
        const Vec* (*Angles)(Entity*);
        void* beforeAdjust[(0x170-0x50)/8];
        void (*Adjust)(Entity*,Vec*,Vec*);
    }* table;
    byte pad0[8];
    Renderable render;
    byte pad1[0x38-0x18];
    int modelFlags;
    byte pad2[0xe48-0x3c];
    unsigned color;
    u16 renderMode;
};
struct Request
{
    Renderable* render;
    u16 material;
    byte modelType;
    byte pad0[5];
    Matrix matrix;
    const Vec* source;
    int index,flags;
    unsigned color;
    u16 renderMode;
    u16 pad1;
    int state,attachment,unused;
    float weight,rate;
    int handle;
};
struct Entry
{
    int group;
    unsigned unused;
    Entity* entity;
    u16 previous,next;
    unsigned pad;
};
struct Lookup
{
    struct Table
    {
        void* beforeType[0xa8/8];
        int (*Type)(Lookup*,void*);
        void* beforeMaterial[(0x120-0xb0)/8];
        int (*Material)(Lookup*,void*);
    }* table;
};
struct Receiver
{
    struct Table { void* unknown; void (*Dispatch)(Receiver*,void*,Request*); }* table;
};
extern "C"
{
    extern Lookup* g_Lookup_14D413E20;
    extern Receiver g_Receiver_1422E3918;
    extern u16 g_First_1422CDE28;
    extern Entry* g_Entries_1422CDE10;
    void AngleMatrix_14042CFC0(const Vec*,Matrix*);
}
}

// @decomp va=0x1406d50c0 symbol=DispatchEntityEffect_1406D50C0 status=matched name=DispatchEntityEffect subsys=client_entities
extern "C" void DispatchEntityEffect_1406D50C0(void* context,Entity* entity,int index)
{
    const auto* origin = entity->table->Origin(entity);
    Vec position{origin->x,origin->y,origin->z};
    const auto* rotation = entity->table->Angles(entity);
    Vec angles{rotation->x,rotation->y,rotation->z};
    entity->table->Adjust(entity,&position,&angles);
    Request req;
    req.flags = entity->modelFlags;
    req.source = nullptr;
    req.weight = 1.0f;
    req.rate = 1.0f;
    req.index = index;
    req.render = &entity->render;
    req.handle = -1;
    auto* model = entity->render.table->GetModel(&entity->render);
    req.material = g_Lookup_14D413E20->table->Material(g_Lookup_14D413E20,model);
    req.modelType = g_Lookup_14D413E20->table->Type(g_Lookup_14D413E20,model);
    req.color = entity->color;
    req.renderMode = entity->renderMode;
    req.state = entity->render.table->GetState(&entity->render);
    req.attachment = -1;
    req.unused = 0;
    AngleMatrix_14042CFC0(&angles,&req.matrix);
    req.matrix.row[0][3] = position.x;
    req.matrix.row[1][3] = position.y;
    req.matrix.row[2][3] = position.z;
    int group = 0;
    Entity* source = nullptr;
    for (u16 slot = g_First_1422CDE28;slot != 0xffff;slot = g_Entries_1422CDE10[slot].next)
    {
        const auto& entry = g_Entries_1422CDE10[slot];
        if (entry.group != group)
        {
            group = entry.group;
            source = entry.entity;
        }
        if (entry.entity == entity)
        {
            if (source)
            {
                auto* sourceOrigin = source->table->Origin(source);
                if (sourceOrigin)
                    req.source = sourceOrigin;
            }
            break;
        }
    }
    g_Receiver_1422E3918.table->Dispatch(&g_Receiver_1422E3918,context,&req);
}
