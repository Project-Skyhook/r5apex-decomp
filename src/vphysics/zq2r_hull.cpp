// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte data[0x48];
    void* ridges;
};
struct Ridge
{
    void* vertices;
    Facet* top;
    Facet* bottom;
};
struct Vertex;
struct File;
extern "C" File* g_Error_14D4114A8;
extern "C" File* g_Output_14D4114A0;
extern "C" int g_ForceOutput_14D410B2C;
extern "C" int g_Finished_14D4115B4;
extern "C" int g_NoOutput_14D410B54;
extern "C" int g_Formats_14D410BF0[28];

extern "C" void Print_14058A1C0(const char*, ...);
extern "C" void PrintFacetHeader_14056E130(File*, Facet*);
extern "C" void PrintFacetRidges_14056E9B0(File*, Facet*);
extern "C" void PrintRidge_140570CB0(File*, Ridge*);
extern "C" void PrintVertex_140571120(File*, Vertex*);
extern "C" void WriteNeighborhood(File*, int, Facet*, Facet*);

// The neighborhood printer only consumes the facet pair from the error context.
static DECOMP_NOINLINE void PrintNeighbors_14056FFC0(File* file, int format, Facet* first, Facet* second, Ridge*)
{
    WriteNeighborhood(file, format, first, second);
}

extern "C" __declspec(dllexport) void WriteFacetNeighborhood(File* file, int format, Facet* first, Facet* second)
{
    PrintNeighbors_14056FFC0(file, format, first, second, nullptr);
}

static FORCEINLINE void PrintFacet(File* file, Facet* facet)
{
    PrintFacetHeader_14056E130(file, facet);
    if (facet->ridges)
        PrintFacetRidges_14056E9B0(file, facet);
}
}

// @decomp va=0x140588570 symbol=PrintError_140588570 status=cleaned name=PrintError subsys=physics
extern "C" DECOMP_NOINLINE void PrintError_140588570(const char* message, Facet* facet, Facet* other, Ridge* ridge, Vertex* vertex)
{
    if (!g_Error_14D4114A8)
        return;
    if (facet)
    {
        Print_14058A1C0("%s FACET:\n", message);
        PrintFacet(g_Error_14D4114A8, facet);
    }
    if (other && g_Error_14D4114A8)
    {
        Print_14058A1C0("%s OTHER FACET:\n", message);
        PrintFacet(g_Error_14D4114A8, other);
    }
    if (ridge)
    {
        Print_14058A1C0("%s RIDGE:\n", message);
        PrintRidge_140570CB0(g_Error_14D4114A8, ridge);
        if (ridge->top && ridge->top != facet && ridge->top != other)
            PrintFacet(g_Error_14D4114A8, ridge->top);
        if (ridge->bottom && ridge->bottom != facet && ridge->bottom != other)
            PrintFacet(g_Error_14D4114A8, ridge->bottom);
        if (!facet)
            facet = ridge->top;
        if (!other)
        {
            other = ridge->top;
            if (other == facet)
                other = ridge->bottom;
        }
    }
    if (vertex)
    {
        Print_14058A1C0("%s VERTEX:\n", message);
        PrintVertex_140571120(g_Error_14D4114A8, vertex);
    }
    if (g_Output_14D4114A0 && g_ForceOutput_14D410B2C && facet && !g_Finished_14D4115B4 && !g_NoOutput_14D410B54)
    {
        Print_14058A1C0("ERRONEOUS and NEIGHBORING FACETS to output\n");
        for (int i = 0; i < 28; ++i)
            PrintNeighbors_14056FFC0(g_Output_14D4114A0, g_Formats_14D410BF0[i], facet, other, ridge);
    }
}
