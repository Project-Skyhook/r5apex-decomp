// Server AI create move probe and create tactical services.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* ProbeMethods_141595900[];
extern "C" void* TacticalMethods_141593198[];
struct MoveProbe
{
    void** methods;
    void* owner;
    bool active;
    byte reserved[23];
    int mask;
};
struct TacticalServices
{
    void** methods;
    void* owner;
    size_t reserved;
    bool enabled;
    void* context;
    byte pad[40];
};

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes);
}
}

// @decomp va=0x140eb8e60 symbol=CreateMoveProbe_140EB8E60 status=cleaned name=CreateMoveProbe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE MoveProbe* CreateMoveProbe_140EB8E60(void* owner)
{
    MoveProbe* p = static_cast<MoveProbe*>(Allocate(sizeof(MoveProbe)));
    memset(p, 0, sizeof(MoveProbe));
    if (p)
    {
        p->owner = owner;
        p->methods = ProbeMethods_141595900;
        p->mask = -1;
        p->active = false;
        return p;
    }
    return nullptr;
}

// @decomp va=0x140eb8f50 symbol=CreateTacticalServices_140EB8F50 status=cleaned name=CreateTacticalServices subsys=ai_and_nav
extern "C" DECOMP_NOINLINE TacticalServices* CreateTacticalServices_140EB8F50(void* owner)
{
    TacticalServices* p = static_cast<TacticalServices*>(Allocate(sizeof(TacticalServices)));
    Clear_14119FFD0(p, 0, sizeof(TacticalServices));
    if (p)
    {
        p->owner = owner;
        p->methods = TacticalMethods_141593198;
        p->context = nullptr;
        p->enabled = true;
        return p;
    }
    return nullptr;
}
