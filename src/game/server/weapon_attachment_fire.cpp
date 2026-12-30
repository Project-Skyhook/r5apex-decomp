#include "mathlib/vmatrix.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}

struct AttachmentSet
{
    byte pad[0x1a2c];
    int count;
    int entries[(0x1e10 - 0x1a30) / 4];
};
struct Attachment
{
    int id;
    int index;
};
}

extern "C" AttachmentSet* g_Attachments_165E4B850;
extern "C" void MatrixAngles_14042AAA0(const matrix3x4_t*, Vector*);
extern "C" void AngleVectors_14042C150(const Vector*, Vector*);
extern "C" void AIFire_14101FDC0(byte*, byte*, byte*, byte*);

static FORCEINLINE void FireFromAttachment(Entity* self, Vector* origin, Vector* direction, Attachment* context)
{
    AIFire_14101FDC0(reinterpret_cast<byte*>(self), reinterpret_cast<byte*>(origin),
        reinterpret_cast<byte*>(direction), reinterpret_cast<byte*>(context));
}

// @decomp va=0x14101f4f0 symbol=FireWeaponAttachment_14101F4F0 status=cleaned name=FireWeaponAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FireWeaponAttachment_14101F4F0(Entity* __restrict self, Entity* owner)
{
    if (Field<int>(self, 0x1224) == 0)
    {
        int count = Field<int>(self, 0x1ac8);
        if ((count <= 0 ? 0 : count) != 0)
            return;
    }
    if (!Call<bool>(owner, 0x230))
        return;
    AttachmentSet& set = g_Attachments_165E4B850[Field<int>(owner, 0x5b40)];
    matrix3x4_t transform;
    Vector angles, forward;
    if (set.count == 1)
    {
        int id = Field<int>(self, 0x2944);
        if (id != -1 ? Call<bool>(owner, 0x920, id, &transform) :
            Call<bool>(self, 0x920, reinterpret_cast<int*>(reinterpret_cast<byte*>(self) + 0x2934)[Field<int>(self, 0x1320)], &transform))
        {
            MatrixAngles_14042AAA0(&transform, &angles);
            Vector origin = {transform.m_flMatVal[0][3], transform.m_flMatVal[1][3], transform.m_flMatVal[2][3]};
            AngleVectors_14042C150(&angles, &forward);
            FireFromAttachment(self, &origin, &forward, nullptr);
            return;
        }
    }
    int& index = Field<int>(owner, 0x5df8);
    index = (index + 1) % set.count;
    if (Call<bool>(owner, 0x920, set.entries[index], &transform))
    {
        MatrixAngles_14042AAA0(&transform, &angles);
        Attachment attachment;
        Vector origin = {transform.m_flMatVal[0][3], transform.m_flMatVal[1][3], transform.m_flMatVal[2][3]};
        attachment.id = Field<int>(owner, 0x5d28);
        s64 slot = index;
        attachment.index = int(slot);
        Field<int>(self, 0x2944) = set.entries[slot];
        AngleVectors_14042C150(&angles, &forward);
        FireFromAttachment(self, &origin, &forward, &attachment);
    }
}
