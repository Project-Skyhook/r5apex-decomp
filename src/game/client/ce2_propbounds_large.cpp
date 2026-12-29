#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetPropBounds.
// ---------------------------------------------------------------------------

namespace PropBounds
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void Copy(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct Prop
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Prop*);
    } *vt;
    byte pad[0xf1c - 8];
    int modelIndex;
    byte pad2[0x12f1 - 0xf20];
    bool useModelBounds;
    byte pad3[2];
    int boundsFrame;
    Vector mins, maxs;
};

struct ModelInfo
{
    struct Functions
    {
        void *pad[31];
        void *(*GetStudioModel)(ModelInfo*, void*);
    } *vt;
};

extern "C"
{
    extern ModelInfo *g_ModelInfo_14D413E20;
    extern int *g_Globals_14171F448;
    extern Vector g_Zero_167215060;
    void ComputeBounds_1405FA920(byte*, Vector&, Vector&);
    void GetBaseBounds_1405F5650(Prop*, Vector&, Vector&);
}

// @decomp va=0x140692df0 symbol=GetPropBounds_140692DF0 status=cleaned name=GetPropBounds subsys=client_entities
extern "C" void GetPropBounds_140692DF0(Prop *prop, Vector& mins, Vector& maxs)
{
    if (!prop->useModelBounds || !prop->vt->GetModel(prop))
        return GetBaseBounds_1405F5650(prop, mins, maxs);

    auto functions = g_ModelInfo_14D413E20->vt;
    if (functions->GetStudioModel(g_ModelInfo_14D413E20, prop->vt->GetModel(prop)) && prop->modelIndex != -1)
    {
        if (g_Globals_14171F448[2] != prop->boundsFrame)
        {
            ComputeBounds_1405FA920(reinterpret_cast<byte*>(prop) - 16, prop->mins, prop->maxs);
            prop->boundsFrame = g_Globals_14171F448[2];
        }
        mins.Copy(prop->mins);
        maxs.Copy(prop->maxs);
    }
    else
    {
        mins.Copy(g_Zero_167215060);
        maxs.Copy(g_Zero_167215060);
    }
}
}
