#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec { unsigned x,y,z; };
struct Attachments
{
    struct Table
    {
        void* beforeFind[0xd0/8];
        int (*Find)(Attachments*,const char*);
        bool (*Read)(Attachments*,int,Vec*,Vec*);
    }* table;
};
struct Entity
{
    struct Table
    {
        void* beforeAngles[0x48/8];
        const Vec* (*Angles)(Entity*);
        void* beforeOrigin[(0x270-0x50)/8];
        const Vec* (*Origin)(Entity*,Vec*);
        void* beforePosition[(0x298-0x278)/8];
        bool (*AttachmentPosition)(Entity*,int,Vec*);
        void* beforePlayer[(0x4b8-0x2a0)/8];
        bool (*IsPlayer)(Entity*);
        void* beforeParent[(0x550-0x4c0)/8];
        Entity* (*GetParent)(Entity*);
    }* table;
    byte pad0[8];
    Attachments attachments;
    byte pad1[0x16f4-0x18];
    unsigned weapon;
    byte pad2[0x2848-0x16f8];
    unsigned viewModel;
    byte pad3[0x3a92-0x284c];
    bool useViewModel;
};
struct Entry { Entity* entity; unsigned serial; byte pad[20]; };
struct Rope { byte pad[0xb50]; unsigned flags; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    bool Skip_140674A50(Entity*);
    int GetMode_14066D190(Entity*);
    Entity* GetModeEntity_14066CF20(Entity*);
}
static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_141F33F58[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x1406c5530 symbol=CalculateEndPointAttachment_1406C5530 status=cleaned name=C_RopeKeyframe::CalculateEndPointAttachment subsys=client_entities
extern "C" bool CalculateEndPointAttachment_1406C5530(Rope* rope,Entity* entity,int index,Vec* out,Vec* angles)
{
    if (entity == nullptr)
        return false;
    if (rope->flags & 0x80)
    {
        auto* parent = entity->table->GetParent(entity);
        if (parent)
        {
            unsigned handle;
            if (!Skip_140674A50(parent) && parent->table->IsPlayer(parent) && parent->useViewModel)
            {
                if (GetMode_14066D190(parent) == 5)
                {
                    if (auto* modeEntity = GetModeEntity_14066CF20(parent))
                        modeEntity->table->GetParent(modeEntity);
                }
                handle = parent->viewModel;
            }
            else
                handle = parent->weapon;
            auto* target = Resolve(handle);
            _ReadWriteBarrier();
            if (!target)
                return false;
            auto* attachments = &target->attachments;
            int attachment = attachments->table->Find(attachments,"buff_attach");
            if (attachment <= 0)
                attachment = attachments->table->Find(attachments,"ATTACH_TOP_ROPE");
            if (angles)
                return attachments->table->Read(attachments,attachment,out,angles);
            return target->table->AttachmentPosition(target,attachment,out);
        }
    }
    if (index > 0)
    {
        bool success;
        if (angles)
            success = entity->attachments.table->Read(&entity->attachments,index,out,angles);
        else
            success = entity->table->AttachmentPosition(entity,index,out);
        if (success)
            return true;
    }
    Vec origin;
    const auto* position = entity->table->Origin(entity,&origin);
    out->x = position->x;
    out->y = position->y;
    out->z = position->z;
    if (angles)
    {
        const auto* rotation = entity->table->Angles(entity);
        angles->x = rotation->x;
        angles->y = rotation->y;
        angles->z = rotation->z;
    }
    return true;
}
