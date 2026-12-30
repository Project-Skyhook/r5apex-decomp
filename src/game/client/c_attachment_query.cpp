// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Attached
{
    byte pad[0x10];
    struct Renderable
    {
        struct Methods
        {
            void* pad[28];
            bool (*GetTransform)(Renderable*, int, matrix3x4_t&);
        }* methods;
    } renderable;
    byte gap[0xa8 - 0x18];
    s16 index;
};
struct Entity
{
    struct Methods
    {
        void* pad[34];
        Attached* (*GetAttached)(Entity*);
    }* methods;
};
using Query = Vector (*)(Entity*, int);
extern "C" Query g_Query_14131A640[];
}

// @decomp va=0x14071dec0 symbol=QueryAttachmentPoint_14071DEC0 status=cleaned name=QueryAttachmentPoint subsys=client_entities
extern "C" DECOMP_NOINLINE void QueryAttachmentPoint_14071DEC0(Entity* self, u32 type, int attachment, int index, int, int, Vector& out)
{
    u32 queries[6];
    _mm_storeu_si128(reinterpret_cast<__m128i*>(queries), _mm_setr_epi32(1, 7, 10, 13));
    queries[4] = 14;
    queries[5] = 15;
    u32 query = queries[type - 1];
    if (type == 2)
    {
        auto entity = self->methods->GetAttached(self);
        if (entity && entity->index == index)
        {
            matrix3x4_t matrix;
            auto& renderable = entity->renderable;
            if (renderable.methods->GetTransform(&renderable, attachment, matrix))
            {
                out.x = matrix.m_flMatVal[0][3];
                out.y = matrix.m_flMatVal[1][3];
                out.z = matrix.m_flMatVal[2][3];
            }
        }
        return;
    }
    out = g_Query_14131A640[query](self, attachment);
}
