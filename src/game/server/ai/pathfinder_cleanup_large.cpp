// Server CAI_Pathfinder deletion helper.
#include "tier1/utl_buffer_purge.h"

namespace PathfinderCleanup
{
using namespace BufferCleanup;
struct Vector
{
    Buffer buffer;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge(buffer);
        Purge(buffer);
    }
};
struct Pathfinder
{
    const char* table;
    byte base[0x28];
    byte path[0xf8];
    Vector initial, final;
    byte extra[24];
};
extern const char vtable_141510548[];
extern void ReleasePath_140F450F0(void*);
extern void SizedDelete_1401B3280(void*, size_t);

template<class T>
static FORCEINLINE T* Destroy(T* self, unsigned flags)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            auto allocator = g_pMemAlloc;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            allocator->Free(self);
            return self;
        }
        SizedDelete_1401B3280(self, sizeof(T));
    }
    return self;
}
}
using namespace PathfinderCleanup;

// @decomp va=0x140e85a90 symbol=AI_Pathfinder_Delete_140E85A90 status=cleaned name=CAI_Pathfinder::Delete subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Pathfinder* AI_Pathfinder_Delete_140E85A90(Pathfinder* self, unsigned flags)
{
    self->final.Clear();
    self->initial.Clear();
    ReleasePath_140F450F0(self->path);
    self->table = vtable_141510548;
    return Destroy(self, flags);
}

