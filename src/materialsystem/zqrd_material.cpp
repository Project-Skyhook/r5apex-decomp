// Rendering: updates a material record.
#include "tier0/platform.h"

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[11];
        void* (*GetId)(Material*);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* slots[191];
        Material* (*GetMaterial)(Context*);
    }* methods;
    byte pad[16];
    void* selection;
};
extern "C" Material* g_Material_141989BE0;
}

// @decomp va=0x1403d3c90 symbol=UpdateMaterial_1403D3C90 status=cleaned name=UpdateMaterial subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateMaterial_1403D3C90(Context* self, void* selection)
{
    if (self->selection != selection)
        self->selection = selection;
    Material* current = self->methods->GetMaterial(self);
    if (g_Material_141989BE0 == current)
        return;
    if (g_Material_141989BE0 && current)
    {
        void* id = current->methods->GetId(current);
        if (g_Material_141989BE0->methods->GetId(g_Material_141989BE0) == id)
            return;
    }
    g_Material_141989BE0 = current;
}
