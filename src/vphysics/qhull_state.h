#pragma once

struct QHullFile;

// Shared hull state and small block allocator.
extern "C"
{
    extern int qh_IStracing_14D410B54;
    extern QHullFile* qh_ferr_14D4114A8;
    extern unsigned qh_visit_id_14D4115C8;
    extern int qh_hull_dim_14D410D30;
    extern int qh_DROPdim_14D410B28;
    extern int qh_normal_size_14D4114B8;

    extern int qhmem_LASTsize_14D411690;
    extern void** qhmem_freelists_14D411698;
    extern int* qhmem_sizetable_14D4116A0;
    extern int* qhmem_indextable_14D4116A8;
    extern int qhmem_cntquick_14D4116DC;
    extern int qhmem_cntquickfree_14D4116EC;
}
