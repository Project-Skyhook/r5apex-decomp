#include "mathlib/vmatrix.h"
#include <cstddef>
#include <cstring>
#include <new>

namespace
{
struct Attachment
{
    int id, type, point;
    Vector offset;
    matrix3x4_t transform;
    int entityIndex;
};
static_assert(sizeof(Attachment) == 0x4c, "Client attachment stride");

struct AttachmentList
{
    Attachment* data;
    s64 capacity, growSize;
    int count;
};

static_assert(offsetof(AttachmentList, count) == 0x18, "Attachment count");

extern "C" void GrowAttachments_14090D3C0(AttachmentList*, int);
extern "C" Vector g_defaultVector_167215060;

static FORCEINLINE void InitAttachment(Attachment& item)
{
    item.entityIndex = -1;
    item.id = 0;
    item.type = 1;
    item.point = 0;
    item.offset.x = g_defaultVector_167215060.x;
    item.offset.y = g_defaultVector_167215060.y;
    item.offset.z = g_defaultVector_167215060.z;
    // An attachment has no valid transform until the matrix is supplied.
    const u32 bits = 0x7fc00000;
    float invalid;
    std::memcpy(&invalid, &bits, sizeof(invalid));
    for (int i = 0; i < 3; ++i)
    {
        item.transform.m_flMatVal[i][0] = invalid;
        item.transform.m_flMatVal[i][1] = invalid;
        item.transform.m_flMatVal[i][2] = invalid;
        item.transform.m_flMatVal[i][3] = invalid;
    }
}
}

// @decomp va=0x14090ccb0 symbol=CopyAttachments_14090CCB0 status=cleaned name=CopyAttachments subsys=client_entities
extern "C" AttachmentList* CopyAttachments_14090CCB0(AttachmentList* dst, const AttachmentList* src)
{
    if (src != dst)
    {
        const int n = src->count;
        dst->count = 0;
        if (n)
        {
            GrowAttachments_14090D3C0(dst, n);
            const s64 remaining = dst->count - n;
            if (remaining > 0 && n > 0)
                std::memmove(dst->data + n, dst->data, remaining * sizeof(Attachment));
            for (int i = 0; i < n; ++i)
                InitAttachment(*new (dst->data + i) Attachment);
        }
        for (int i = 0; i < n; ++i)
        {
            const Attachment& from = src->data[i];
            Attachment& to = dst->data[i];
            to.id = from.id;
            to.type = from.type;
            to.point = from.point;
            to.offset.x = from.offset.x;
            to.offset.y = from.offset.y;
            to.offset.z = from.offset.z;
            to.transform = from.transform;
            to.entityIndex = from.entityIndex;
        }
    }
    return dst;
}
