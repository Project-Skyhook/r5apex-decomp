#include "tier0/index_bits.h"
#include "tier1/utl_int_memory.h"
#include "tier1/utlvector.h"
#include <cassert>
#include <climits>
#include <cstring>

namespace EntCA1440
{
struct Filter;
struct BaseEntity;
}

extern "C" bool CanTargetEntity_140CA1440(EntCA1440::Filter*, EntCA1440::BaseEntity*);
extern "C" bool CheckFilterTrace_140CA1520(EntCA1440::Filter*, EntCA1440::BaseEntity*);
extern "C" bool CheckTarget_140CA1BB0(EntCA1440::Filter*, EntCA1440::BaseEntity*);

// @decomp va=0x140ca2290 size=164 symbol=Squad_TryAddEntity_140CA2290 status=cleaned name=Squad_TryAddEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Squad_TryAddEntity_140CA2290(EntCA1440::Filter* self, EntCA1440::BaseEntity* ent)
{
    assert(self && ent);
    if (!CanTargetEntity_140CA1440(self, ent) || !CheckFilterTrace_140CA1520(self, ent) ||
        !CheckTarget_140CA1BB0(self, ent))
        return false;

    s32 handle;
    if (ent)
        memcpy(&handle, reinterpret_cast<const byte*>(ent) + 8, sizeof(handle));
    else
        handle = -1;

    const byte* filter = reinterpret_cast<const byte*>(self);
    s32 index;
    memcpy(&index, filter + 0x500, sizeof(index));
    CUtlVector<s32>* vec;
    memcpy(&vec, filter + 0x508 + s64(index) * 8, sizeof(vec));

    s32 pos = vec->m_Size;
    assert(pos >= 0 && pos < INT_MAX);
    s64 growth = s64(pos + 1) - vec->m_Memory.m_nAllocationCount;
    if (growth > 0)
        UtlMem4_Grow(&vec->m_Memory, growth);
    ++vec->m_Size;
    (*vec)[pos] = IndexOps::ThroughCarry(handle);
    return true;
}
