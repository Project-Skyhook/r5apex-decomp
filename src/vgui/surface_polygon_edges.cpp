// @decomp-ltcg
#include "vgui/surface_draw.h"

using namespace MatSurface;

extern "C" void DrawPolygonEdge_14053F670(Surface*, Vertex*, Vertex*);

// @decomp va=0x14053fc30 symbol=MatSurface_DrawPolygonEdges_14053FC30 status=cleaned name=CMatSystemSurface::vfunc_127 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurface_DrawPolygonEdges_14053FC30(Surface* self, Vertex* vertices, int count)
{
    int previous = count - 1;
    for (int index = 0; index < count; ++index)
    {
        void* material = g_Dictionary_141F0B080.methods->GetMaterial(&g_Dictionary_141F0B080, self->texture);
        if (!material)
            material = self->defaultMaterial;
        {
            auto* system = g_Materials_14D40B320;
            BoundContext bound(system->methods->GetContext(system));
            bound.p->methods->Bind(bound.p, material, nullptr);
        }
        DrawPolygonEdge_14053F670(self, &vertices[previous], &vertices[index]);
        previous = index;
    }
}
