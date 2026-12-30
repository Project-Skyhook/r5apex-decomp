#include <intrin.h>
#include "tier0/platform.h"

namespace AttachmentModel
{
struct Entity
{
    struct Functions
    {
        void *reserved[170];
        void (*OnFlagsChanged)(Entity*);
    } *vt;
    byte pad[0x3ec - 8];
    unsigned flags;
    byte pad2[0x518 - 0x3f0];
    const char *className;
};

struct StringPool
{
    struct Node
    {
        u64 links;
        const char *name;
    };
    u64 reserved;
    Node *nodes;
    u16 capacity;
    byte pad[0x14];
    u16 last;
};

extern "C"
{
    extern StringPool g_Pool_1647CCF48;
    extern int *g_OptimizeFlags_142302C88;
    bool BaseInit_140617330(Entity*, int, int);
    u16 Find_140480FF0(StringPool*, const char* const&);
    u16 *Links_140481D30(StringPool*, u16);
    const char *Insert_14047BDA0(StringPool*, const char*);
}

static FORCEINLINE void SetFlag(Entity *model, unsigned flag)
{
    if (!(model->flags & flag) || !g_OptimizeFlags_142302C88[27])
    {
        model->flags |= flag;
        model->vt->OnFlagsChanged(model);
    }
}

// @decomp va=0x1406264a0 symbol=InitAttachmentModel_1406264A0 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_93 subsys=client_entities
extern "C" bool InitAttachmentModel_1406264A0(Entity *model, int indexHint, int serial)
{
    if (!BaseInit_140617330(model, indexHint, serial))
        return false;
    u16 index = Find_140480FF0(&g_Pool_1647CCF48, "viewmodel_attachment_model");
    const char *entry = nullptr;
    if (index < g_Pool_1647CCF48.capacity && index <= g_Pool_1647CCF48.last &&
        *Links_140481D30(&g_Pool_1647CCF48, index) != index)
        entry = g_Pool_1647CCF48.nodes[index].name;
    model->className = entry ? entry : Insert_14047BDA0(&g_Pool_1647CCF48, "viewmodel_attachment_model");
    _ReadWriteBarrier();
    SetFlag(model, 1);
    SetFlag(model, 128);
    return true;
}
}
