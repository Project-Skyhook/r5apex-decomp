#include <cassert>
// @decomp-flags /favor:AMD64
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Entity
{
    byte reserved[0x230];
    u32 flags;
    byte pad234[0x1cc];
    float matrix[3][4];
    byte pad430[32];
    Vector origin;
    byte pad45c[0x5b4 - 0x45c];
    u32 pathFlags;
    byte pad5b8[0xb10 - 0x5b8];
    Entity* next;
    Entity* previous;
    Entity* alternate;

    static FORCEINLINE bool CanMove(Entity* p)
    {
        return p && !(p->pathFlags & 1);
    }
    FORCEINLINE Entity* Previous()
    {
        return alternate && (pathFlags & 0x8004) == 0x8004 ? alternate : previous;
    }
    FORCEINLINE Entity* Next()
    {
        return alternate && (pathFlags & 0x8004) == 0x8000 ? alternate : next;
    }
};
extern "C" void Advance_140C96020(Vector*, float, const Vector*, Vector*);
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE void Update(Entity* self)
{
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
}
}

static FORCEINLINE void Copy(Vector* dest, const Vector& source)
{
    dest->x = source.x;
    dest->y = source.y;
    dest->z = source.z;
}

// @decomp va=0x140cae260 size=532 symbol=AdvancePath_140CAE260 status=cleaned name=AdvancePath subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* AdvancePath_140CAE260(void*, const Vector& start, Entity* node, float distance, Vector* out)
{
    bool forward = distance > 0.0f;
    float remaining = float(fabs(double(distance)));
    // Reverse traversal starts from an existing node and visits its predecessor first.
    assert(forward || node);
    if (!forward && node->Previous())
        node = node->Previous();
    Copy(out, start);
    for (;;)
    {
        if (!Entity::CanMove(node)) return nullptr;
        Entity* next = forward ? node->Next() : node->Previous();
        Update(node);
        float x = out->x - node->origin.x;
        float y = out->y - node->origin.y;
        float z = out->z - node->origin.z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        if (remaining >= length)
        {
            remaining -= length;
            Update(node);
            Copy(out, node->origin);
            bool valid = Entity::CanMove(next);
            if (valid)
            {
                node = next;
                continue;
            }
            if (!forward) node = node->Next();
            return node;
        }
        else
        {
            Update(node);
            Advance_140C96020(out, remaining, &node->origin, out);
        }
        if (!forward) node = node->Next();
        return node;
    }
}
