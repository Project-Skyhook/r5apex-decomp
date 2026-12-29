// @decomp-flags /fp:precise /d2SSAOptimizer-
#include <math.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node { byte pad[0x24]; float height; };
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Vector { float x,y,z; };
struct Actor { byte pad[0x5bf8]; unsigned modes; };
struct Finder { void* methods; Actor* actor; byte pad[0x18]; Network* network; };
extern "C" void* BuildPath_140F2E2D0(Finder*, int, Vector*, Vector*, void*, int, int, unsigned, float, float, float);
extern "C" void* BuildDirect_140F2E0E0(Finder*, int, Vector*, Vector*, void*, int, int, unsigned, float);
}

// @decomp va=0x140f2f6a0 symbol=FindLocalRoute_140F2F6A0 status=cleaned name=FindLocalRoute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* FindLocalRoute_140F2F6A0(Finder* self, Vector* start, Vector* end, void* target, int type, int index, unsigned flags, float limit)
{
    float height; if (index != -1) height = self->network->At(index)->height; else height = 0.f;
    void* path;
    if (flags & 1)
    {
        path = BuildPath_140F2E2D0(self, 0, start, end, target, type, index, flags, height, limit, 300.f);
        if (path) return path;
    }
    if (flags & 4)
    {
        path = BuildPath_140F2E2D0(self, 2, start, end, target, type, index, flags, height, limit, 9000.f);
        if (path) return path;
    }
    if ((flags & 16) && (self->actor->modes & 16))
    {
        path = BuildPath_140F2E2D0(self, 4, start, end, target, type, index, flags, height, limit, 300.f);
        if (path) return path;
    }
    if ((flags & 2) && (self->actor->modes & 2))
    {
        float x = start->x - end->x;
        float y = start->y - end->y;
        float z = start->z - end->z;
        if (!(float(fabs(double(z))) <= 24.f && _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y))) <= 360000.f))
        {
            path = BuildDirect_140F2E0E0(self, 1, start, end, target, type, index, 2, height);
            if (path) return path;
        }
    }
    if ((flags & 8) && (self->actor->modes & 8))
    {
        path = BuildDirect_140F2E0E0(self, 3, start, end, target, type, index, 4, height);
        if (path) return path;
    }
    return nullptr;
}
