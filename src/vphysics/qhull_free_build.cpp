#include <intrin.h>
#include "tier0/platform.h"
#include <stddef.h>

namespace HullBuild
{
union Element
{
    void* pointer;
    int size;
};

struct Set
{
    union { int capacity; Set* nextFree; };
    // The allocation includes capacity + 1 elements after the header.
    Element* Items() { return reinterpret_cast<Element*>(this + 1); }
    int Bytes() const { return 16 + 8 * capacity; }
};
struct Vertex
{
    Vertex* next;
    byte reserved[16];
    Set* neighbors;
    byte flags[8];
};
struct Facet;
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned id : 24;
    unsigned seen : 1;
    unsigned flags : 7;
};
struct Facet
{
    byte reserved[0x38];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    byte pad[8];
    unsigned flags;
};
static_assert(sizeof(Element) == 8 && sizeof(Set) == 8, "Set layout");
static_assert(sizeof(Ridge)==32 && sizeof(Vertex)==40 && sizeof(Facet)==120, "Hull records");

extern "C" {
extern int trace_14D410B54;
extern void* errorFile_14D4114A8;
extern void* memoryFile_14D4116D0;
extern Set* deletedVertices_14D4115F8;
extern Vertex* vertexList_14D411510;
extern Vertex* newVertex_14D411508;
extern Vertex* vertexTail_14D411520;
extern int vertexNeighbors_14D411164;
extern int hullCounts_14D411558[2];
extern Facet* facetList_14D4114C8;
alignas(16) extern Facet* facetEnds_14D4114E0[2];
extern int largest_14D411690;
extern int shortFrees_14D4116EC;
extern int* sizeIndex_14D4116A8;
extern Set** freeLists_14D411698;
extern Set* hashTable_14D4115E8;
extern void* interiorPoint_14D4114B0;
extern int normalBytes_14D4114B8;
extern Set* merges_14D4115D8;
extern Set* degenerate_14D4115E0;
extern Set* tempStack_14D4116C8;

int Print_1401DBCB0(void*, const char*, ...);
void Error_14058A1C0(const char*, ...);
void PrintSet_140584480(void*, const char*, Set*);
__declspec(noreturn) void Exit_140588280(int, Facet*, Ridge*);
void Free_140572B40(void*, int);
void ClearCenters_1405800A0(int);
void RemoveVertex_14057DAA0(Vertex*);
void FreeSet_140584010(Set**);
void DeleteFacet_14057BC90(Facet*);
}

static FORCEINLINE void Release(Set*& set)
{
    if (!set)
        return;
    int bytes = set->Bytes();
    if (bytes <= largest_14D411690)
    {
        ++shortFrees_14D4116EC;
        Set** head = &freeLists_14D411698[sizeIndex_14D4116A8[bytes]];
        set->nextFree = *head;
        *head = set;
    }
    else
        Free_140572B40(set, bytes);
    set = nullptr;
}

static FORCEINLINE void ReleaseLong(Set*& set)
{
    if (set && set->Bytes() > largest_14D411690)
    {
        Free_140572B40(set, set->Bytes());
        set = nullptr;
    }
}

// @decomp va=0x140561ea0 symbol=FreeBuild_140561EA0 status=cleaned name=qh_freebuild subsys=physics
extern "C" void FreeBuild_140561EA0(int all)
{
    if (trace_14D410B54 >= 1)
        Print_1401DBCB0(errorFile_14D4114A8, "qh_freebuild: free memory from qh_inithull and qh_buildhull\n");

    if (Set* deleted = deletedVertices_14D4115F8)
    {
        if (deleted->capacity < 0)
        {
            Error_14058A1C0("qhull internal error (qh_settruncate): size %d out of bounds for set:\n", 0);
            PrintSet_140584480(memoryFile_14D4116D0, "", deleted);
            Exit_140588280(5, nullptr, nullptr);
        }
        deleted->Items()[deleted->capacity].size = 1;
        deleted->Items()[0].pointer = nullptr;
    }

    if (all)
    {
        ClearCenters_1405800A0(0);
        while (Vertex* vertex = vertexList_14D411510)
        {
            if (vertex->next)
            {
                if (vertex == newVertex_14D411508)
                    newVertex_14D411508 = nullptr;
                RemoveVertex_14057DAA0(vertex);
                FreeSet_140584010(&vertex->neighbors);
                Free_140572B40(vertex, sizeof(Vertex));
            }
            else
            {
                Free_140572B40(vertex, sizeof(Vertex));
                vertexList_14D411510 = vertexTail_14D411520 = nullptr;
            }
        }
    }
    else if (vertexNeighbors_14D411164)
        for (Vertex* v = vertexList_14D411510; v && v->next; v = v->next)
            ReleaseLong(v->neighbors);
    vertexNeighbors_14D411164 = 0;
    hullCounts_14D411558[0] = hullCounts_14D411558[1] = 0;

    if (all)
    {
        // Ridges shared by two facets are freed on the second visit.
        for (Facet* f = facetList_14D4114C8; f && f->next; f = f->next)
            if (f->ridges)
                for (Element* p = f->ridges->Items(); p->pointer; )
                {
                    auto ridge = static_cast<Ridge*>((p++)->pointer);
                    ridge->seen = 0;
                }
        for (Facet* f = facetList_14D4114C8; f && f->next; f = f->next)
            if ((f->flags & 0x400) && f->ridges)
                for (Element* p = f->ridges->Items(); p->pointer; )
                {
                    auto ridge = static_cast<Ridge*>((p++)->pointer);
                    Facet* other = ridge->top == f ? ridge->bottom : ridge->top;
                    if (!(other->flags & 0x400))
                        ridge->seen = 1;
                }
        while (Facet* f = facetList_14D4114C8)
        {
            if (f->ridges)
                for (Element* p = f->ridges->Items(); p->pointer; )
                {
                    auto ridge = static_cast<Ridge*>((p++)->pointer);
                    if (ridge->seen)
                    {
                        Release(ridge->vertices);
                        Free_140572B40(ridge, sizeof(Ridge));
                    }
                    else
                        ridge->seen = 1;
                }
            Release(f->outside);
            Release(f->coplanar);
            Release(f->neighbors);
            Release(f->ridges);
            Release(f->vertices);
            if (f->next)
                DeleteFacet_14057BC90(f);
            else
            {
                Free_140572B40(f, sizeof(Facet));
                _mm_store_si128(reinterpret_cast<__m128i*>(facetEnds_14D4114E0), _mm_setzero_si128());
                facetList_14D4114C8 = nullptr;
            }
        }
    }
    else
        for (Facet* f = facetList_14D4114C8; f && f->next; f = f->next)
        {
            ReleaseLong(f->outside);
            ReleaseLong(f->coplanar);
            if (!(f->flags & 0x1000))
            {
                ReleaseLong(f->neighbors);
                ReleaseLong(f->ridges);
                ReleaseLong(f->vertices);
            }
        }

    Release(hashTable_14D4115E8);
    Free_140572B40(interiorPoint_14D4114B0, normalBytes_14D4114B8);
    interiorPoint_14D4114B0 = nullptr;
    if (merges_14D4115D8)
        for (Element* p = merges_14D4115D8->Items(); p->pointer; )
            {
            void* merge = p->pointer;
            ++p;
            Free_140572B40(merge, 32);
        }
    degenerate_14D4115E0 = merges_14D4115D8 = nullptr;
    if (tempStack_14D4116C8)
        for (Element* p = tempStack_14D4116C8->Items(); p->pointer; )
        {
            auto temp = static_cast<Set*>((p++)->pointer);
            Release(temp);
        }
    Release(tempStack_14D4116C8);
}
}
