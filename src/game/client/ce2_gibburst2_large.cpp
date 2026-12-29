#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SpawnGibs.
// ---------------------------------------------------------------------------

namespace GibBurst
{
struct Vector
{
    float x,y,z;
    Vector(float x,float y,float z) : x(x),y(y),z(z) {}
    FORCEINLINE Vector operator+(const Vector& b) const { return Vector(x+b.x,y+b.y,z+b.z); }
    FORCEINLINE Vector operator*(float f) const { return Vector(x*f,y*f,z*f); }
};
struct Random
{
    struct Table
    {
        void *pad[3];
        int (*Int)(Random*,int,int);
    } *vt;
};
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct BodyPart { int name,count; };
struct Header { byte pad[0xf0]; int offset; };
struct Studio { void *vt; Header *header; };
struct Gib
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x10e0-0x18];
    Studio *studio;
};
struct ConVar { byte pad[0x6c]; int enabled; };
extern "C"
{
    extern Random g_Random_141739BF8;
    extern ConVar *g_Gibs_141F2E498;
    Gib *Create_14063C0F0(const char*,const Vector&,const Vector&,const Vector&,const Vector&,float);
    void Update_1407CA870(Gib*);
    void SetBodygroup_1407CAC60(Gib*,int,int);
}
static FORCEINLINE int RandomInt(int low,int high)
{
    return g_Random_141739BF8.vt->Int(&g_Random_141739BF8,low,high);
}

// @decomp va=0x14063c2e0 symbol=SpawnGibs_14063C2E0 status=cleaned name=SpawnGibs subsys=client_entities
extern "C" void SpawnGibs_14063C2E0(const char *model,const Vector& origin,const Vector& angles,
                                    const Vector& direction,const Vector& rotation,float lifetime)
{
    Gib *first;
    {
        Vector position = origin + Vector(RandomInt(10,20),RandomInt(10,20),RandomInt(32,64));
        first = Create_14063C0F0(model,position,angles,direction * RandomInt(80,200),rotation,lifetime);
    }
    if (!first)
        return;
    if (!first->studio && first->render.vt->GetModel(&first->render))
        Update_1407CA870(first);
    auto header = first->studio->header;
    auto part = reinterpret_cast<BodyPart*>(reinterpret_cast<byte*>(header) + header->offset);
    int count = part->count;
    if (g_Gibs_141F2E498->enabled <= 0)
        count = count < 1 ? count : 1;
    for (int i = 0; i < count; ++i)
    {
        Vector next = origin + Vector(RandomInt(10,20),RandomInt(10,20),RandomInt(32,64));
        Vector velocity = direction * RandomInt(200,800);
        auto gib = Create_14063C0F0(model,next,angles,velocity,rotation,lifetime);
        if (gib)
            SetBodygroup_1407CAC60(gib,0,i);
    }
}
}
