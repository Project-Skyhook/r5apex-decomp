// Server copy generic key values.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

struct GenericKV { const char* name; const char* value; };
struct EntityKV { byte pad[0x20]; u32 count; GenericKV* pairs; };
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void* CopyMemory_14119E100(void*, const void*, size_t);

// @decomp va=0x140d07390 symbol=CopyGenericKeyValues_140D07390 status=cleaned name=CopyGenericKeyValues subsys=server_and_world
extern "C" DECOMP_NOINLINE void CopyGenericKeyValues_140D07390(EntityKV* self, const EntityKV* other)
{
    if (!other)
        return ReportError_1408DDB70("No other entity given\n");
    if (self->count)
        return ReportError_1408DDB70("Entity already has generic key values set\n");

    size_t bytes = sizeof(GenericKV) * other->count;
    self->pairs = static_cast<GenericKV*>(MemAlloc()->Alloc(bytes));
    CopyMemory_14119E100(self->pairs, other->pairs, bytes);
    self->count = other->count;
}
