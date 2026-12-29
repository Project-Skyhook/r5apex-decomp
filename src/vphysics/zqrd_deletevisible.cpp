// Physics (QHull): qh_deletevisible — deletes visible facets and returns their storage to QHull pools.
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x38];
    Facet* next;
    byte pad40[0x30];
    unsigned flags;
};
struct Vertex
{
    Vertex* next;
    Vertex* prev;
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

extern "C" void* qh_ferr;
extern "C" void* qhmem_ferr;
extern "C" int qh_IStracing, qh_num_visible, qh_num_vertices;
extern "C" int qh_count_14D411CF0, qh_max_14D411CF8, qh_count_14D411878, qh_max_14D411880;
extern "C" Set* qh_del_vertices;
extern "C" Facet* qh_visible_list;
extern "C" Vertex* qh_vertex_14D411508;
extern "C" Vertex* qh_vertex_list;
extern "C" Vertex* qh_newvertex_list;
extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" void DeleteFacet_14057BC90(Facet*);
}

// @decomp va=0x14057bdf0 symbol=qh_deletevisible status=cleaned name=qh_deletevisible subsys=physics
extern "C" DECOMP_NOINLINE void qh_deletevisible()
{
    int count = 0;
    int vertices = SetSize_1405845C0(qh_del_vertices);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_deletevisible: delete %d visible facets and %d vertices\n", qh_num_visible, vertices);
    Facet* facet = qh_visible_list;
    while (facet && (facet->flags & 0x400))
    {
        Facet* next = facet->next;
        ++count;
        DeleteFacet_14057BC90(facet);
        facet = next;
    }
    if (count != qh_num_visible)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_deletevisible): qh num_visible %d is not number of visible facets %d\n", qh_num_visible, count);
        QHullError_140588280(5, nullptr, nullptr);
    }
    qh_num_visible = 0;
    qh_count_14D411CF0 += count;
    if (qh_max_14D411CF8 < count)
        qh_max_14D411CF8 = count;
    qh_count_14D411878 += vertices;
    if (qh_max_14D411880 < vertices)
        qh_max_14D411880 = vertices;
    if (qh_del_vertices)
    {
        void** it = qh_del_vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v == qh_vertex_14D411508)
                qh_vertex_14D411508 = nullptr;
            Vertex* next = v->next;
            Vertex* prev = v->prev;
            if (v == qh_newvertex_list)
                qh_newvertex_list = next;
            if (prev)
            {
                prev->next = next;
                next->prev = prev;
            }
            else
            {
                qh_vertex_list = v->next;
                qh_vertex_list->prev = nullptr;
            }
            --qh_num_vertices;
            if (qh_IStracing >= 4)
                qh_fprintf(qh_ferr, "qh_removevertex: remove v%d from vertex_list\n", v->flags & 0xffffff);
            if (v->neighbors)
            {
                int bytes = v->neighbors->capacity * 8 + 16;
                if (bytes <= qhmem_LASTsize)
                {
                    ++qhmem_cntquickfree;
                    void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
                    *reinterpret_cast<void**>(v->neighbors) = *slot;
                    *slot = v->neighbors;
                }
                else
                    qh_memfree(v->neighbors, bytes);
                v->neighbors = nullptr;
            }
            qh_memfree(v, sizeof(Vertex));
        }
    }
    Set* set = qh_del_vertices;
    if (set->capacity < 0)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_settruncate): size %d out of bounds for set:\n", 0);
        SetPrint_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *reinterpret_cast<int*>(&set->entries[set->capacity]) = 1;
    set->entries[0] = nullptr;
}
