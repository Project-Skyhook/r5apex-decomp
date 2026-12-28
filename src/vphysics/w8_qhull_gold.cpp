// QHull point lookup and point_add helpers

#include "tier0/platform.h"

namespace QHullGoldW8
{
    union setelemT
    {
        void* p;
        s32 i;
    };

    struct setT
    {
        s32 maxsize;
        setelemT e[1];
    };

    extern s32 g_qhNumPoints;
    extern s32 g_qhNormalSize;
    extern u64* g_qhFirstPoint;
    extern setT* g_qhOtherPoints;

    extern "C" s32 qh_setsize(setT* set);
    extern "C" s32 qh_pointid(void* point);
    extern "C" void qh_errprint_msg(const char* fmt, ...);
    extern "C" void qh_errexit(s32 exitcode, void* facet, void* ridge);

    // @decomp va=0x140583280 symbol=qh_point_w8 status=matched name=sub_140583280 subsys=physics
    extern "C" DECOMP_NOINLINE void* qh_point_w8(s32 id)
    {
        if (id < 0)
            return nullptr;
        if (id < g_qhNumPoints)
            return reinterpret_cast<void*>(reinterpret_cast<u8*>(g_qhFirstPoint) + static_cast<s64>(id * g_qhNormalSize) * 8);
        id -= g_qhNumPoints;
        if (id < qh_setsize(g_qhOtherPoints))
            return g_qhOtherPoints->e[id].p;
        return nullptr;
    }

    // @decomp va=0x1405832f0 symbol=qh_point_add_w8 status=matched name=sub_1405832f0 subsys=physics
    extern "C" DECOMP_NOINLINE void qh_point_add_w8(setT* set, void* point, void* elem)
    {
        s32 maxsize = set->maxsize;
        s32 last = set->e[maxsize].i;
        s32 size = last ? last - 1 : maxsize;
        s32 id = qh_pointid(point);
        if (id < 0)
        {
            qh_errprint_msg("qhull internal warning (point_add): unknown point %p id %d\n", point, id);
        }
        else if (id >= size)
        {
            qh_errprint_msg("qhull internal error (point_add): point p%d is out of bounds (%d)\n", id, size);
            qh_errexit(5, nullptr, nullptr);
        }
        else
        {
            set->e[id].p = elem;
        }
    }
}
