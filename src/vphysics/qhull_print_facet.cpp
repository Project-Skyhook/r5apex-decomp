#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <cstddef>
#include <cstdint>

struct QHullFile;

namespace
{
union SetEntry
{
    void* item;
    int encodedSize;
};

struct HullSet
{
    int capacity;
    int reserved;

    // The elements and the size marker follow the fixed-size header.
    SetEntry* Elements()
    {
        return reinterpret_cast<SetEntry*>(this + 1);
    }
};

struct Facet
{
    double furthestDistance;
    double maxOutside;
    double offset;
    double* normal;
    union
    {
        double area;
        Facet* related;
    } detail;
    double* center;
    Facet* previous;
    Facet* next;
    HullSet* vertices;
    HullSet* ridges;
    HullSet* neighbors;
    HullSet* outside;
    HullSet* coplanar;
    unsigned visit;
    int id;
    unsigned mergeCount : 9;
    unsigned newFacet : 1;
    unsigned visible : 1;
    unsigned topOrient : 1;
    unsigned simplicial : 1;
    unsigned seen : 1;
    unsigned seenAgain : 1;
    unsigned flipped : 1;
    unsigned upperDelaunay : 1;
    unsigned notFurthest : 1;
    unsigned good : 1;
    unsigned isArea : 1;
    unsigned duplicateRidge : 1;
    unsigned mergeRidge : 1;
    unsigned mergeRidge2 : 1;
    unsigned coplanarHorizon : 1;
    unsigned mergeHorizon : 1;
    unsigned cycleDone : 1;
    unsigned tested : 1;
    unsigned keepCentrum : 1;
    unsigned newMerge : 1;
    unsigned degenerate : 1;
    unsigned redundant : 1;
    unsigned reservedFlag : 1;
};

static_assert(sizeof(HullSet) == 8 && sizeof(SetEntry) == 8, "Qhull set layout");
static_assert(offsetof(Facet, outside) == 88 && offsetof(Facet, id) == 108 && sizeof(Facet) == 120,
              "Qhull facet layout");

extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" int fputs_1411AC6DC(const char*, void*);
extern "C" void PrintCenter_14056BA40(void*, int, const char*, Facet*);
extern "C" void qh_printpointid(void*, const char*, HullSet*);
extern "C" void qh_printvertices_w3k(void*, const char*, HullSet*);
extern "C" int qh_pointid_w3k(double*);
extern "C" int qh_setsize(HullSet*);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" int qh_random_14D410C80, qh_saved_14D411658;
extern "C" int qh_visible_14D411588, qh_center_14D411550, qh_hull_dim_14D410D30;
extern "C" double qh_DISTround_14D4111A8;
extern "C" int qh_checks_14D4118A8;

constexpr std::uintptr_t kDuplicateRidge = 1;
constexpr std::uintptr_t kMergeRidge = 2;

// A full set uses a zero terminator. Otherwise the last slot stores the point count plus one.
static FORCEINLINE double* LastPoint(HullSet* set)
{
    const int capacity = set->capacity;
    SetEntry* const elements = set->Elements();
    const int encodedSize = elements[capacity].encodedSize;
    if (!encodedSize)
        return static_cast<double*>(elements[capacity - 1].item);
    if (encodedSize > 1)
        return static_cast<double*>(elements[encodedSize - 2].item);
    return nullptr;
}

static FORCEINLINE void PrintCoordinates(QHullFile* stream, const double* point, int dimension)
{
    if (dimension != 0)
    {
        do
        {
            const double coordinate = *point++;
            PrintStream_1401DBCB0(stream, " %8.4g", coordinate);
        } while (--dimension);
    }
    PrintStream_1401DBCB0(stream, "\n");
}

template <bool preservePoint = false>
static FORCEINLINE void PrintPoint(QHullFile* stream, double* point, const char* prefix)
{
    const int id = qh_pointid_w3k(point);
    const double* cursor = preservePoint ? PointerOps::ThroughCarry(point) : point;
    const int dimension = qh_hull_dim_14D410D30;
    if (point)
    {
        fputs_1411AC6DC(prefix, stream);
        if (id != -1)
            PrintStream_1401DBCB0(stream, " p%d: ", id);
        PrintCoordinates(stream, cursor, dimension);
    }
}

template <bool outside> static FORCEINLINE void PrintPointSet(QHullFile* stream, Facet* facet, HullSet* set)
{
    double* furthest = LastPoint(set);
    if (qh_setsize(set) < 6)
    {
        const int id = qh_pointid_w3k(furthest);
        PrintStream_1401DBCB0(
            stream, outside ? "    - outside set (furthest p%d):\n" : "    - coplanar set (furthest p%d):\n",
            id);
        set = outside ? facet->outside : facet->coplanar;
        if (set)
        {
            SetEntry* entry = set->Elements();
            for (;;)
            {
                auto* point = static_cast<double*>(entry->item);
                if (!point)
                    break;
                ++entry;
                PrintPoint(stream, point, "     ");
            }
        }
    }
    else if (qh_setsize(outside ? facet->outside : facet->coplanar) < 21)
    {
        qh_printpointid(stream, outside ? "    - outside set:" : "    - coplanar set:",
                        outside ? facet->outside : facet->coplanar);
    }
    else
    {
        const int size = qh_setsize(outside ? facet->outside : facet->coplanar);
        PrintStream_1401DBCB0(
            stream, outside ? "    - outside set:  %d points." : "    - coplanar set:  %d points.", size);
        PrintPoint<!outside>(stream, furthest, "  Furthest");
    }

    if (outside)
    {
        PrintStream_1401DBCB0(stream, "    - furthest distance= %2.2g\n", facet->furthestDistance);
    }
    else
    {
        ++qh_checks_14D4118A8;
        // A nonempty coplanar set has a furthest point and a defined facet plane.
        double distance;
        DistPlane_14055B4F0(furthest, facet, &distance);
        PrintStream_1401DBCB0(stream, "      furthest distance= %2.2g\n", distance);
    }
}

} // namespace

// Print the facet geometry and its point sets without perturbing distance checks.
// @decomp va=0x14056e130 size=2174 symbol=PrintFacet_14056E130 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void PrintFacet_14056E130(QHullFile* stream, Facet* facet)
{
    if (!stream)
        return;
    const std::uintptr_t facetValue = reinterpret_cast<std::uintptr_t>(facet);
    if (facetValue == kMergeRidge)
    {
        PrintStream_1401DBCB0(stream, " MERGEridge\n");
        return;
    }
    if (facetValue == kDuplicateRidge)
    {
        PrintStream_1401DBCB0(stream, " DUPLICATEridge\n");
        return;
    }
    if (!facet)
    {
        PrintStream_1401DBCB0(stream, " NULLfacet\n");
        return;
    }

    qh_saved_14D411658 = qh_random_14D410C80;
    qh_random_14D410C80 = 0;
    PrintStream_1401DBCB0(stream, "- f%d\n", facet->id);
    PrintStream_1401DBCB0(stream, "    - flags:");
    PrintStream_1401DBCB0(stream, !(facet->topOrient) ? " bottom" : " top");
    if (facet->simplicial)
        PrintStream_1401DBCB0(stream, " simplicial");
    if (facet->upperDelaunay)
        PrintStream_1401DBCB0(stream, " upperDelaunay");
    if (facet->visible)
        PrintStream_1401DBCB0(stream, " visible");
    if (facet->newFacet)
        PrintStream_1401DBCB0(stream, " new");
    if (facet->tested)
        PrintStream_1401DBCB0(stream, " tested");
    if (!(facet->good))
        PrintStream_1401DBCB0(stream, " notG");
    if (facet->seen)
        PrintStream_1401DBCB0(stream, " seen");
    if (facet->coplanarHorizon)
        PrintStream_1401DBCB0(stream, " coplanar");
    if (facet->mergeHorizon)
        PrintStream_1401DBCB0(stream, " mergehorizon");
    if (facet->keepCentrum)
        PrintStream_1401DBCB0(stream, " keepcentrum");
    if (facet->duplicateRidge)
        PrintStream_1401DBCB0(stream, " dupridge");
    if ((facet->mergeRidge) && !(facet->mergeRidge2))
        PrintStream_1401DBCB0(stream, " mergeridge1");
    if (facet->mergeRidge2)
        PrintStream_1401DBCB0(stream, " mergeridge2");
    if (facet->newMerge)
        PrintStream_1401DBCB0(stream, " newmerge");
    if (facet->flipped)
        PrintStream_1401DBCB0(stream, " flipped");
    if (facet->notFurthest)
        PrintStream_1401DBCB0(stream, " notfurthest");
    if (facet->degenerate)
        PrintStream_1401DBCB0(stream, " degenerate");
    if (facet->redundant)
        PrintStream_1401DBCB0(stream, " redundant");
    PrintStream_1401DBCB0(stream, "\n");

    if (facet->isArea)
    {
        PrintStream_1401DBCB0(stream, "    - area: %2.2g\n", facet->detail.area);
    }
    else if (qh_visible_14D411588 && (facet->visible) && facet->detail.related)
    {
        PrintStream_1401DBCB0(stream, "    - replacement: f%d\n", facet->detail.related->id);
    }
    else
    {
        if (facet->newFacet)
        {
            if (facet->detail.related && facet->detail.related != facet)
                PrintStream_1401DBCB0(stream, "    - shares same visible/horizon as f%d\n",
                                      facet->detail.related->id);
        }
        else if (facet->detail.related)
        {
            PrintStream_1401DBCB0(stream, "    - was horizon to f%d\n", facet->detail.related->id);
        }
    }

    const int merges = facet->mergeCount;
    if (merges)
        PrintStream_1401DBCB0(stream, "    - merges: %d\n", merges);
    const double* normal = facet->normal;
    const int dimension = qh_hull_dim_14D410D30;
    if (normal)
    {
        fputs_1411AC6DC("    - normal: ", stream);
        PrintCoordinates(stream, normal, dimension);
    }
    PrintStream_1401DBCB0(stream, "    - offset: %10.7g\n", facet->offset);
    if (qh_center_14D411550 == 1 || facet->center)
        PrintCenter_14056BA40(stream, 5, "    - center: ", facet);
    if (facet->maxOutside > qh_DISTround_14D4111A8)
        PrintStream_1401DBCB0(stream, "    - maxoutside: %10.7g\n", facet->maxOutside);

    HullSet* outside = facet->outside;
    if (outside && outside->Elements()[0].item)
        PrintPointSet<true>(stream, facet, outside);
    HullSet* coplanar = facet->coplanar;
    if (coplanar && coplanar->Elements()[0].item)
        PrintPointSet<false>(stream, facet, coplanar);

    qh_printvertices_w3k(stream, "    - vertices:", facet->vertices);
    PrintStream_1401DBCB0(stream, "    - neighboring facets: ");
    if (HullSet* neighbors = facet->neighbors)
    {
        SetEntry* entry = neighbors->Elements();
        for (;;)
        {
            auto* neighbor = static_cast<Facet*>(entry->item);
            if (!neighbor)
                break;
            ++entry;
            const std::uintptr_t neighborValue = reinterpret_cast<std::uintptr_t>(neighbor);
            if (neighborValue == kMergeRidge)
                PrintStream_1401DBCB0(stream, " MERGE");
            else if (neighborValue == kDuplicateRidge)
                PrintStream_1401DBCB0(stream, " DUP");
            else
                PrintStream_1401DBCB0(stream, " f%d", neighbor->id);
        }
    }
    PrintStream_1401DBCB0(stream, "\n");
    qh_random_14D410C80 = qh_saved_14D411658;
}
