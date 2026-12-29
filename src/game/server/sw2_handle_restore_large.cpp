// Server CUtlVectorDataOps helper: AI restore handles.
#include "game/shared/utl_vector_restore.h"

using namespace VectorDataOps;

extern "C" void GrowStorage_1401E9C50(DynamicVector*, s64);

static DECOMP_FORCEINLINE void GrowIntegers(DynamicVector* v, int n)
{
    s64 capacity = *reinterpret_cast<s64*>(v->storage + 8);
    s64 need = v->size + n - capacity;
    if (need > 0)
        GrowStorage_1401E9C50(v, need);
    v->size += n;
}

// @decomp va=0x140d26850 symbol=AI_RestoreHandles_140D26850 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" __declspec(noinline) void AI_RestoreHandles_140D26850(void*, DynamicVector** info, Restore* restore)
{
    RestoreValues<13, 4, GrowIntegers>(info, restore);
}

