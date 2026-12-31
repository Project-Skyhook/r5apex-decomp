// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct Attachment
{
    int id;           // +0x00
    int attachType;   // +0x04
    int attachPoint;  // +0x08
    Vec3 offset;      // +0x0c
    Matrix3x4 mat;    // +0x18
    int entityIdx;    // +0x48
};
static_assert(sizeof(Attachment) == 0x4c, "Attachment size");

struct OwnerEntity
{
    byte pad00[0x08];
    int entityIdx;      // +0x08
    byte pad0C[0x518 - 0x0c];
    const char* name;   // +0x518
};

struct GroupData
{
    byte pad00[0x98];
    void* active; // +0x98
};

struct AttachmentList
{
    Attachment* data;   // +0x00
    u64 pad08[2];       // +0x08..0x18
    int count;          // +0x18
    int pad1C;          // +0x1c
    GroupData* group;   // +0x20
};
static_assert(sizeof(AttachmentList) == 0x28, "AttachmentList size");

struct Manager
{
    byte pad00[0x10];
    AttachmentList* lists; // +0x10
};

extern "C" void GrowAttachments_14090D3C0(AttachmentList*, int);
extern "C" void InitAttachment_14090D4F0(Attachment*);
extern "C" void Warn_1408DDB70(const char*, ...);
static FORCEINLINE int AddOne(AttachmentList* l, int n) { GrowAttachments_14090D3C0(l, 1); InitAttachment_14090D4F0(&l->data[n]); return int(n); }
static FORCEINLINE int FindAtt(AttachmentList* l, int id) { int i; for (i = 0; i < l->count; ++i) { if (l->data[i].id == id) break; } return i; }

extern "C" volatile uintptr_t g_AttachmentNotifySink;
static DECOMP_NOINLINE void NotifyAttachment_140905FF0(Manager* unused, AttachmentList* list, int index, bool flag)
{
    (void)unused;
    g_AttachmentNotifySink = reinterpret_cast<uintptr_t>(list) ^ static_cast<uintptr_t>(index) ^ static_cast<uintptr_t>(flag);
}
}

extern "C" __declspec(dllexport) void Keep_NotifyAttachment_140905FF0(Manager* unused, AttachmentList* list, int index, bool flag)
{
    NotifyAttachment_140905FF0(unused, list, index, flag);
}

// @decomp va=0x140904470 symbol=SetAttachment_140904470 status=cleaned subsys=client_entities
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SetAttachment_140904470(
    Manager* self, int listIdx, int id, OwnerEntity* owner,
    int attachType, int attachPoint, const Vec3* offset, const Matrix3x4* mat)
{
    AttachmentList* list = &self->lists[listIdx];
    int idx = FindAtt(list, id);

    if (idx == list->count)
        idx = AddOne(list, list->count);

    Attachment* att = &list->data[idx];
    att->id = id;
    att->entityIdx = owner ? owner->entityIdx : -1;
    att->attachType = attachType;
    att->attachPoint = attachPoint;
    if (attachPoint <= 0 && (attachType == 6 || attachType == 7))
        Warn_1408DDB70("Invalid attachment point (%d) or attachment type on %s", attachPoint, owner->name);

    att->offset.x = offset->x;
    att->offset.y = offset->y;
    att->offset.z = offset->z;
    if (mat)
    {
        att->mat = *mat;
    }
    else
    {
        att->mat.m[0][0] = 1.0f; att->mat.m[0][1] = 0.0f; att->mat.m[0][2] = 0.0f; att->mat.m[0][3] = 0.0f;
        att->mat.m[1][0] = 0.0f; att->mat.m[1][1] = 1.0f; att->mat.m[1][2] = 0.0f; att->mat.m[1][3] = 0.0f;
        att->mat.m[2][0] = 0.0f; att->mat.m[2][1] = 0.0f; att->mat.m[2][2] = 1.0f; att->mat.m[2][3] = 0.0f;
    }

    if (list->group->active)
    {
        if (idx != -1)
        {
            NotifyAttachment_140905FF0(self, list, idx, true);
        }
        else
        {
            for (int i = 0; i < list->count; ++i)
                NotifyAttachment_140905FF0(self, list, i, true);
        }
    }
}
