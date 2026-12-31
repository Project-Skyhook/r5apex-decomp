// @decomp-ltcg
#include "vgui/surface_draw.h"

using namespace MatSurface;

extern "C" void DrawPolygonEdge_14053F670(Surface*, const Vertex*, const Vertex*);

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

// @decomp va=0x14053f830 symbol=MatSurface_DrawLine_14053F830 status=cleaned name=CMatSystemSurface::DrawLine subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurface_DrawLine_14053F830(Surface* self, int x0, int y0, int x1, int y1)
{
    if (!self->color[3])
        return;

    Vertex vertices[2] = {
        { float(x0), float(y0), 0.0f, 0.0f },
        { float(x1), float(y1), 1.0f, 1.0f },
    };
    {
        auto* material = self->defaultMaterial;
        auto* materials = g_Materials_14D40B320;
        BoundContext context(materials->methods->GetContext(materials));
        context.p->methods->Bind(context.p, material, nullptr);
    }
    DrawPolygonEdge_14053F670(self, &vertices[0], &vertices[1]);
}
